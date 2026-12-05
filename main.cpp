/*
 * Quera - "Off With His Head! (Bonus)" (گردنش را بزنید! - امتیازی)
 *
 * Problem: count permutations p_1..p_N of 1..N such that for every gate i
 * (1 <= i <= N - 1), p_i < p_{i+1} if s_i is '<' and p_i > p_{i+1} if s_i
 * is '>'. Print the count modulo 1e9 + 7.
 *
 * Idea: dynamic programming on relative order.
 *   Only the relative order of the values placed so far matters. Let
 *   ways[j] = number of valid arrangements of the first i positions where the
 *   last placed value is the j-th smallest among those i values (1 <= j <= i).
 *   When a new value is appended and becomes the j-th smallest among i + 1
 *   values, the old values >= that rank shift up by one, so:
 *     - s_i = '<': the previous last element had rank < j
 *         next[j] = ways[1] + ... + ways[j - 1]
 *     - s_i = '>': the previous last element had rank >= j
 *         next[j] = ways[j] + ... + ways[i]
 *   Prefix sums make each step O(i). Start: ways[1] = 1 for a single value.
 *   The answer is the sum of ways[1..N].
 *
 * Complexity: O(N^2) time (about 9e6 steps for N = 3000), O(N) memory.
 * Sums are taken modulo 1e9 + 7 and kept in long long so additions never
 * overflow.
 */

#include <iostream>
#include <string>
#include <vector>

using namespace std;

const long long MOD = 1'000'000'007;

struct Input {
    int ballCount;
    string gates;  // length ballCount - 1, each '<' or '>'
};

Input readInput() {
    Input input;
    cin >> input.ballCount >> input.gates;
    return input;
}

// prefix[j] = (ways[1] + ... + ways[j]) mod MOD, for j = 0..length.
void buildPrefixSums(const vector<long long>& ways, int length, vector<long long>& prefix) {
    prefix[0] = 0;
    for (int j = 1; j <= length; j++) prefix[j] = (prefix[j - 1] + ways[j]) % MOD;
}

long long countValidOrders(const Input& input) {
    int n = input.ballCount;
    vector<long long> ways(n + 1, 0), next(n + 1, 0), prefix(n + 1, 0);
    ways[1] = 1;

    for (int placed = 1; placed < n; placed++) {
        buildPrefixSums(ways, placed, prefix);
        bool increasing = input.gates[placed - 1] == '<';
        for (int rank = 1; rank <= placed + 1; rank++) {
            if (increasing) next[rank] = prefix[rank - 1];
            else next[rank] = (prefix[placed] - prefix[rank - 1] + MOD) % MOD;  // +MOD keeps it non-negative
        }
        for (int rank = 1; rank <= placed + 1; rank++) ways[rank] = next[rank];
    }

    long long total = 0;
    for (int rank = 1; rank <= n; rank++) total = (total + ways[rank]) % MOD;
    return total;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    Input input = readInput();
    cout << countValidOrders(input) << '\n';
    return 0;
}
