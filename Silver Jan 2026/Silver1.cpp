#include <bits/stdc++.h>

using namespace std;

typedef long long ll;

ll solve_type1(ll c, ll t) {
    ll pos = c;
    ll curr_t = c;
    while (curr_t < t) {
        ll K = curr_t / 2;
        if (pos > K) {
            if (pos > t / 2) {
                curr_t = t;
                break;
            }
            curr_t = 2 * pos;
            pos = pos - 1;
        } else if (pos == 0) {
            curr_t++;
            pos = curr_t / 2;
        } else {
            ll steps = min(pos, t - curr_t);
            pos -= steps;
            curr_t += steps;
        }
    }
    return pos;
}


ll solve_type2(ll x, ll t) {
    while (t >= 2 * x) {
        ll v = t - 2 * x;
        ll steps = v / 3;
        if (steps > 0) {
            t -= steps;
            x += steps;
        } else {
            ll K = t / 2;
            if (x == K) x = 0; // Wrap around
            else x++;
            t--;
        }
    }
    return x;
}

int main() {
    int Q;
    if (!(cin >> Q)) return 0;
    while (Q--) {
        int type;
        ll a, b;
        cin >> type >> a >> b;
        if (type == 1) {
            cout << solve_type1(a, b) << endl;
        } else {
            cout << solve_type2(a, b) << endl;
        }
    }
    return 0;
}