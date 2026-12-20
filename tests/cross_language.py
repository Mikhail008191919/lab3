"""Проверка C++ -> Go -> C++ и Go -> C++, включая точное совпадение файлов."""
from pathlib import Path
import subprocess
import tempfile

root = Path(__file__).resolve().parents[1]
structures = (
    'StringArray', 'SinglyList', 'DoublyList', 'StackDS', 'QueueDS',
    'Tree', 'ChainTable', 'Cuckoo',
)
expected_files = {
    name + extension for name in structures for extension in ('.txt', '.bin')
}


def run(*args):
    subprocess.run([str(x) for x in args], check=True)


def read_output(folder):
    files = {path.name for path in folder.iterdir() if path.is_file()}
    if files != expected_files:
        missing = sorted(expected_files - files)
        extra = sorted(files - expected_files)
        raise AssertionError(f'{folder.name}: missing {missing}, extra {extra}')
    return {name: (folder / name).read_bytes() for name in sorted(files)}


with tempfile.TemporaryDirectory() as folder:
    tmp = Path(folder)
    cpp = root / 'build/interop_cpp'
    go = root / 'build/interop_go'
    run(cpp, 'write', '-', tmp / 'cpp')
    run(go, 'read', tmp / 'cpp', tmp / 'go_read')
    run(cpp, 'read', tmp / 'go_read', tmp / 'cpp_read')
    run(go, 'write', '-', tmp / 'go')
    run(cpp, 'read', tmp / 'go', tmp / 'from_go')
    reference = read_output(tmp / 'cpp')
    for folder in ('go_read', 'cpp_read', 'go', 'from_go'):
        actual = read_output(tmp / folder)
        for name, content in reference.items():
            if actual[name] != content:
                raise AssertionError(f'{folder}/{name}: file content differs')
print(f'PASS: {len(expected_files)} files, both directions, byte-for-byte identical')
