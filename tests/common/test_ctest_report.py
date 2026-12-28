"""Checks for report truthfulness, escaping, artifact provenance and CLI failures."""

from datetime import datetime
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
        self.assertIn('<table', html)
        self.assertEqual(html.count('<tbody '), 7)
        self.assertIn('aria-controls="log-2"', html)
        self.assertIn('<tr id="log-2">', html)  # Logs stay readable without JavaScript.
        self.assertNotIn('<article ', html)
        self.assertIn('id="gallery" open hidden', html)
        for state in report.STATUSES:
            self.assertIn('<tbody class="' + state + '"', html)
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
        self.assertIn('<tbody class="disabled"', report.render(self.xml))

    def test_disabled_attribute_overrides_run(self):
        self.write('<testcase name="off" status="run" disabled="true"/>')
        page = report.render(self.xml)
        self.assertIn('<tbody class="disabled"', page)
        self.assertNotIn('全部通过', page)
        self.write('<testcase name="on" status="run" disabled="false"/>')
        self.assertIn('全部通过', report.render(self.xml))

    def test_missing_executable_is_not_a_voluntary_skip(self):
        self.write('<testcase name="missing" status="notrun">'
                   '<skipped message="Unable to find executable"/></testcase>')
        self.assertIn('<tbody class="notrun"', report.render(self.xml))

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
        self.assertIn('<tbody class="failed"', self.xml.with_suffix('.html').read_text(encoding="utf-8"))

    def test_config_path_is_rejected(self):
        self.write('<testcase name="ok" status="run"/>')
        with self.assertRaises(ValueError):
            report.render(self.xml, '../Debug')

    def test_images_require_marker_current_config_and_freshness(self):
        now = self.xml.parent.stat().st_mtime
        stamp = datetime.fromtimestamp(now).isoformat()
        actual = self.xml.parent / 'test-artifacts/Release/visual.alpha/alpha.actual.png'
        actual.parent.mkdir(parents=True)
        actual.write_bytes(b'\x89PNG\r\n\x1a\nfixture')
        self.write('<testcase name="visual.alpha" status="run"><system-out>'
                   'artifact=alpha.actual.png size=320x208</system-out></testcase>', 'timestamp="' + stamp + '"')
        self.assertEqual(report.render(self.xml).count('data:image/png;base64,'), 1)
        cache = self.xml.parent / "CMakeCache.txt"
        cache.write_text("EGE_RESOLVED_BACKEND:INTERNAL=COREGRAPHICS\n")
        self.assertEqual(report.render(self.xml).count('data:image/png;base64,'), 2)
        self.assertNotIn('data:image/png;base64,', report.render(self.xml, 'Debug'))
        later = self.xml.stat().st_mtime + 1
        os.utime(actual, (later, later))
        self.assertNotIn('data:image/png;base64,', report.render(self.xml))
        os.utime(actual, (now - 100, now - 100))
        self.assertNotIn('data:image/png;base64,', report.render(self.xml))
        os.utime(actual, (now, now))
        self.write('<testcase name="visual.alpha" status="run"/>', 'timestamp="' + stamp + '"')
        self.assertNotIn('data:image/png;base64,', report.render(self.xml))

    def test_api_comparison_uses_this_runs_pair_even_on_failure(self):
        folder = self.xml.parent / 'test-artifacts/Release/api.path'
        folder.mkdir(parents=True)
        actual = folder / 'path.actual.png'
        reference = folder / 'path.reference.png'
        for path in (actual, reference):
            path.write_bytes(b'\x89PNG\r\n\x1a\n' + path.name.encode())
        (self.xml.parent / 'CMakeCache.txt').write_text('EGE_RESOLVED_BACKEND:INTERNAL=COREGRAPHICS\n')
        stamp = datetime.fromtimestamp(actual.stat().st_mtime).isoformat()
        case = ('<testcase name="api.path" status="fail"><failure/><system-out>'
                'artifact=path.actual.png size=100x80\nartifact=path.reference.png size=100x80'
                '</system-out></testcase>')
        self.write(case, f'timestamp="{stamp}"')
        html = report.render(self.xml)
        self.assertIn('href="#render-1"', html)
        self.assertIn('<details id="gallery" open', html)
        self.assertIn('<article id="render-1"', html)
        self.assertLess(html.index('</table>'), html.index('<article '))
        self.assertEqual(html.count('data:image/png;base64,'), 2)
        self.assertIn('<canvas', html)
        self.assertIn('差异图', html)
        self.write(case.replace('artifact=path.reference.png size=100x80', ''), f'timestamp="{stamp}"')
        self.assertNotIn('<canvas', report.render(self.xml))
        self.write(case, f'timestamp="{stamp}"')
        os.utime(reference, (1, 1))
        html = report.render(self.xml)
        self.assertEqual(html.count('data:image/png;base64,'), 1)
        self.assertNotIn('<canvas', html)
        self.assertIn('缺少参考图', html)
        self.write(case.replace('status="fail"><failure/>', 'status="notrun"><skipped/>'), f'timestamp="{stamp}"')
        self.assertNotIn('data:image/png;base64,', report.render(self.xml))

    def test_brush_and_square_diagnostic_have_comparisons(self):
        for name, state in (("api.brush", "run"), ("api.gradient_square", "fail")):
            with self.subTest(name=name):
                scene = name.split(".")[1]
                folder = self.xml.parent / "test-artifacts/Release" / name
                folder.mkdir(parents=True)
                for suffix in ("actual", "reference"):
                    (folder / f"{scene}.{suffix}.png").write_bytes(b"\x89PNG\r\n\x1a\nfixture")
                stamp = datetime.fromtimestamp((folder / f"{scene}.actual.png").stat().st_mtime).isoformat()
                failure = "<failure/>" if state == "fail" else ""
                self.write(f'<testcase name="{name}" status="{state}">{failure}<system-out>'
                           f'artifact_directory=test-artifacts/Release/{name}\n'
                           f'artifact={scene}.actual.png size=64x64\n'
                           f'artifact={scene}.reference.png size=64x64'
                           '</system-out></testcase>', f'timestamp="{stamp}"')
                html = report.render(self.xml)
                self.assertEqual(html.count("data:image/png;base64,"), 2)
                self.assertIn(report.SCENES[name], html)
                self.assertIn('<article id="render-1"', html)
                self.assertIn('<canvas', html)

    def test_declared_artifact_directory_must_match_case_and_config(self):
        for name in ("api.path", "visual.example"):
            with self.subTest(name=name):
                scene = name.split(".")[1]
                folder = self.xml.parent / "test-artifacts/Release" / name
                folder.mkdir(parents=True)
                actual = folder / f"{scene}.actual.png"
                actual.write_bytes(b"\x89PNG\r\n\x1a\nfixture")
                stamp = datetime.fromtimestamp(actual.stat().st_mtime).isoformat()
                for directory in ("", "unmatched", "test-artifacts/Debug/" + name,
                                  "test-artifacts/Release/api.other", "../" + name,
                                  str(folder)):
                    with self.subTest(directory=directory):
                        self.write(f'<testcase name="{name}" status="run"><system-out>'
                                   f'artifact_directory={directory}\n'
                                   f'artifact={scene}.actual.png size=1x1'
                                   '</system-out></testcase>', f'timestamp="{stamp}"')
                        html = report.render(self.xml)
                        self.assertNotIn("data:image/png;base64,", html)
                        self.assertIn("无本轮图", html)
                self.write(f'<testcase name="{name}" status="run"><system-out>'
                           f'artifact_directory=test-artifacts/Release/{name}\n'
                           f'artifact={scene}.actual.png size=1x1'
                           '</system-out></testcase>', f'timestamp="{stamp}"')
                self.assertEqual(report.render(self.xml).count("data:image/png;base64,"), 1)
                # Conflicting evidence must not fall back to legacy timestamp-only matching.
                self.write(f'<testcase name="{name}" status="run"><system-out>'
                           f'artifact_directory=test-artifacts/Release/{name}\n'
                           'artifact_directory=unmatched\n'
                           f'artifact={scene}.actual.png size=1x1'
                           '</system-out></testcase>', f'timestamp="{stamp}"')
                self.assertNotIn("data:image/png;base64,", report.render(self.xml))

    def test_visual_without_backend_reference_keeps_actual_only(self):
        folder = self.xml.parent / 'test-artifacts/Debug/visual.example'
        folder.mkdir(parents=True)
        actual = folder / 'example.actual.png'
        actual.write_bytes(b'\x89PNG\r\n\x1a\nfixture')
        stamp = datetime.fromtimestamp(actual.stat().st_mtime).isoformat()
        (self.xml.parent / 'CMakeCache.txt').write_text('EGE_RESOLVED_BACKEND:INTERNAL=GDI\n')
        self.write('<testcase name="visual.example" status="run"><system-out>'
                   'artifact=example.actual.png size=1x1</system-out></testcase>', f'timestamp="{stamp}"')
        html = report.render(self.xml, 'Debug')
        self.assertIn('GDI', html)
        self.assertEqual(html.count('data:image/png;base64,'), 1)
        self.assertIn('缺少参考图', html)
        self.assertNotIn('<canvas', html)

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
