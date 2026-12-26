"""Exercise the shell test entry with a real, compiler-free CTest project."""
import os
from pathlib import Path
import shutil
import subprocess
import tempfile
import unittest
import unittest.mock
import xml.etree.ElementTree as ET

ROOT = Path(__file__).resolve().parents[2]


@unittest.skipUnless(shutil.which('cmake') and shutil.which('ctest'), 'requires CMake/CTest')
class TasksTests(unittest.TestCase):
    def setUp(self):
        self.temp = tempfile.TemporaryDirectory(prefix='xege tasks ')
        self.addCleanup(self.temp.cleanup)
        self.source = Path(self.temp.name) / 'source space'
        self.source.mkdir()
        self.build = Path(self.temp.name) / 'build space'
        (self.source / 'CMakeLists.txt').write_text('''cmake_minimum_required(VERSION 3.13)
project(tasks_fixture NONE)
option(EGE_BUILD_TEST "tests" ON)
enable_testing()
if(EGE_BUILD_TEST)
  add_test(NAME unit.dot COMMAND "${CMAKE_COMMAND}" -E echo ok)
  set_tests_properties(unit.dot PROPERTIES LABELS "module.dot;headless")
  add_test(NAME unitXdot COMMAND "${CMAKE_COMMAND}" -E echo ok)
  set_tests_properties(unitXdot PROPERTIES LABELS "moduleXdot;headless")
  add_test(NAME failing COMMAND "${CMAKE_COMMAND}" -P missing.cmake)
  set_tests_properties(failing PROPERTIES LABELS "failure")
  add_test(NAME disabled COMMAND "${CMAKE_COMMAND}" -E echo ok)
  set_tests_properties(disabled PROPERTIES DISABLED TRUE)
  add_test(NAME missing COMMAND "${CMAKE_CURRENT_BINARY_DIR}/not-built")
endif()
''')
        self.configure()

    def configure(self, *options):
        subprocess.run(['cmake', '-S', str(self.source), '-B', str(self.build), *options],
                       check=True, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)

    def tasks(self, *args):
        env = os.environ.copy()
        env.pop('CMAKE_CONFIG_DEFINE', None)
        # Windows can resolve bare "bash" to the System32 WSL launcher before Git Bash on PATH.
        bash = shutil.which('bash') or 'bash'
        return subprocess.run([bash, (ROOT / 'tasks.sh').as_posix(), '--build-dir', self.build.as_posix(), *args],
                              env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)

    def assertSuccess(self, result):
        self.assertEqual(result.returncode, 0, result.stdout)

    def test_literal_name_label_and_intersection(self):
        for args in [('--test-case', 'unit.dot'), ('--test-module', 'module.dot'),
                     ('--test-case', 'unit.dot', '--test-module', 'module.dot')]:
            with self.subTest(args=args):
                result = self.tasks(*args)
                self.assertSuccess(result)
                self.assertIn('100% tests passed', result.stdout)
                self.assertNotIn('Test #2:', result.stdout)
                report = self.build / 'xege-tests.xml'
                if '--output-junit' in subprocess.check_output(['ctest', '--help'], text=True):
                    self.assertTrue(report.exists())
                    self.assertEqual([t.attrib['name'] for t in ET.parse(report).iter('testcase')], ['unit.dot'])

    def test_other_regex_characters_are_literal(self):
        with (self.source / 'CMakeLists.txt').open('a') as stream:
            stream.write('add_test(NAME "special.[x]+" COMMAND "${CMAKE_COMMAND}" -E echo ok)\n')
        self.configure()
        result = self.tasks('--test-case', 'special.[x]+')
        self.assertSuccess(result)
        self.assertIn('100% tests passed', result.stdout)

    def test_repeated_selectors_match_alternatives(self):
        for args in [('--test-module', 'module.dot', '--test-module', 'moduleXdot'),
                     ('--test-case', 'unit.dot', '--test-case', 'unitXdot')]:
            result = self.tasks('--list-tests', *args)
            self.assertSuccess(result)
            self.assertIn('Total Tests: 2', result.stdout)
            self.assertIn('module.dot', result.stdout)
            self.assertIn('moduleXdot', result.stdout)

    def test_invalid_or_empty_selection(self):
        for args in [('--test-case', 'unit'), ('--test-module', 'module'),
                     ('--test-case', 'unit.dot', '--test-module', 'moduleXdot'),
                     ('--list-tests', '--test-case', 'unknown'), ('--test-case',),
                     ('--test-module', ''), ('--test-case', '--test'), ('--typo', '--test')]:
            with self.subTest(args=args):
                self.assertNotEqual(self.tasks(*args).returncode, 0)

    def test_list_preserves_report_and_does_not_run(self):
        report = self.build / 'xege-tests.xml'
        report.write_text('old report')
        html = report.with_suffix('.html')
        html.write_text('old page')
        result = self.tasks('--list-tests', '--test-case', 'failing')
        self.assertSuccess(result)
        self.assertIn('Total Tests: 1', result.stdout)
        self.assertNotIn('Start 1:', result.stdout)
        self.assertEqual(report.read_text(), 'old report')
        self.assertEqual(html.read_text(), 'old page')

    def test_all_and_target_do_not_filter(self):
        for args in [('--test',), ('--target', 'unit.dot', '--test')]:
            result = self.tasks(*args)
            self.assertNotEqual(result.returncode, 0, result.stdout)
            self.assertIn('failing', result.stdout)
            self.assertIn('unitXdot', result.stdout)

    def test_failure_status_is_ctest_status(self):
        direct = subprocess.run(['ctest', '-C', 'Release', '-R', '^failing$'], cwd=self.build,
                                stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)
        result = self.tasks('--test-case', 'failing')
        self.assertNotEqual(direct.returncode, 0)
        self.assertEqual(result.returncode, direct.returncode, result.stdout)

    def test_new_html_even_on_failure_and_no_stale_success(self):
        if '--output-junit' not in subprocess.check_output(['ctest', '--help'], text=True):
            self.skipTest('JUnit requires CTest 3.21+')
        html = self.build / 'xege-tests.html'
        self.assertSuccess(self.tasks('--test-case', 'unit.dot'))
        page = html.read_text(encoding='utf-8')
        self.assertIn('本次所选用例全部通过', page)
        self.assertIn('<option>module.dot</option>', page)
        result = self.tasks('--test-case', 'failing')
        self.assertNotEqual(result.returncode, 0)
        page = html.read_text(encoding='utf-8')
        self.assertIn('退出码 ' + str(result.returncode), page)
        self.assertIn('failing', page)
        self.assertNotIn('unit.dot', page)
        self.assertNotEqual(self.tasks('--test-case', 'unknown').returncode, 0)
        self.assertFalse(html.exists())

    def test_converter_unavailable_or_broken(self):
        if '--output-junit' not in subprocess.check_output(['ctest', '--help'], text=True):
            self.skipTest('JUnit requires CTest 3.21+')
        tools = Path(self.temp.name) / 'tools'
        tools.mkdir()
        for name in ('python3', 'python'):
            tool = tools / name
            # Keep the shebang and shell commands LF-terminated under Git Bash too.
            tool.write_bytes(b'#!/bin/sh\n[ "$1" = -c ] && exit "$PROBE"\nexit 2\n')
            tool.chmod(0o755)
        path = str(tools) + os.pathsep + os.environ['PATH']
        with unittest.mock.patch.dict(os.environ, {'PATH': path, 'PROBE': '1'}):
            result = self.tasks('--test-case', 'unit.dot')
            self.assertSuccess(result)
            self.assertIn('requires Python', result.stdout)
            self.assertTrue((self.build / 'xege-tests.xml').exists())
            self.assertFalse((self.build / 'xege-tests.html').exists())
            os.environ['PROBE'] = '0'
            self.assertNotEqual(self.tasks('--test-case', 'unit.dot').returncode, 0)
            failed = self.tasks('--test-case', 'failing')
            self.assertEqual(failed.returncode, 8, failed.stdout)

    def test_unexecuted_tests_fail(self):
        for name in ['disabled', 'missing']:
            with self.subTest(name=name):
                self.assertNotEqual(self.tasks('--test-case', name).returncode, 0)

    def test_all_skipped_fails_but_mixed_success_is_allowed(self):
        with (self.source / 'CMakeLists.txt').open('a') as stream:
            stream.write('add_test(NAME skipped COMMAND "${CMAKE_COMMAND}" -P missing.cmake)\n'
                         'set_tests_properties(skipped PROPERTIES SKIP_RETURN_CODE 1 LABELS headless)\n')
        self.configure()
        self.assertNotEqual(self.tasks('--test-case', 'skipped').returncode, 0)
        self.assertSuccess(self.tasks('--test-module', 'headless'))

    def test_disabled_and_zero_registration_fail(self):
        report = self.build / 'xege-tests.xml'
        report.write_text('stale')
        self.configure('-DEGE_BUILD_TEST=OFF')
        for arg in ['--test', '--list-tests']:
            self.assertNotEqual(self.tasks(arg).returncode, 0)
        self.assertFalse(report.exists())
        self.configure('-DEGE_BUILD_TEST=ON')
        (self.build / 'CTestTestfile.cmake').write_text('')
        for arg in ['--test', '--list-tests']:
            self.assertNotEqual(self.tasks(arg).returncode, 0)

    def test_old_ctest_capability_without_python_dependency(self):
        # A wrapper exercises the pre-JUnit branch while real CTest runs tests.
        tools = Path(self.temp.name) / 'tools'
        tools.mkdir()
        ctest = tools / 'ctest'
        real_ctest = shutil.which('ctest')
        ctest.write_text('#!/bin/sh\nif [ "$1" = --help ]; then exit 0; fi\nexec "' + real_ctest + '" "$@"\n')
        ctest.chmod(0o755)
        report = self.build / 'xege-tests.xml'
        report.write_text('stale')
        with unittest.mock.patch.dict(os.environ, {'PATH': str(tools) + os.pathsep + os.environ['PATH']}):
            self.assertSuccess(self.tasks('--test-case', 'unit.dot'))
        self.assertFalse(report.exists())

    def test_unconfigured_fails(self):
        (self.build / 'CMakeCache.txt').unlink()
        self.assertNotEqual(self.tasks('--test').returncode, 0)


if __name__ == '__main__':
    unittest.main()
