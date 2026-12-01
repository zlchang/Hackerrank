#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);



/*
 * Complete the 'longestAlternatingSubstring' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. STRING s
 *  2. INTEGER k
 */

int longestAlternatingSubstring(string s, int k) {
    int n = s.size();
    if (n == 0) return 0;

    int enda = 0;
    int endb = 0;
    int la = 0; //starts with 0
    int lb = 0; //starts with 1
    int edita = 0;
    int editb = 0;
    int res = 1;
    int left = 0;
    while(enda < n && endb <= n){
        //starts with 0
        //printf("a %d start=%d\n", i, start);
        int tmpedit = edita;
        if(left > 0)
            edita = s[left-1] == '1' ? editb:editb-1;
        int tmps = left < endb ? endb : left;
        edita = left < endb ? edita:0;
        int right = tmps;
        while(right < n && edita <= k){
            int l = right-left;
            if((l%2 == 1 && s[right] == '0') || (l%2 == 0 && s[right] == '1')){
                edita++;
            }
            if(edita <= k) right++;
        }
        la = right-left;
        //printf("a %d %d %d %d %d\n", i, endb, editb, edita, la);
        if(res < la) res = la;
        int tmpa = right;
        //starts with 1
        if(left > 0)
            editb = s[left-1] == '0' ? tmpedit:tmpedit-1;;
        tmps = left < enda ? enda : left;
        editb = left < enda ? editb : 0;
        right = tmps;
        //if(s[start] == '0'&& editb == k+1) editb -= 1;
        while(right < n && editb <= k){
            int l = right-left;
            if((l%2 == 1 && s[right] == '1') || (l%2 == 0 && s[right] == '0')){
                editb++;
            }
            if(editb <= k) right++;
        }
        lb = right-left;
        //printf("b %d %d\n", i, lb);
        if(res < lb) res = lb;
        endb = right;
        editb = editb > k ? k: editb;
        enda = tmpa;
        edita = edita > k ? k: edita;
        left++;
    }
    return res;
}

int main()
{
    string s;
    getline(cin, s);

    string k_temp;
    getline(cin, k_temp);

    int k = stoi(ltrim(rtrim(k_temp)));

    int result = longestAlternatingSubstring(s, k);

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
