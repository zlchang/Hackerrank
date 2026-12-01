#include <bits/stdc++.h>

using namespace std;



/*
 * Complete the 'minTasksToCancelForNoConflict' function below.
 *
 * The function is expected to return a STRING_ARRAY.
 * The function accepts STRING digits as parameter.
 */

vector<string> minTasksToCancelForNoConflict(string digits) {
    map<int, vector<char>> code{{0, {'0'}}, {1, {'1'}}, {2, {'a', 'b', 'c'}}, {3, {'d', 'e', 'f'}}, {4, {'g', 'h', 'i'}}, {5, {'j', 'k', 'l'}}, {6, {'m', 'n', 'o'}}, {7, {'p', 'q', 'r', 's'}}, {8, {'t', 'u', 'v'}}, {9, {'w', 'x', 'y', 'z'}}
    };
    vector<string> res = {};
    queue<string> stk;
    stk.push(string());
    int n = digits.size();
    while(!stk.empty()){
        string str = stk.front();
        stk.pop();
        int i = str.size();
        if(i == n){
            res.push_back(str);
        }else{
            int j = digits[i]-'0';
            for(char e: code[j]){
                stk.push(str+e);
            }
        }
    }
    return res;
}

int main()
{
    string digits;
    getline(cin, digits);

    vector<string> result = minTasksToCancelForNoConflict(digits);

    for (size_t i = 0; i < result.size(); i++) {
        cout << result[i];

        if (i != result.size() - 1) {
            cout << "\n";
        }
    }

    cout << "\n";

    return 0;
}
