import unittest
from xml.etree import ElementTree as ET

from check_ctest import REQUIRED_CASES, WINDOWS_GUI_CASES
from windows_coverage import check_run


class CoverageTests(unittest.TestCase):
    def setUp(self):
        self.suite = ET.Element("testsuite")
        for name in REQUIRED_CASES + WINDOWS_GUI_CASES:
            ET.SubElement(self.suite, "testcase", name=name, status="run")
        self.count = sum(not case.get("name").startswith("cmake.") for case in self.suite)

    def check_gui(self, count):
        check_run(self.suite, range(count), units=False, windows=True)

    def test_failed_assertion_still_counts(self):
        self.suite[0].set("status", "fail")
        ET.SubElement(self.suite[0], "failure")
        self.check_gui(self.count)

    def test_missing_case_even_with_matching_profile_count(self):
        self.suite.remove(self.suite[-1])
        with self.assertRaisesRegex(RuntimeError, WINDOWS_GUI_CASES[-1]):
            self.check_gui(self.count - 1)

    def test_skipped_and_missing_profile(self):
        with self.assertRaisesRegex(RuntimeError, "profiles"):
            self.check_gui(self.count - 1)
        ET.SubElement(self.suite[-1], "skipped")
        with self.assertRaisesRegex(RuntimeError, "did not run"):
            self.check_gui(self.count)

    def test_only_modules(self):
        modules = ET.Element("testsuite")
        for name in REQUIRED_CASES:
            if name.startswith(("unit.", "api.", "internal.")):
                ET.SubElement(modules, "testcase", name=name, status="run")
        check_run(modules, range(len(modules)), units=True, windows=False)
        modules.append(modules[0])
        with self.assertRaisesRegex(RuntimeError, "exactly one"):
            check_run(modules, range(len(modules)), units=True, windows=False)


if __name__ == "__main__":
    unittest.main()
