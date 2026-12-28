#!/usr/bin/env python3
"""Exercise semantic rejection of unsupported glue requests via real generation."""
from pathlib import Path
import shutil
import subprocess
import tempfile
root = Path(__file__).resolve().parents[1]
fixtures = [
    'name: InvalidGlue\n    return: void\n',
    'name: InvalidGlue\n    return: void\n    trap: 40960\n    args: [{name: value, type: int16_t, register: StackW}]\n',
    'name: InvalidGlue\n    return: int16_t\n    trap: 40960\n',
]
with tempfile.TemporaryDirectory(prefix='m68k-glue-') as folder:
    source = Path(folder) / 'source'
    shutil.copytree(root, source, ignore=shutil.ignore_patterns('.git', 'build', '__pycache__'))
    for index, fixture in enumerate(fixtures):
        (source / 'defs/InvalidGlue.yaml').write_text('- function:\n    ' + fixture + '    m68k-glue: true\n')
        result = subprocess.run(['ruby', 'make-multiverse.rb', '-G', 'CIncludes', '-o', str(Path(folder)/str(index))], cwd=source, capture_output=True, text=True)
        assert result.returncode != 0
        assert 'm68k-glue requires a register-based trap: InvalidGlue' in result.stderr, result.stderr
print('m68k_glue_generation: PASS (real generator rejects missing traps, stack arguments and missing result registers)')
