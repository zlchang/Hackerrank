#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);



/*
 * Complete the 'findLongestArithmeticProgression' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER_ARRAY arr
 *  2. INTEGER k
 */

int findLongestArithmeticProgression(vector<int> arr, int k) {
    unordered_map<int, bool> elmt;
    for(int a: arr){
        if(elmt.find(a) == elmt.end()){
            elmt.insert({a, false});
        }
    }
    int res = 0;
    for(pair<const int, bool> &p: elmt){
        if(p.second) continue;
        p.second = true;
        int cntr = 1;
        int ai = p.first;
        while(elmt.find(ai+k) != elmt.end()){
            cntr++;
            ai = ai+k;
            elmt[ai] = true;
        }
        ai = p.first;
        while(elmt.find(ai-k) != elmt.end()){
            cntr++;
            ai = ai-k;
            elmt[ai] = true;
        }
        if(cntr > res) res = cntr;   
    }
    return res;
}

int main()
{
    string arr_count_temp;
    getline(cin, arr_count_temp);

    int arr_count = stoi(ltrim(rtrim(arr_count_temp)));

    vector<int> arr(arr_count);

    for (int i = 0; i < arr_count; i++) {
        string arr_item_temp;
        getline(cin, arr_item_temp);

        int arr_item = stoi(ltrim(rtrim(arr_item_temp)));

        arr[i] = arr_item;
    }

    string k_temp;
    getline(cin, k_temp);

    int k = stoi(ltrim(rtrim(k_temp)));

    int result = findLongestArithmeticProgression(arr, k);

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
