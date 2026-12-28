#!/usr/bin/env python3
"""Validate opt-in generated register-trap glue and reject invalid flag types."""
import json
from pathlib import Path
import jsonschema
import yaml
root = Path(__file__).resolve().parents[1]
schema = json.loads((root / 'multiversal.schema.json').read_text())
kind = jsonschema.validators.validator_for(schema)
kind.check_schema(schema)
validator = kind(schema)
for entry in yaml.safe_load((root / 'defs/FileMgr.yaml').read_text()):
    validator.validate([entry])
for flag in (True, False):
    validator.validate([{'function': {'name': 'Fixture', 'm68k-glue': flag}}])
for flag in ('true', 1, None):
    assert not validator.is_valid([{'function': {'name': 'Fixture', 'm68k-glue': flag}}])
print('m68k_glue_schema: PASS (File Manager entries, boolean opt-in, invalid types)')
