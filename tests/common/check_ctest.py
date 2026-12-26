"""Check the required cross-platform cases in CTest's JUnit report."""

import sys
from xml.etree import ElementTree as ET


# Keep this list independent of CMake registration so a missing test fails CI.
REQUIRED_CASES = (
    "unit.color", "api.pixel", "api.image", "api.primitives", "api.putimage",
    "api.codec", "api.path", "api.text", "api.sdk", "unit.utility", "internal.utility",
    "native.public_headers_en", "native.public_headers_zh",
    "native.ege_control_focus_contract", "cmake.source_cxx14",
    "visual.alpha", "visual.clip", "visual.rotate", "visual.path", "visual.text",
)
if sys.platform in ("darwin", "linux"):
    REQUIRED_CASES += (
        "native.ege_process_exit_contract", "native.ege_process_close_contract",
        "integration.music",
    )


def check_required(suite):
    for name in REQUIRED_CASES:
        cases = suite.findall(f"testcase[@name='{name}']")
        statuses = [case.get("status") for case in cases]
        if statuses != ["run"]:
            raise ValueError(f"{name}: expected one passing run, got {statuses or 'no result'}")
        for child in cases[0]:
            if child.tag in ("skipped", "failure", "error"):
                raise ValueError(f"{name}: unexpected {child.tag} in a passing result")


if __name__ == "__main__":
    try:
        check_required(ET.parse(sys.argv[1]).getroot())
    except (OSError, ET.ParseError, ValueError) as error:
        sys.exit(f"CTest report error: {error}")
