#!/usr/bin/env python3
"""Validate opt-in low-memory address carriers without broadening existing schema."""
import json
from pathlib import Path
import jsonschema
import yaml

root = Path(__file__).resolve().parents[1]
schema = json.loads((root / 'multiversal.schema.json').read_text())
kind = jsonschema.validators.validator_for(schema)
kind.check_schema(schema)
validator = kind(schema)
for entry in yaml.safe_load((root / 'defs/CQuickDraw.yaml').read_text()):
    if 'lowmem' in entry:
        validator.validate([entry])
for flag in (True, False):
    validator.validate([{'lowmem': {'name': 'Fixture', 'type': 'int16_t',
                                  'address': 3488, 'volatile-address': flag}}])
for flag in ('true', 1, None):
    assert not validator.is_valid([{'lowmem': {'name': 'Fixture', 'type': 'int16_t',
                                             'address': 3488, 'volatile-address': flag}}])
print('lowmem_schema: PASS (real lowmem entries, opt-in and negative types)')
