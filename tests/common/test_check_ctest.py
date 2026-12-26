import unittest
from xml.etree import ElementTree as ET

from check_ctest import REQUIRED_CASES, check_required


class RequiredTests(unittest.TestCase):
    def test_required_cases_must_run_once(self):
        suite = ET.Element("testsuite")
        for name in REQUIRED_CASES:
            if name != "api.pixel":
                ET.SubElement(suite, "testcase", name=name, status="run")
        with self.assertRaisesRegex(ValueError, "api.pixel"):
            check_required(suite)

        pixel = ET.SubElement(suite, "testcase", name="api.pixel")
        for status in ("disabled", "notrun", "fail"):
            pixel.set("status", status)
            with self.assertRaisesRegex(ValueError, status):
                check_required(suite)

        pixel.set("status", "run")
        ET.SubElement(suite, "testcase", name="window", status="notrun")
        check_required(suite)
        for tag in ("skipped", "failure", "error"):
            marker = ET.SubElement(pixel, tag)
            with self.assertRaisesRegex(ValueError, tag):
                check_required(suite)
            pixel.remove(marker)
        suite.append(pixel)
        with self.assertRaisesRegex(ValueError, "api.pixel"):
            check_required(suite)


if __name__ == "__main__":
    unittest.main()
