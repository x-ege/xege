from pathlib import Path
import subprocess
import tempfile
import unittest
from unittest.mock import patch
from xml.etree import ElementTree as ET

from check_ctest import REQUIRED_CASES, WINDOWS_GUI_CASES
from windows_coverage import check_run, measure


class CoverageTests(unittest.TestCase):
    def setUp(self):
        self.suite = ET.Element("testsuite")
        for name in dict.fromkeys(REQUIRED_CASES + WINDOWS_GUI_CASES):
            ET.SubElement(self.suite, "testcase", name=name, status="run")
        self.count = sum(not case.get("name").startswith("cmake.") for case in self.suite)
        directory = tempfile.TemporaryDirectory()
        self.addCleanup(directory.cleanup)
        self.directory = Path(directory.name)
        self.profiles = []
        for index in range(self.count):
            profile = self.directory / f"{index}.profraw"
            profile.write_bytes(b"profile")
            self.profiles.append(profile)

    def check_gui(self, count):
        check_run(self.suite, self.profiles[:count], units=False, windows=True)

    def test_failed_assertion_still_counts(self):
        for status, tag in (("fail", None), ("run", "failure"), ("fail", "failure")):
            with self.subTest(status=status, tag=tag):
                self.suite[0].set("status", status)
                marker = ET.SubElement(self.suite[0], tag) if tag else None
                self.check_gui(self.count)
                if marker is not None:
                    self.suite[0].remove(marker)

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
        check_run(modules, self.profiles[:len(modules)], units=True, windows=False)
        modules.append(modules[0])
        with self.assertRaisesRegex(RuntimeError, "exactly one"):
            check_run(modules, self.profiles[:len(modules)], units=True, windows=False)

    def test_report_root_must_be_ctest_suite(self):
        for root in ("testsuites", "other"):
            with self.subTest(root=root):
                self.suite.tag = root
                with self.assertRaisesRegex(RuntimeError, "CTest testsuite"):
                    self.check_gui(self.count)

    def test_disabled_attribute_and_error_are_not_execution(self):
        case = self.suite[0]
        case.set("disabled", "false")
        self.check_gui(self.count)
        case.set("disabled", "true")
        with self.assertRaisesRegex(RuntimeError, "did not run"):
            self.check_gui(self.count)
        del case.attrib["disabled"]
        ET.SubElement(case, "error")
        with self.assertRaisesRegex(RuntimeError, "did not run"):
            self.check_gui(self.count)

    def test_missing_or_blank_name_is_not_execution(self):
        optional = ET.SubElement(self.suite, "testcase", status="run")
        for name in (None, "", " \t"):
            with self.subTest(name=name):
                if name is not None:
                    optional.set("name", name)
                with self.assertRaisesRegex(RuntimeError, "no name"):
                    self.check_gui(self.count)

    def test_missing_empty_and_nonregular_profiles(self):
        profile = self.profiles[-1]
        profile.unlink()
        with self.assertRaisesRegex(RuntimeError, "Invalid profile.*missing"):
            self.check_gui(self.count)
        profile.write_bytes(b"")
        with self.assertRaisesRegex(RuntimeError, "non-empty regular file"):
            self.check_gui(self.count)
        profile.unlink()
        profile.mkdir()
        with self.assertRaisesRegex(RuntimeError, "non-empty regular file"):
            self.check_gui(self.count)

    def test_symlink_profile_is_not_regular(self):
        link = self.directory / "linked.profraw"
        try:
            link.symlink_to(self.profiles[-1])
        except (NotImplementedError, OSError) as error:
            self.skipTest(f"symbolic links unavailable: {error}")
        profiles = self.profiles[:-1] + [link]
        with self.assertRaisesRegex(RuntimeError, "non-empty regular file"):
            check_run(self.suite, profiles, units=False, windows=True)

    def test_invalid_profile_stops_measure_before_merge(self):
        def ctest(command, **kwargs):
            suite = ET.Element("testsuite")
            ET.SubElement(suite, "testcase", name="api.sample", status="run")
            ET.ElementTree(suite).write(self.directory / "tests.xml")
            (self.directory / "raw" / "empty.profraw").write_bytes(b"")
            return subprocess.CompletedProcess(command, 0)

        with patch("windows_coverage.REQUIRED_CASES", ("api.sample",)), \
                patch("windows_coverage.subprocess.run", side_effect=ctest) as run:
            with self.assertRaisesRegex(RuntimeError, "non-empty regular file"):
                measure(self.directory, {}, units=False, windows=False)
        self.assertEqual(run.call_count, 1)
        self.assertEqual(run.call_args.args[0][0], "ctest")

    def test_failed_assertion_merges_and_keeps_ctest_status(self):
        def execute(command, **kwargs):
            if command[0] == "ctest":
                suite = ET.Element("testsuite")
                case = ET.SubElement(suite, "testcase", name="api.sample", status="fail")
                ET.SubElement(case, "failure")
                ET.ElementTree(suite).write(self.directory / "tests.xml")
                (self.directory / "raw" / "failed.profraw").write_bytes(b"profile")
                return subprocess.CompletedProcess(command, 8)
            return subprocess.CompletedProcess(command, 0)

        with patch("windows_coverage.REQUIRED_CASES", ("api.sample",)), \
                patch("windows_coverage.subprocess.run", side_effect=execute) as run:
            status = measure(self.directory, {}, units=False, windows=False)
        self.assertEqual(status, 8)
        self.assertEqual([call.args[0][0] for call in run.call_args_list], ["ctest", "llvm-profdata"])
        self.assertTrue(run.call_args.kwargs["check"])


if __name__ == "__main__":
    unittest.main()
