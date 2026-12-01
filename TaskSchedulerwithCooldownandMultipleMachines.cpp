#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);



/*
 * Complete the 'calculateMinimumTimeUnits' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER_ARRAY tasks
 *  2. INTEGER m
 *  3. INTEGER k
 */

int calculateMinimumTimeUnits(vector<int> tasks, int m, int k) {
    int n = static_cast<int>(tasks.size());
    if(n == 0) return 0;
    unordered_map<int, int> freq;
    freq.reserve(n);
    for(const int& t: tasks){
        freq[t]++;
    }
    int max_freq = 0;
    for(const auto &[t, f]: freq){
        if((f+m-1)/m > max_freq) max_freq = (f+m-1)/m;
    }
    int count_max = 0;
    for(const auto &[t, f]: freq){
        if((f+m-1)/m == max_freq) count_max += f - (max_freq-1)*m;
    }
    int capacity = (n+m-1)/m;
    int leftover = (count_max+m-1)/m;
    int cooldown = (max_freq-1)*(k+1)+leftover;
    return max(capacity, cooldown);
}

int main()
{
    string tasks_count_temp;
    getline(cin, tasks_count_temp);

    int tasks_count = stoi(ltrim(rtrim(tasks_count_temp)));

    vector<int> tasks(tasks_count);

    for (int i = 0; i < tasks_count; i++) {
        string tasks_item_temp;
        getline(cin, tasks_item_temp);

        int tasks_item = stoi(ltrim(rtrim(tasks_item_temp)));

        tasks[i] = tasks_item;
    }

    string m_temp;
    getline(cin, m_temp);

    int m = stoi(ltrim(rtrim(m_temp)));

    string k_temp;
    getline(cin, k_temp);

    int k = stoi(ltrim(rtrim(k_temp)));

    int result = calculateMinimumTimeUnits(tasks, m, k);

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
