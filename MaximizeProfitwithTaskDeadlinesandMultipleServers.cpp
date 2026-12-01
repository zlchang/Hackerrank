#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);



/*
 * Complete the 'maximizeParallelTaskProfit' function below.
 *
 * The function is expected to return a LONG_INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. INTEGER m
 *  3. INTEGER_ARRAY deadlines
 *  4. INTEGER_ARRAY profits
 */

long maximizeParallelTaskProfit(int n, int m, vector<int> deadlines, vector<int> profits) {
    vector<vector<int>> bydl(n);
    for(int i = 0; i < n; i++){
        int d = deadlines[i];
        if(d > n) d = n;
        int p = profits[i];
        bydl[d-1].push_back(p);
    }
    priority_queue<int, vector<int>> pq;
    long res = 0;
    for(int i = n; i > 0; i--){
        for(int p: bydl[i-1])
            pq.push(p);
        int j = 0;
        while(!pq.empty() && j < m){
            int p = pq.top();
            pq.pop();  
            //printf("p=%d\n", p);
            res += p;
            j++;
        }
    }
    return res;
}

int main()
{
    string n_temp;
    getline(cin, n_temp);

    int n = stoi(ltrim(rtrim(n_temp)));

    string m_temp;
    getline(cin, m_temp);

    int m = stoi(ltrim(rtrim(m_temp)));

    string deadlines_count_temp;
    getline(cin, deadlines_count_temp);

    int deadlines_count = stoi(ltrim(rtrim(deadlines_count_temp)));

    vector<int> deadlines(deadlines_count);

    for (int i = 0; i < deadlines_count; i++) {
        string deadlines_item_temp;
        getline(cin, deadlines_item_temp);

        int deadlines_item = stoi(ltrim(rtrim(deadlines_item_temp)));

        deadlines[i] = deadlines_item;
    }

    string profits_count_temp;
    getline(cin, profits_count_temp);

    int profits_count = stoi(ltrim(rtrim(profits_count_temp)));

    vector<int> profits(profits_count);

    for (int i = 0; i < profits_count; i++) {
        string profits_item_temp;
        getline(cin, profits_item_temp);

        int profits_item = stoi(ltrim(rtrim(profits_item_temp)));

        profits[i] = profits_item;
    }

    long result = maximizeParallelTaskProfit(n, m, deadlines, profits);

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
