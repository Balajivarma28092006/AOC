"""
    The main idea i got was that i need to find the min length that fit 
    as max characters as possible such that the char at ith index of our
    given string will be at i % length(pattern) th position
"""

data = readlines("input.txt")
tdata = readlines("test.txt")
"""
    The maximum size that we can get it length of the current pattern
    so check every pattern and also check if for all chars if i % k is not 
    conflicted if it is just leave it
"""

function part1()
    ans = 0
    for pattern in data
        isempty(pattern) && continue
        for l in 1:length(pattern)
            valid = true
            # lets try to build the pattern too
            slots = fill('?', l)
            for (i, c) in enumerate(pattern)
                c == '?' && continue
                # if this indexes mod to i is either c or ?
                md = mod1(i, l)
                if slots[md] == '?'
                    slots[md] = c
                elseif slots[md] != c
                    valid = false
                    break
                end
            end
            if valid
                ans += l
                break
            end
        end
    end
    return ans
end

function part2(data)
    ans = 0
    str = join(data)
    
    for l in 1:length(str)
        valid = true
        slots = fill('?', l)
        for (i, c) in enumerate(str)
            c == '?' && continue
            md = mod1(i, l)
            if slots[md] == '?'
                slots[md] = c
            elseif slots[md] != c 
                valid = false
                break
            end
        end
        if valid 
            ans += l
            break
        end
    end 
    return ans
end

println("part 1: ", part1())
println("part 2: ", part2(data))