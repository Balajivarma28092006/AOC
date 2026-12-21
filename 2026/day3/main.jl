grid = readlines("inputs.txt")

n = length(grid)
m = length(grid[1])

trees = Set{Tuple{Int, Int}}() # this stores all the #'s points

"""
    The main idea is to store all the points and go for different sizes check 
    whether those points are there or not, if they are all other three points 
    excluding the one we are right now answer++ and return the answer easy peasy
"""

for r in 1:n, c in 1:m
    if grid[r][c] == '#'
        push!(trees, (r, c))
    end
end

count = 0

for (r, c) in trees
    global count
    # we take min cause we dont want r + size to go outofbounds
    """
        another way is to write like this
        size = 1
        while size + r <= n && size + x <= m
            ....
        end
    """
    for size in 1:min(n - r, m - c)
        if (r, c + size) in trees &&
            (r + size, c) in trees &&
            (r + size, c + size) in trees

            count += 1
        end
    end
end

println("part 1: ", count)

# part 2
# so we havr two kinds or rotations one is negative and positive
# when we have say two points as (r1, c1), (r2, c2) then the positive 
# parallel line will be at the distance of (r1-r2, c1-c2) and negative will
# also be the same but instead of adding we minus it
count = 0
for (r1, c1) in trees
    global count
    for (r2, c2) in trees
        dr = r2 - r1
        dc = c2 - c1

        if dr == 0 && dc == 0
            continue
        end

        # first rotation
        r3 = r1 - dc
        c3 = c1 + dr

        r4 = r2 - dc
        c4 = c2 + dr

        if (r3, c3) in trees && (r4, c4) in trees
            count += 1
        end

        # second one
        r3 = r1 + dc
        c3 = c1 - dr

        r4 = r2 + dc
        c4 = c2 - dr

        if (r3, c3) in trees && (r4, c4) in trees
            count += 1
        end
    end
end

println("Part 2: ", count ÷ 8)
