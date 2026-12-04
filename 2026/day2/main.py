from collections import Counter

filename = "inputs.txt"

def part1(input_str: str) -> int:
    program = "roygbv"

    current_pos = 0
    res = 0

    for c in input_str.strip():
        index = program.index(c)
        distance = (index + 6 - current_pos) % 6

        if distance == 0:
            distance = 6

        current_pos = index
        res += distance

    return res

"""
    The part2 we can rearrange the path of the program for the robot
    means if i have roygbv i can also do oybvr and so on.... but the main
    moto is to get the minimum distance that we can achieve this thing fried me so
    much i asked gemini to help and now i feel I'm not good enough 😭
"""
def part2(input_str: str) -> int:
    program = "roygbv"
    current_pos = 0
    res = 0
    freq = Counter(input_str.strip())

    while any(count > 0 for count in freq.values()):
        max_distance = 0
        best_pos = 0
        best_char = "r" # because this is the character for now later we can change

        for target_pos, c in enumerate(program):
            if freq[c] == 0:
                continue

            distance = (target_pos + 6 - current_pos) % 6
            if distance == 0:
                distance = 6

            if distance > max_distance:
                max_distance = distance
                best_char = c
                best_pos = target_pos
        
        res += max_distance
        current_pos = best_pos
        freq[best_char] -= 1
        
    return res


def readFile(filename: str) -> str:
    with open(filename, "r", encoding="utf-8") as f:
        data = f.readline()
    return data

print("Part 1: ", part1(readFile(filename)))
print("Part 2: ", part2(readFile(filename)))