#include <iostream>
#include <vector>
#include <string>
using namespace std;


bool check(string& substring, vector<string>& codes) {

    int s = substring.size();
    vector<bool> ok(s + 1, false); 

    ok[0] = true; 

    for (int i = 0; i < s; i++) {

        if (!ok[i]) {
            continue;
        }

        for (auto code : codes) {       
            int len = code.size();
            if (i + len <= s && substring.substr(i, len) == code) {
                ok[i + len] = true;
            }
        }
    }
    return ok[s];

}

int main() {

    int k;
    cin >> k;
    string str;
    cin >> str;

    vector<string> codes(k);

    for (int i = 0; i < k; i++) {
        cin >> codes[i];
    }

    string encoded;
    for (char c : str) {
        int i = ('A' <= c && c <= 'Z') ? c - 65 : c - 71;
        encoded += codes[i];
    }

    int n = encoded.size();
    vector<int> dp(n + 1, -1);
    dp[0] = 0;

    for (int i = 0; i < n; i++) {

        if (dp[i] == -1) continue;

        for (int j = i + 1; j <= n; j++) {
            string piece = encoded.substr(i, j - i);

            if (check(piece, codes) == false) {
                dp[j] = max(dp[j], dp[i] + 1);
            }
        }
    }

    cout << dp[n] << endl;

    return 0;
    
}