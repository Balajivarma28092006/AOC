test_filename = "test.txt"
act_filename = "inputs.txt"

"""
    Think about it you don't need to find the corrdinates of all the nodes
    we need to just find the coordinates of shovel only nodes that invlove are needed

    Trying to think of it as a tree
    our SHOVEL is going to be the root node and every other things
    just branch out from that single node.

    First data Structure stores the coordinates of all known nodes
    second one stores the from coordinates their child

    A Coordinate holder
    first what i am going to do is to create a map of a undirected map
"""

"""
    coords: dict[str, tuple[int, int]]
    rules: dict[str, tuple]
        - Offset ("offset", baseNode, dx, dy)
        - Mid Points ("rule", left_point, right_point)
    visited: List[bool]
"""

import re

Coords = dict[str, tuple[int, int]]
Rule = tuple[str, ...]


def parse_input(lines: list[str]) -> tuple[Coords, dict[str, Rule]]:
    coords: Coords = {}
    rules: dict[str, Rule] = {}

    for raw in lines:
        line = raw.strip()
        if not line:
            continue
        # X is at (x, y)
        if m := re.fullmatch(r"([A-Z]+) is at ([+-]?\d+),([+-]?\d+)", line):
            name, x, y = m.groups()
            coords[name] = (int(x), int(y))
        # X is x, y from Y
        elif m := re.fullmatch(
            r"([A-Z]+) is ([+-]?\d+),([+-]?\d+) from ([A-Z]+)", line
        ):
            name, dx, dy, base = m.groups()
            rules[name] = ("offset", base, str(int(dx)), str(int(dy)))
        # X is between Y and Z
        elif m := re.fullmatch(r"([A-Z]+) is between ([A-Z]+) and ([A-Z]+)", line):
            name, a, b = m.groups()
            rules[name] = ("mid", a, b)

    return coords, rules


def resolve(
    name: str, coords: Coords, rules: dict[str, Rule], visiting: set[str] | None = None
) -> tuple[int, int]:
    if name in coords:
        return coords[name]

    if visiting is None:
        visiting = set()
    if name in visiting:
        raise ValueError("Cycle detected")
    if name not in rules:
        raise KeyError(f"Unknown point {name!r} (not in coords or rules)")

    visiting.add(name)
    rule = rules[name]

    if rule[0] == "offset":
        _, base, dx, dy = rule
        bx, by = resolve(base, coords, rules, visiting)
        pos = (bx + int(dx), by + int(dy))
    elif rule[0] == "mid":
        _, a, b = rule
        ax, ay = resolve(a, coords, rules, visiting)
        bx, by = resolve(b, coords, rules, visiting)
        pos = ((ax + bx) // 2, (ay + by) // 2)

    # backtracking
    visiting.remove(name)
    coords[name] = pos
    return pos


data: list[str] = []
with open(act_filename, "r", encoding="utf-8") as f:
    data = f.readlines()

coords, rules = parse_input(data)

visiting: set[str] = set()
print(f"Part 1: SHOVEL is at {resolve('SHOVEL', coords, rules, visiting)}")
visiting = set()
