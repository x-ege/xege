"""Check the required cross-platform cases in CTest's JUnit report."""

import argparse
import sys
from xml.etree import ElementTree as ET


# Keep this list independent of CMake registration so a missing test fails CI.
REQUIRED_CASES = (
    "unit.color", "api.pixel", "api.image", "api.primitives", "api.putimage",
    "api.codec", "api.path", "api.text", "api.sdk", "unit.utility", "internal.utility",
    "native.public_headers_en", "native.public_headers_zh",
    "native.ege_control_focus_contract", "cmake.source_cxx17",
    "visual.alpha", "visual.clip", "visual.rotate", "visual.path", "visual.text",
)
if sys.platform in ("darwin", "linux"):
    REQUIRED_CASES += (
        "native.ege_process_exit_contract", "native.ege_process_close_contract",
        "integration.music",
    )
elif sys.platform == "win32":
    REQUIRED_CASES += (
        "native.camera_frame_copy",
        "api.classic", "api.enhanced", "api.brush", "api.alpha_pixel", "api.blit", "api.path_drawing",
        "api.rotate_blend", "api.text_drawing",
        "api.line_edges", "api.image_io", "api.target_copy", "api.target_state",
        "api.text_encoding", "api.control_drawing", "api.composite_edges",
        "internal.input_conversion", "internal.image_memory",
        "native.camera_unopened", "native.ege_music_contract",
    )


WINDOWS_GUI_CASES = (
    "win32.benchmark_inputs", "win32.public_reinitialize_window", "win32.window_evidence",
    "native.ege_process_exit_contract", "native.ege_process_close_contract",
    "native.ege_window_reopen_contract", "win32.page_flip", "win32.input_messages", "win32.console",
)


def check_required(suite, required=REQUIRED_CASES):
    if suite.tag != "testsuite":
        raise ValueError("expected one CTest testsuite")
    for name in required:
        cases = suite.findall(f"testcase[@name='{name}']")
        statuses = [case.get("status") for case in cases]
        if statuses != ["run"]:
            raise ValueError(f"{name}: expected one passing run, got {statuses or 'no result'}")
        if cases[0].get("disabled") == "true":
            raise ValueError(f"{name}: disabled result is not a passing run")
        for child in cases[0]:
            if child.tag in ("skipped", "failure", "error"):
                raise ValueError(f"{name}: unexpected {child.tag} in a passing result")


if __name__ == "__main__":
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("report")
    parser.add_argument("--windows-gui", action="store_true", help="check only the opt-in Windows GUI suite")
    args = parser.parse_args()
    try:
        check_required(ET.parse(args.report).getroot(), WINDOWS_GUI_CASES if args.windows_gui else REQUIRED_CASES)
    except (OSError, ET.ParseError, ValueError) as error:
        sys.exit(f"CTest report error: {error}")
