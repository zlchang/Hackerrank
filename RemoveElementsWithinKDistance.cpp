#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);



/*
 * Complete the 'debounceTimestamps' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER_ARRAY timestamps
 *  2. INTEGER K
 */

int debounceTimestamps(vector<int> timestamps, int K) {
    int n = timestamps.size();
    if(n <= 1) return n;
    int count = 1;
    int prev = 0;
    for(int j = 1; j < n; j++){
        if(timestamps[j] - timestamps[prev] < K)
            continue;
        prev = j;
        count++;
    }
    return count;
}

int main()
{
    string timestamps_count_temp;
    getline(cin, timestamps_count_temp);

    int timestamps_count = stoi(ltrim(rtrim(timestamps_count_temp)));

    vector<int> timestamps(timestamps_count);

    for (int i = 0; i < timestamps_count; i++) {
        string timestamps_item_temp;
        getline(cin, timestamps_item_temp);

        int timestamps_item = stoi(ltrim(rtrim(timestamps_item_temp)));

        timestamps[i] = timestamps_item;
    }

    string K_temp;
    getline(cin, K_temp);

    int K = stoi(ltrim(rtrim(K_temp)));

    int result = debounceTimestamps(timestamps, K);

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
