import subprocess
import sys
import tempfile
import unittest
from pathlib import Path
from xml.etree import ElementTree as ET

from check_ctest import REQUIRED_CASES, WINDOWS_GUI_CASES, check_required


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

            suite[0].set("disabled", "true")
            ET.ElementTree(suite).write(report)
            result = subprocess.run(command + [str(report)], capture_output=True, text=True)
            self.assertEqual(result.returncode, 1)
            self.assertIn("disabled", result.stderr)
            del suite[0].attrib["disabled"]

            for root in ("testsuites", "other"):
                with self.subTest(root=root):
                    suite.tag = root
                    ET.ElementTree(suite).write(report)
                    result = subprocess.run(command + [str(report)], capture_output=True, text=True)
                    self.assertEqual(result.returncode, 1)
                    self.assertIn("CTest testsuite", result.stderr)

            report.write_text("<testsuite>")
            for path in (report, report.with_name("missing.xml"), directory):
                with self.subTest(path=path):
                    result = subprocess.run(command + [str(path)], capture_output=True, text=True)
                    self.assertEqual(result.returncode, 1)
                    self.assertIn("CTest report error:", result.stderr)

    def test_windows_gui_report(self):
        checker = Path(__file__).with_name("check_ctest.py")
        with tempfile.TemporaryDirectory() as directory:
            report = Path(directory) / "gui.xml"
            command = [sys.executable, "-B", str(checker), "--windows-gui", str(report)]
            suite = ET.Element("testsuite")
            for name in WINDOWS_GUI_CASES:
                ET.SubElement(suite, "testcase", name=name, status="run")
            ET.ElementTree(suite).write(report)
            subprocess.run(command, check=True)
            for case in list(suite):
                name = case.get("name")
                with self.subTest(name=name):
                    suite.remove(case)
                    with self.assertRaisesRegex(ValueError, name):
                        check_required(suite, WINDOWS_GUI_CASES)
                    suite.append(case)
                    case.set("status", "notrun")
                    ET.ElementTree(suite).write(report)
                    result = subprocess.run(command, capture_output=True, text=True)
                    self.assertEqual(result.returncode, 1)
                    self.assertIn(name, result.stderr)
                    case.set("status", "run")
                    case.set("disabled", "true")
                    with self.assertRaisesRegex(ValueError, "disabled"):
                        check_required(suite, WINDOWS_GUI_CASES)
                    del case.attrib["disabled"]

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

                case.set("disabled", "false")
                check_required(suite)
                case.set("disabled", "true")
                with self.assertRaisesRegex(ValueError, "disabled"):
                    check_required(suite)
                del case.attrib["disabled"]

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
