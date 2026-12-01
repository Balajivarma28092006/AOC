package main

import (
	"bufio"
	"fmt"
	"os"
)

func main() {
	fmt.Println(solve())
}

func solve() int {
	file, err := os.Open("input.txt")
	if err != nil {
		panic(err)
	}
	defer file.Close()

	total := 0

	scanner := bufio.NewScanner(file)
	for scanner.Scan() {
		ruckSack := scanner.Text()
		commonChar := getCommonChar(ruckSack)
		total += charVal(commonChar)
	}
	if err := scanner.Err(); err != nil {
		panic(err)
	}
	return total
}

func charVal(commonChar rune) int {
	if commonChar >= 'a' && commonChar <= 'z' {
		return int(commonChar - 'a' + 1)
	}
	return int(commonChar - 'A' + 27)
}

func getCommonChar(ruckSack string) rune {
	mid := len(ruckSack) / 2

	first := ruckSack[:mid]
	second := ruckSack[mid:]

	seen := make(map[rune]bool)
	for _, char := range first {
		seen[char] = true
	}

	for _, ch := range second {
		if seen[ch] {
			return ch
		}
	}
	return 0
}
