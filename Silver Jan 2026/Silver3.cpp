#include <bits/stdc++.h>

using namespace std;
//brute force :(
bool isValid(const vector<int>& b, int N, int K, const string& r) {
    for (int i = 0; i <= N - K; ++i) {
        int window_sum = 0;
        for (int j = i; j < i + K; ++j) {
            window_sum += b[j];
        }
        if ((window_sum % 2) != (r[i] - '0')) {
            return false;
        }
    }
    return true;
}

void solve() {
    int N, K;
    if (!(cin >> N >> K)) return; 
    string r;
    cin >> r; 

    int min_ones = 1e9;
    int max_ones = -1;

    for (int i = 0; i < (1 << N); ++i) {
        vector<int> b(N);
        int current_ones = 0;
        for (int j = 0; j < N; ++j) {
            if ((i >> j) & 1) {
                b[j] = 1;
                current_ones++;
            } else {
                b[j] = 0;
            }
        }

        if (isValid(b, N, K, r)) {
            min_ones = min(min_ones, current_ones);
            max_ones = max(max_ones, current_ones);
        }
    }

    cout << min_ones << " " << max_ones << "\n";
}

int main() {

    int T;
    if (!(cin >> T)) return 0; 
    while (T--) {
        solve();
    }
    return 0;
}