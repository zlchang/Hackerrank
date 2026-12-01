#include <bits/stdc++.h>

using namespace std;



/*
 * Complete the 'isNonTrivialRotation' function below.
 *
 * The function is expected to return a BOOLEAN.
 * The function accepts following parameters:
 *  1. STRING s1
 *  2. STRING s2
 */

bool isNonTrivialRotation(string s1, string s2) {
    size_t n1 = s1.size();
    size_t n2 = s2.size();
    if(n1 != n2 || s1 == s2)
        return 0;
    string s3 = s1+s1;
    if (s3.find(s2) != std::string::npos) {
        return 1;
    }
    return 0;
}

int main()
{
    string s1;
    getline(cin, s1);

    string s2;
    getline(cin, s2);

    bool result = isNonTrivialRotation(s1, s2);

    cout << result << "\n";

    return 0;
}
