import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from xml.etree import ElementTree as ET

from check_ctest import REQUIRED_CASES, check_required


class RequiredTests(unittest.TestCase):
    def test_report_file(self):
        checker = Path(__file__).with_name("check_ctest.py")
        with tempfile.TemporaryDirectory() as directory:
            report = Path(directory) / "tests.xml"
            suite = ET.Element("testsuite")
            for name in REQUIRED_CASES:
                ET.SubElement(suite, "testcase", name=name, status="run")
            ET.ElementTree(suite).write(report)
            command = [sys.executable, "-B", str(checker)]
            subprocess.run(command + [str(report)], check=True)

            report.write_text("<testsuite>")
            for path in (report, report.with_name("missing.xml"), directory):
                with self.subTest(path=path):
                    result = subprocess.run(command + [str(path)], capture_output=True, text=True)
                    self.assertEqual(result.returncode, 1)
                    self.assertIn("CTest report error:", result.stderr)

    def test_required_cases_must_run_once(self):
        self.assertTrue(REQUIRED_CASES)
        for name in REQUIRED_CASES:
            with self.subTest(name=name):
                suite = ET.Element("testsuite")
                ET.SubElement(suite, "testcase", name="window", status="notrun")
                for other in REQUIRED_CASES:
                    if other != name:
                        ET.SubElement(suite, "testcase", name=other, status="run")
                with self.assertRaisesRegex(ValueError, name):
                    check_required(suite)
                case = ET.SubElement(suite, "testcase", name=name, status="run")
                check_required(suite)

                del case.attrib["status"]
                with self.assertRaisesRegex(ValueError, name):
                    check_required(suite)

                for status in ("disabled", "notrun", "fail"):
                    case.set("status", status)
                    with self.assertRaisesRegex(ValueError, status):
                        check_required(suite)
                case.set("status", "run")

                for tag in ("skipped", "failure", "error"):
                    marker = ET.SubElement(case, tag)
                    with self.assertRaisesRegex(ValueError, tag):
                        check_required(suite)
                    case.remove(marker)

                suite.append(case)
                with self.assertRaisesRegex(ValueError, name):
                    check_required(suite)


if __name__ == "__main__":
    unittest.main()
