"""Check retained File Manager iterator imports in PowerPC PEF loader metadata."""
import pathlib
import struct
import sys

expected = set('FSOpenIterator FSCloseIterator FSGetCatalogInfoBulk'.split())
if len(sys.argv) < 3:
    sys.exit("usage: python3 tests/databrowser_pef_imports.py LIBRARY PEF...")

library = sys.argv[1]
# Classic PPC startup imports memory allocation and process termination.
if library == "InterfaceLib":
    expected |= {"ExitToShell", "DisposePtr", "NewPtr"}
for path in map(pathlib.Path, sys.argv[2:]):
    data = path.read_bytes()
    assert data[:12] == b'Joy!peffpwpc', path
    found = False
    for section in range(struct.unpack_from('>H', data, 32)[0]):
        header = 40 + 28 * section
        if data[header + 24] != 4:
            continue
        loader = struct.unpack_from('>I', data, header + 20)[0]
        libraries = struct.unpack_from('>I', data, loader + 24)[0]
        strings = loader + struct.unpack_from('>I', data, loader + 40)[0]
        def string(offset):
            start = strings + offset
            return data[start:data.index(b'\0', start)].decode('ascii')
        for index in range(libraries):
            entry = loader + 56 + 24 * index
            name = string(struct.unpack_from('>I', data, entry)[0])
            if name != library:
                continue
            count, first = struct.unpack_from('>II', data, entry + 12)
            symbols = []
            for symbol in range(first, first + count):
                descriptor = struct.unpack_from('>I', data, loader + 56 + 24 * libraries + 4 * symbol)[0]
                symbols.append(string(descriptor & 0xFFFFFF))
            assert count == len(expected) and set(symbols) == expected, (path, name, symbols)
            print(path.name, name, len(symbols), ','.join(symbols))
            found = True
    assert found, (path, 'missing requested library')
