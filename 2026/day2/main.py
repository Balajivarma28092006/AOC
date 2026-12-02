filename = "inputs.txt"
total = 0

pos = 0
road = "roygbv"

with open(filename, "r", encoding="utf-8") as file:
    data = file.readline().strip()

for c in data:
    dist = 0

    while True:
        pos += 1
        dist += 1

        if road[pos % len(road)] == c:
            break

    total += dist

print("Part 1:", total)
