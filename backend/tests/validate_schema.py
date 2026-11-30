"""Validates the compiler's JSON output against shared/school-model.schema.json.

Run from the backend folder, after building:
    pip install jsonschema
    python tests\\validate_schema.py
"""
import json
import subprocess
import sys
from pathlib import Path

from jsonschema import Draft202012Validator

BACKEND = Path(__file__).resolve().parents[1]
SCHEMA = BACKEND.parent / "shared" / "school-model.schema.json"
EXE = BACKEND / "build" / "schoolc.exe"
SAMPLES = BACKEND / "tests" / "samples"

# (sample file, expected success, expected stage, expected first error code)
CASES = [
    ("my_school.school", True, None, None),
    ("out_of_bounds.school", False, "semantic", "ROOM_OUT_OF_BOUNDS"),
    ("overlap.school", False, "semantic", "ROOM_OVERLAP"),
    ("duplicate_id.school", False, "semantic", "DUPLICATE_ROOM_ID"),
    ("unknown_room.school", False, "semantic", "UNKNOWN_ROOM"),
    ("duplicate_opening.school", False, "semantic", "DUPLICATE_OPENING"),
    ("lexical_error.school", False, "lexical", "UNEXPECTED_CHARACTER"),
    ("syntax_error.school", False, "syntax", "UNEXPECTED_TOKEN"),
]


def main():
    schema = json.loads(SCHEMA.read_text(encoding="utf-8"))
    Draft202012Validator.check_schema(schema)
    validator = Draft202012Validator(schema)

    failures = 0
    for name, expect_ok, stage, code in CASES:
        proc = subprocess.run([str(EXE), str(SAMPLES / name)], capture_output=True)
        response = json.loads(proc.stdout.decode("utf-8"))

        problems = [e.message[:120] for e in validator.iter_errors(response)]
        if response["success"] != expect_ok:
            problems.append("expected success=%s" % expect_ok)
        if not expect_ok and response["errors"]:
            first = response["errors"][0]
            if first["stage"] != stage or first["code"] != code:
                problems.append("expected %s/%s but got %s/%s"
                                % (stage, code, first["stage"], first["code"]))

        if problems:
            failures += 1
            print("FAIL", name)
            for p in problems:
                print("     ", p)
        else:
            print("PASS", name)

    print("All schema checks passed." if failures == 0 else "%d case(s) failed." % failures)
    return 1 if failures else 0


if __name__ == "__main__":
    sys.exit(main())