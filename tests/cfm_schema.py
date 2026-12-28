#!/usr/bin/env python3
"""Run with Python 3, jsonschema and PyYAML: python3 tests/cfm_schema.py."""
import json
from pathlib import Path

import jsonschema
import yaml

root = Path(__file__).resolve().parents[1]
schema = json.loads((root / "multiversal.schema.json").read_text())
validator_type = jsonschema.validators.validator_for(schema)
validator_type.check_schema(schema)
validator = validator_type(schema)

# Validate complete consumer files, including their non-CFM entries.
for name in ("Navigation", "Appearance", "ControlMgr", "Components", "OSA"):
    validator.validate(yaml.safe_load((root / "defs" / (name + ".yaml")).read_text()))

# Check every existing CFM declaration, without tying unrelated definitions to
# schema coverage that this test does not introduce.
cfm_count = 0
for path in sorted((root / "defs").glob("*.yaml")):
    for entry in yaml.safe_load(path.read_text()):
        if "cfm" in entry.get("function", {}):
            validator.validate([entry])
            cfm_count += 1
assert cfm_count > 0, "no real CFM declarations were tested"

validator.validate([{"function": {"name": "Example"}}])
validator.validate([{"function": {"name": "Example", "cfm": "ExampleLibrary"}}])
for invalid in (None, False, True, 0, 3.5, [], ["ExampleLibrary"],
                {"name": "ExampleLibrary"}):
    assert not validator.is_valid([
        {"function": {"name": "Example", "cfm": invalid}}
    ]), "accepted a non-string CFM library name"
assert not validator.is_valid([
    {"function": {"name": "Example", "cfmm": "ExampleLibrary"}}
]), "unknown function properties must remain rejected"
print("cfm_schema: PASS ({} real CFM declarations)".format(cfm_count))
