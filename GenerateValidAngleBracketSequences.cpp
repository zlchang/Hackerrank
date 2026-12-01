#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);



/*
 * Complete the 'generateAngleBracketSequences' function below.
 *
 * The function is expected to return a STRING_ARRAY.
 * The function accepts INTEGER n as parameter.
 */
vector<string> generateAngleBracketSequences(int n) {
    stack<string> stk;
    string str;
    stack<int> left;
    stack<int> right;
    stk.push(str);
    left.push(n);
    right.push(n);
    vector<string> res;
    while(!stk.empty()){
        string ss = stk.top();
        int ll = left.top();
        int rr = right.top();
        stk.pop(); left.pop(); right.pop();
        if(ll == 0 && rr == 0){
            res.push_back(ss);
        }
        if(rr > 0 && ll < rr){
            stk.push(ss+'>');
            left.push(ll);
            right.push(rr-1);
        }
        if(ll > 0 && ll <= rr){
            stk.push(ss+'<');
            left.push(ll-1);
            right.push(rr);
        }
    }
    return res;
}

int main()
{
    string n_temp;
    getline(cin, n_temp);

    int n = stoi(ltrim(rtrim(n_temp)));

    vector<string> result = generateAngleBracketSequences(n);

    for (size_t i = 0; i < result.size(); i++) {
        cout << result[i];

        if (i != result.size() - 1) {
            cout << "\n";
        }
    }

    cout << "\n";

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
