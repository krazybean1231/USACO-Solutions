#include <bits/stdc++.h>
using namespace std;
using ll = long long;
//a=97
//z=122
set<string> moos;
int moo[26+97][26+97];
int main() {
	int n, minn;
	cin >> n >> minn;
	string s;
	cin >> s;
	s = "##" + s;
	s = s + "##";
	for (int i = 2; i < n; i++) {
		string sub = s.substr(i, 3);
		int one = sub[0];
		int two = sub[1];
		int three = sub[2];
		if (sub[0] != sub[1] && sub[1] == sub[2]) {
			moo[one][two]++;
			if (moo[one][two] >= minn) {
				moos.insert(sub);
			}
		}
	}
	
	for (int i = 2; i < n; i++) {
		string sub = s.substr(i, 3);
		int one = sub[0];
		int two = sub[1];
		int three = sub[2];
		//cout << two << " " << three << endl;
		if (two == three) {
			for (int j = 97; j < 97 + 26; j++) { //check for destruction
				//cout << moo[j][two] << " "  endl;
				if (moo[j][two] == minn - 1 && j!=one) {
				///	cout << "test" << endl;
					char c = j;
					string str = "";
					str = str + c;
					str = str + sub[1];
					str = str + sub[1];

			//		cout << str << "1" << endl;
					if (str != s.substr(i - 1, 3) && str != s.substr(i - 2, 3))
						moos.insert(str);
				}
			}
		}
		if (one != three &&two!=three) {
			if (moo[one][three] == minn - 1) {
				string str = "";
				str = str + sub[0];
				str = str + sub[2];
				str = str + sub[2];
			//	cout << str << "2" << endl;
			//	if(str==s.substr())
				if (str != s.substr(i - 1, 3) && str != s.substr(i + 1, 3))
					moos.insert(str);
			}
		}
		if (one != two && two!=three) {
			if (moo[one][two] == minn - 1) {
				string str = "";
				str = str + sub[0];
				str = str + sub[1];
				str = str + sub[1];
				if (str != s.substr(i+1,3)&& str != s.substr(i + 2, 3)) {
			//		cout << s.substr(i + 1, 3) << " " << s.substr(i + 2, 3) << endl;
					moos.insert(str);
				}
				
			}
		}
	}
	cout << moos.size() << endl;
	for (int i = 0; i < moos.size(); i++) {
		cout << *next(moos.begin(), i) << endl;;
	}
}