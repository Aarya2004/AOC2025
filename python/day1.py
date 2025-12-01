EXAMPLE_INPUT = '../inputs/examples/day1.txt'
REAL_INPUT = '../inputs/tests/day1.txt'

def part1(instructions):
    dial = 50
    ctr = 0

    for instruction in instructions:
        change = int(instruction[1:])
        while change > 100:
            change -= 100
        if instruction[0] == 'L':
            dial -= change
            dial = dial if dial >= 0 else dial + 100
        else:
            dial += change
            dial = dial if dial < 100 else dial - 100
        if dial == 0:
            ctr += 1
    return ctr

def part2(instructions):
    dial = 50
    ctr = 0
    for instruction in instructions:
        change = int(instruction[1:])
        while change >= 100:
            change -= 100
            ctr += 1
        if instruction[0] == 'L':
            change *= -1

        accounted = False
        prev_dial = dial
        dial += change
        if not (0 <= dial < 100):
            dial = (dial + 100) % 100 if dial < 0 else (dial - 100) % 100
            if prev_dial != 0:
                ctr += 1
                accounted = True
        if dial == 0 and not accounted:
            ctr += 1
    return ctr

if __name__ == "__main__":
    file_path = REAL_INPUT
    file = open(file_path)
    inp = file.read()

    instructions = inp.split("\n")
    print(part1(instructions))
    print(part2(instructions))