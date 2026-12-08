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

// dpChange returns the optimal (fewest-coins) breakdown using bottom-up DP.
// minCoins[a] is the fewest coins summing to a; lastCoin[a] is the coin
// chosen at that step, used to reconstruct the breakdown. O(amount * len(coins)).
func dpChange(amount int) map[int]int {
	minCoins := make([]int, amount+1)
	lastCoin := make([]int, amount+1)
	for a := 1; a <= amount; a++ {
		minCoins[a] = amount + 1 // sentinel: larger than any real answer
		for _, c := range coins {
			if c <= a && minCoins[a-c]+1 < minCoins[a] {
				minCoins[a] = minCoins[a-c] + 1
				lastCoin[a] = c
			}
		}
	}

	fmt.Printf("mC %v\n", minCoins)
	fmt.Printf("lC %v\n", lastCoin)

	used := make(map[int]int)
	for a := amount; a > 0; a -= lastCoin[a] {
		used[lastCoin[a]]++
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

	fmt.Printf("Change for %d\n", amount)
	printChange(dpChange(amount))
}
