#include <bits/stdc++.h>
using namespace std;
using ll = long long;
int main() {
	int t;
	cin >> t;
	for (ll i = 0; i < t; i++) {
		ll n;
		cin >> n;
		if (n < 45) {
			cout << 0 << endl;	
			continue;
		}
		else {
			ll total = 0;
			ll len = to_string(abs(n)).length();
			for (ll j = 2; j < len; j++) {
				string s = "";
				for (ll k = 1; k < j; k++) {
					s = s + "5";
				}
				total += stoll(s);
			}
			string maxi = "4";
			string mini = "5";
			for (ll j = 1; j < len; j++) {
				maxi = maxi + "9";
			}
			for (ll j = 1; j < len; j++) {
				mini = "4" + mini;
			}
			ll maximum = stoll(maxi);
			ll minimum = stoll(mini);
			if (n <= maximum && n >= minimum) {
				total += (n - minimum + 1);
			}
			else if(n>maximum){
				total += (maximum - minimum + 1);
			}
			
		//	cout << mini << endl;
			//cout << maximum << endl;
			cout << total << endl;
		}
		
	}
}