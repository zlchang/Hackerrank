#include <bits/stdc++.h>

using namespace std;



/*
 * Complete the 'isAnagram' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. STRING s
 *  2. STRING t
 */

int isAnagram(string s, string t) {
    vector<int> counts(26, 0);
    for(char a: s){
        counts[a-'a'] += 1;
    }
    for(char a: t){
        counts[a-'a'] -= 1;
    }
    for(int c: counts){
        if(c != 0)
            return 0;
    }
    return 1;
}

int main()
{
    string s;
    getline(cin, s);

    string t;
    getline(cin, t);

    int result = isAnagram(s, t);

    cout << result << "\n";

    return 0;
}
