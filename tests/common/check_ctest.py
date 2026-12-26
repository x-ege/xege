"""Check the required public cases in CTest's JUnit report."""

import sys
from xml.etree import ElementTree as ET


def check_required(suite):
    # Keep this list independent of CMake registration so a missing test fails CI.
    for name in ("unit.color", "api.pixel"):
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
