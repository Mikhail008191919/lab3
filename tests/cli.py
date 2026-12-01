"""Проверки настоящего консольного ввода, без подмены вывода программы."""
from pathlib import Path
import subprocess
import tempfile

binary = Path(__file__).resolve().parents[1] / 'main'
commands = '''array push "два слова"
array push ""
array push 123
array print
array get 0
array insert 1 "новое значение"
array set 0 "замена"
array print
array remove 99
singly pushBack "a b"
singly insertAfter "a b" "c d"
singly print
doubly pushBack "a b"
doubly insertBefore "a b" "c d"
doubly print
stack push "первый"
stack push "второй элемент"
stack save saved.bin bin
stack pop
stack load saved.bin bin
stack pop
stack pop
stack pop
queue push "первый"
queue push "второй"
queue pop
queue pop
queue pop
tree insert 10
tree insert 5
tree insert 20
tree insert 99
tree print
tree check
chain add 123456
chain add 456123
chain remove 123456
chain has 456123
chain print
array push "незакрытая
array print
exit
'''
with tempfile.TemporaryDirectory() as folder:
    run = subprocess.run([str(binary)], input=commands, text=True, cwd=folder,
                         capture_output=True, check=True)
    lines = [line.strip() for line in run.stdout.replace('LR3> ', '').splitlines()]
    expected = [
        '"два слова" "" "123"', 'два слова', '1', '1',
        '"замена" "новое значение" "" "123"', '0',
        '1', '"a b" "c d"', '1', '"c d" "a b"',
        'OK', 'второй элемент', 'OK', 'второй элемент', 'первый', 'EMPTY',
        'первый', 'второй', 'EMPTY', '10 5 20 99', '1', '1', '1', '456123',
        'ERROR: Expected string (use quotes for spaces)',
        '"замена" "новое значение" "" "123"',
    ]
    assert [x for x in lines if x] == expected, run.stdout
    assert not run.stderr, run.stderr
print('PASS: CLI strings, empty values, LIFO/FIFO, files, tree, collisions and input error')
