# TODO
height = 0
while height < 1 or height > 8:
    try:
        height = int(input('Height: '))
    except ValueError:
        continue
for i in range(1, height + 1, 1):
    for x in range(height - i):
        print(' ', end='')
    for f in range(i):
        print('#', end='')
    print('  ', end='')
    for y in range(i):
        print('#', end='')
    print('')
