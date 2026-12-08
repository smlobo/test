//go:build ignore
// Coin change with denominations {1, 3, 4}: greedy vs dynamic programming.
//
// Usage: go run coin-change-greedy.go <amount>
//
// Greedy is NOT optimal for this coin set. For example, 6 gives
// 4+1+1 (3 coins) while the optimal (DP) answer is 3+3 (2 coins).
package main

import (
	"fmt"
	"os"
	"strconv"
)

var coins = []int{4, 3, 1} // sorted descending for greedy

// greedyChange returns how many of each coin to use, picking the largest
// coin that fits at every step.
func greedyChange(amount int) map[int]int {
	used := make(map[int]int)
	for _, c := range coins {
		if amount >= c {
			used[c] = amount / c
			amount %= c
		}
	}
	return used
}

// printChange prints a breakdown in descending coin order with a total.
func printChange(used map[int]int) {
	total := 0
	for _, c := range coins {
		if n := used[c]; n > 0 {
			fmt.Printf("  %d x %d\n", n, c)
			total += n
		}
	}
	fmt.Printf("  Total coins: %d\n", total)
}

func main() {
	if len(os.Args) != 2 {
		fmt.Fprintf(os.Stderr, "usage: %s <amount>\n", os.Args[0])
		os.Exit(1)
	}
	amount, err := strconv.Atoi(os.Args[1])
	if err != nil || amount < 0 {
		fmt.Fprintf(os.Stderr, "invalid amount %q: must be a non-negative integer\n", os.Args[1])
		os.Exit(1)
	}

	fmt.Printf("Greedy change for %d\n", amount)
	printChange(greedyChange(amount))
}
