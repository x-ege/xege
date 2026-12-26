"""Checks for report truthfulness, escaping, artifact provenance and CLI failures."""

import os
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest
from unittest.mock import patch

import ctest_report as report


class ReportTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory()
        self.addCleanup(self.temp.cleanup)
        self.xml = Path(self.temp.name) / "xege-tests.xml"

    def write(self, cases, attrs='time="1.5"'):
        self.xml.write_text('<testsuite ' + attrs + '>' + cases + '</testsuite>', encoding="utf-8")

    def test_statuses_and_escape(self):
        self.write('''<testcase name="ok" status="run"/>
<testcase name="bad&lt;script&gt;" status="run"><failure message="&lt;img&gt;"/><system-out>&lt;/pre&gt;&lt;script&gt;bad&lt;/script&gt;</system-out><properties><property name="cmake_labels" value="unit;&quot;&gt;&lt;svg&gt;"/></properties></testcase>
<testcase name="error" status="run"><error/></testcase>
<testcase name="skip" status="run"><skipped/></testcase>
<testcase name="off" status="disabled"/>
<testcase name="never"/>
<testcase name="other" status="unexpected"/>''')
        html = report.render(self.xml)
        for state in report.STATUSES:
            self.assertIn('<details class="' + state + '"', html)
        self.assertNotIn('<script>bad', html)
        self.assertIn('&lt;/pre&gt;&lt;script&gt;', html)
        self.assertIn('&quot;&gt;&lt;svg&gt;', html)
        self.assertIn('存在失败或未完成项', html)

    def test_summary_cannot_claim_missing_failures(self):
        self.write('<testcase name="ok" status="run"/>', 'failures="1"')
        with self.assertRaises(ValueError):
            report.render(self.xml)

    def test_disabled_ctest_marker(self):
        self.write('<testcase name="off" status="notrun"><skipped message="Disabled"/></testcase>')
        self.assertIn('<details class="disabled"', report.render(self.xml))

    def test_missing_executable_is_not_a_voluntary_skip(self):
        self.write('<testcase name="missing" status="notrun">'
                   '<skipped message="Unable to find executable"/></testcase>')
        self.assertIn('<details class="notrun"', report.render(self.xml))

    def test_process_failure_is_not_success(self):
        self.write('<testcase name="ok" status="run"/>')
        self.assertIn('全部通过', report.render(self.xml))
        self.assertNotIn('全部通过', report.render(self.xml, ctest_exit_code=8))
        self.assertIn('退出码 8', report.render(self.xml, ctest_exit_code=8))

    def test_ci_failure_overrides_passing_subset(self):
        self.write('<testcase name="api.codec" status="run"/>')
        with patch.dict(os.environ, {"GITHUB_JOB": "mac-<job>", "GITHUB_SHA": "a" * 40}):
            page = report.render(self.xml, ci_status="failure")
            self.assertIn('CI 测试或必测检查未通过', page)
            self.assertNotIn('全部通过', page)
            self.assertIn('mac-&lt;job&gt;', page)
            self.assertIn('a' * 40, page)
            self.assertIn('全部通过', report.render(self.xml, ci_status="success"))

    def test_bad_input_removes_old_report(self):
        for data in ('', '<testsuite/>', '<other/>', '<testsuite><testcase name="a" time="nan"/></testsuite>'):
            with self.subTest(data=data):
                self.xml.write_text(data)
                output = self.xml.with_suffix('.html')
                output.write_text('old success')
                result = subprocess.run([sys.executable, '-B', report.__file__, str(self.xml)], capture_output=True)
                self.assertNotEqual(result.returncode, 0)
                self.assertFalse(output.exists())

    def test_failure_cli_succeeds(self):
        self.write('<testcase name="failure" status="fail"><failure/></testcase>')
        result = subprocess.run([sys.executable, '-B', report.__file__, str(self.xml)], capture_output=True)
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertIn('<details class="failed"', self.xml.with_suffix('.html').read_text(encoding="utf-8"))

    def test_config_path_is_rejected(self):
        self.write('<testcase name="ok" status="run"/>')
        with self.assertRaises(ValueError):
            report.render(self.xml, '../Debug')

    def test_images_require_marker_current_config_and_freshness(self):
        from datetime import datetime
        now = self.xml.parent.stat().st_mtime
        stamp = datetime.fromtimestamp(now).isoformat()
        self.write('<testcase name="visual.alpha" status="run"><system-out>'
                   'artifact=alpha.actual.png size=320x208</system-out></testcase>', 'timestamp="' + stamp + '"')
        actual = self.xml.parent / 'test-artifacts/Release/visual.alpha/alpha.actual.png'
        actual.parent.mkdir(parents=True)
        actual.write_bytes(b'\x89PNG\r\n\x1a\nfixture')
        self.assertEqual(report.render(self.xml).count('data:image/png;base64,'), 1)
        cache = self.xml.parent / "CMakeCache.txt"
        cache.write_text("EGE_RESOLVED_BACKEND:INTERNAL=COREGRAPHICS\n")
        self.assertEqual(report.render(self.xml).count('data:image/png;base64,'), 2)
        self.assertNotIn('data:image/png;base64,', report.render(self.xml, 'Debug'))
        os.utime(actual, (now - 100, now - 100))
        self.assertNotIn('data:image/png;base64,', report.render(self.xml))
        os.utime(actual, (now, now))
        self.write('<testcase name="visual.alpha" status="run"/>', 'timestamp="' + stamp + '"')
        self.assertNotIn('data:image/png;base64,', report.render(self.xml))

    def test_symlink_outside_artifact_root_is_rejected(self):
        outside = self.xml.parent / 'outside.png'
        outside.write_bytes(b'\x89PNG\r\n\x1a\nfixture')
        root = self.xml.parent / 'artifacts'
        root.mkdir()
        link = root / 'image.png'
        try:
            link.symlink_to(outside)
        except OSError as error:
            if getattr(error, "winerror", None) != 1314:
                raise
            self.skipTest("Windows requires permission to create symbolic links")
        self.assertIsNone(report.png(link, root))


if __name__ == '__main__':
    unittest.main()
