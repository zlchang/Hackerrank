#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);



/*
 * Complete the 'countValidSubarrays' function below.
 *
 * The function is expected to return a LONG_INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. INTEGER_ARRAY a
 *  3. INTEGER k
 */

long countValidSubarrays(int n, vector<int> a, int k) {
    deque<long> dmax;
    deque<long> dmin;
    long l = 0;
    long res = 0;
    //printf("n=%d\n", n);
    for(long r = 0; r < n; r++){
        while(!dmax.empty() && a[dmax.back()] <= a[r]){
            dmax.pop_back();
        }
        dmax.push_back(r);
        while(!dmin.empty() && a[dmin.back()] >= a[r]){
            dmin.pop_back();
        }
        dmin.push_back(r);
        while(!dmax.empty() && !dmin.empty() && a[dmax.front()]-a[dmin.front()] > k){
            while(!dmax.empty() && dmax.front() <= l){
                dmax.pop_front();
            }
            while(!dmin.empty() && dmin.front() <= l){
                dmin.pop_front();
            }
            l++;
        }
        res += r-l+1;
    }
    return res;
}


int main()
{
    string n_temp;
    getline(cin, n_temp);

    int n = stoi(ltrim(rtrim(n_temp)));

    string a_count_temp;
    getline(cin, a_count_temp);

    int a_count = stoi(ltrim(rtrim(a_count_temp)));

    vector<int> a(a_count);

    for (int i = 0; i < a_count; i++) {
        string a_item_temp;
        getline(cin, a_item_temp);

        int a_item = stoi(ltrim(rtrim(a_item_temp)));

        a[i] = a_item;
    }

    string k_temp;
    getline(cin, k_temp);

    int k = stoi(ltrim(rtrim(k_temp)));

    long result = countValidSubarrays(n, a, k);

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
