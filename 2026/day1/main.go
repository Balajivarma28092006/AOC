package main

import (
	"bufio"
	"fmt"
	"os"
	"sort"
	"strconv"
	"strings"
)

func solve(filename string, leastOrstart bool) (int, error) {

	file, err := os.Open(filename)
	if err != nil {
		return 0, err
	}
	defer file.Close()

	freqMap := make(map[int]int)

	scanner := bufio.NewScanner(file)
	for scanner.Scan() {
		line := strings.TrimSpace(scanner.Text())
		if line == "" {
			continue
		}

		num, err := strconv.Atoi(line)
		if err != nil {
			return 0, err
		}

		freqMap[num]++
	}

	keys := make([]int, 0, len(freqMap))
	for key := range freqMap {
		keys = append(keys, key)
	}

	if err := scanner.Err(); err != nil {
		return 0, err
	}

	sort.SliceStable(keys, func(i, j int) bool {
		if !leastOrstart {
			return freqMap[keys[i]] > freqMap[keys[j]]
		}
		return freqMap[keys[i]] < freqMap[keys[j]]
	})

	if len(keys) < 3 {
		return 0, fmt.Errorf("expected at least 3 unique IDs, got %d", len(keys))
	}

	total := 1
	for i := range 3 {
		total *= keys[i]
	}

	return total, nil
}

func main() {
	ans, err := solve("test.txt", false)
	if err != nil {
		fmt.Fprintln(os.Stderr, "Error:", err)
		os.Exit(1)
	}
	fmt.Println("Part 1: ", ans)

	ans, err = solve("test.txt", true)
	if err != nil {
		fmt.Fprintln(os.Stderr, "Error:", err)
		os.Exit(1)
	}
	fmt.Println("Part 2: ", ans)
}
