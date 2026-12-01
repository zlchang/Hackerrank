#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);



/*
 * Complete the 'countInstallationSequences' function below.
 *
 * The function is expected to return a STRING.
 * The function accepts INTEGER n as parameter.
 */

string countInstallationSequences(int n) {
    string a="1", b="2";
    if(n<=1) return a;
    if(n==2) return b;
    for(int i=2; i < n; i++){
        string c;
        int ia = a.size()-1;
        int ib = b.size()-1;
        int r = 0;
        while(ia >= 0 || ib >= 0 || r > 0){
            int da = ia >= 0 ? a[ia]-'0':0;
            int db = ib >= 0 ? b[ib]-'0':0;
            int dc = da+db+r;
            c += '0'+dc%10;
            r = dc/10;
            //printf("%s\n", c.c_str());
            ia--;
            ib--;
        }
        reverse(c.begin(), c.end());
        a = b;
        b = c;
    }
    return b;
}

int main()
{
    string n_temp;
    getline(cin, n_temp);

    int n = stoi(ltrim(rtrim(n_temp)));

    string result = countInstallationSequences(n);

    cout << result << "\n";

    return 0;
}

string ltrim(const string &str) {
    string s(str);

    s.erase(
        s.begin(),
        find_if(s.begin(), s.end(), not1(ptr_fun<int, int>(isspace)))
    );

    return s;
}

string rtrim(const string &str) {
    string s(str);

    s.erase(
        find_if(s.rbegin(), s.rend(), not1(ptr_fun<int, int>(isspace))).base(),
        s.end()
    );

    return s;
}
