#include <bits/stdc++.h>

using namespace std;



/*
 * Complete the 'isAlphabeticPalindrome' function below.
 *
 * The function is expected to return a BOOLEAN.
 * The function accepts STRING code as parameter.
 */

bool isAlphabeticPalindrome(string code) {
    size_t n = code.size();
    string temp;
    for(size_t i = 0; i < n; i++){
        if(code[i] >= 'a' && code[i] <= 'z'){
            temp += code[i];
        }else if(code[i]>='A' and code[i] <= 'Z'){
            temp += 'a'+code[i]-'A';
        }
    }
    n = temp.size();
    for(size_t i = 0; i < n; i++){
        if(temp[i] != temp[n-1-i])
            return false;
    }
    return true;

}

int main()
{
    string code;
    getline(cin, code);

    bool result = isAlphabeticPalindrome(code);

    cout << result << "\n";

    return 0;
}
