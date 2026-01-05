#include <iostream>
#include <vector>
#include <numeric>

// Recursive function to find a valid initial value by working backwards.
// k: remaining steps to reverse
// current_x: the value at the current step
// result: reference to store the found initial value
bool find_initial_value(int k, long long current_x, long long& result) {
    // Base case: If we have reversed all k steps, we found a valid initial value.
    if (k == 0) {
        result = current_x;
        return true;
    }

    // Path 1: Try to reverse the 'x / 2' operation.
    // The previous value would be 2 * current_x. This is always an even number,
    // so the forward operation (value / 2) is valid.
    if (find_initial_value(k - 1, 2 * current_x, result)) {
        return true; // Solution found, propagate success.
    }

    // Path 2: Try to reverse the '3 * x + 1' operation.
    // This is only possible if (current_x - 1) is divisible by 3.
    if ((current_x - 1) % 3 == 0) {
        long long prev_x = (current_x - 1) / 3;
        // The '3 * x + 1' rule applies only if the number is odd.
        if (prev_x > 0 && prev_x % 2 != 0) {
            if (find_initial_value(k - 1, prev_x, result)) {
                return true; // Solution found, propagate success.
            }
        }
    }

    // No solution found down this path.
    return false;
}

void solve() {
    int k;
    long long x;
    std::cin >> k >> x;
    long long result = 0;
    find_initial_value(k, x, result);
    std::cout << result << std::endl;
}

int main() {
    // Fast I/O
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int t;
    std::cin >> t;
    while (t--) {
        solve();
    }

    return 0;
}
