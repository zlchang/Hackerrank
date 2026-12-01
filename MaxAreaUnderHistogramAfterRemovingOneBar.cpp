#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);



/*
 * Complete the 'computeMaxRectangleAreaWithOneRemoval' function below.
 *
 * The function is expected to return a LONG_INTEGER.
 * The function accepts INTEGER_ARRAY heights as parameter.
 */

long computeMaxRectangleAreaWithOneRemoval(vector<int> heights) {
    int n = heights.size();
    vector<int> left(n, -1);
    vector<int> right(n, n);
    stack<int> stk;
    for(int i = 0; i < n; i++){
        int h = heights[i];
        while(!stk.empty() && heights[stk.top()] >= h){
            stk.pop();
        }
        left[i] = stk.empty() ? -1 : stk.top();
        stk.push(i);
    }
    stk = {};
    for(int i = n-1; i > -1; i--){
        int h = heights[i];
        while(!stk.empty() && heights[stk.top()] >= h){
            stk.pop();
        }
        right[i] = stk.empty() ? n : stk.top();
        stk.push(i);
    }
    long res = 0;
    for(int i = 0; i < n; i++){
        int li = left[i];
        int ri = right[i];
        long wi = ri-li-1;
        long hi = heights[i];
        long ai = hi*wi;
        if(li != -1){
            int lj = left[li];
            wi = ri-lj-2;
            ai = max(ai, wi*hi);
        }else{
            wi = ri-1;
            ai = max(ai, wi*hi);
        }     
        if(ri != n){
            int rj = right[ri];
            wi = rj-li-2;
            ai = max(ai, wi*hi);
        }else{
            wi = n-li-2;
            ai = max(ai, wi*hi);
        }
        res = max(res, ai);
    }
    return res;
}

int main()
{
    string heights_count_temp;
    getline(cin, heights_count_temp);

    int heights_count = stoi(ltrim(rtrim(heights_count_temp)));

    vector<int> heights(heights_count);

    for (int i = 0; i < heights_count; i++) {
        string heights_item_temp;
        getline(cin, heights_item_temp);

        int heights_item = stoi(ltrim(rtrim(heights_item_temp)));

        heights[i] = heights_item;
    }

    long result = computeMaxRectangleAreaWithOneRemoval(heights);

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
