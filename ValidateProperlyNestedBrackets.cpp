#include <bits/stdc++.h>

using namespace std;



/*
 * Complete the 'areBracketsProperlyMatched' function below.
 *
 * The function is expected to return a BOOLEAN.
 * The function accepts STRING code_snippet as parameter.
 */

bool areBracketsProperlyMatched(string code_snippet) {
    stack<char> stk;
    for(char s : code_snippet){
        if(s == '(' || s == '{' || s == '['){
            stk.push(s);
        }else if(s == ')'){
            if (stk.empty())
                return 0;
            else if (stk.top() == '(')
                stk.pop();
            else
                return 0;
        }else if(s == '}'){
            if (stk.empty())
                return 0;
            else if (stk.top() == '{')
                stk.pop();
            else
                return 0;
        }else if(s == ']'){
            if (stk.empty())
                return 0;
            else if (stk.top() == '[')
                stk.pop();
            else
                return 0;
        }
    }
    if(stk.empty()){
        return 1;
    }
    return 0;
}

int main()
{
    string code_snippet;
    getline(cin, code_snippet);

    bool result = areBracketsProperlyMatched(code_snippet);

    cout << result << "\n";

    return 0;
}
