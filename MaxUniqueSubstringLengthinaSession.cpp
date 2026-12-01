#include <bits/stdc++.h>

using namespace std;



/*
 * Complete the 'maxDistinctSubstringLengthInSessions' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts STRING sessionString as parameter.
 */

int maxDistinctSubstringLengthInSessions(string sessionString) {
    vector<bool> flag(26, false);
    int counter = 0;
    int res = 0;
    for(char c : sessionString){
        if(c == '*'){
            for(size_t i = 0; i < 26; i++)
                flag[i] = false;
            if(counter > res) res = counter;
            counter = 0;
        }else{
            int i = c - 'a';
            if(!flag[i]){
                counter++;
                flag[i] = true;
            }
        }
    }
    if(counter > res) res = counter;
    return res;
}

int main()
{
    string sessionString;
    getline(cin, sessionString);

    int result = maxDistinctSubstringLengthInSessions(sessionString);

    cout << result << "\n";

    return 0;
}
