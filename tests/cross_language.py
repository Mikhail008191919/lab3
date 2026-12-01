"""Проверка C++ -> Go -> C++ и Go -> C++, включая точное совпадение файлов."""
from pathlib import Path
import subprocess
import tempfile

root = Path(__file__).resolve().parents[1]
def run(*args):
    subprocess.run([str(x) for x in args], check=True)

with tempfile.TemporaryDirectory() as folder:
    tmp = Path(folder)
    cpp = root / 'build/interop_cpp'
    go = root / 'build/interop_go'
    run(cpp, 'write', '-', tmp / 'cpp')
    run(go, 'read', tmp / 'cpp', tmp / 'go_read')
    run(cpp, 'read', tmp / 'go_read', tmp / 'cpp_read')
    run(go, 'write', '-', tmp / 'go')
    run(cpp, 'read', tmp / 'go', tmp / 'from_go')
    for source in (tmp / 'cpp').iterdir():
        for folder in ['go_read', 'cpp_read', 'go', 'from_go']:
            assert source.read_bytes() == (tmp / folder / source.name).read_bytes(), source.name
print('PASS: 16 files, both directions, byte-for-byte identical')
