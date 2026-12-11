#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int xy[1000][1000];
int xz[1000][1000];
int yz[1000][1000];
int main() {
	int n, q;
	cin >> n >> q;
	//vector<vector<vector<int>>> block(n, vector<vector<int>>(n, vector<int>(n, 1)));
//	vector<int> x(n);
	//vector<int> y(n);
	//vector<int> z(n);
	int total = 0;
	for (int i = 0; i < q; i++) {
		int a, b, c;
		cin >> a >> b >> c;
		xy[a][b]++;
		xz[a][c]++;
		yz[b][c]++;
		if (xy[a][b] == n) {
			total++;
		}
		if (xz[a][c] == n) {
			total++;
		}
		if (yz[b][c] == n) {
			total++;
		}

		cout << total << endl;
	}
}