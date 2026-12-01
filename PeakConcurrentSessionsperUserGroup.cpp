#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);



/*
 * Complete the 'computeGroupPeakConcurrency' function below.
 *
 * The function is expected to return a 2D_INTEGER_ARRAY.
 * The function accepts 2D_STRING_ARRAY events as parameter.
 */

vector<vector<int>> computeGroupPeakConcurrency(vector<vector<string>> events) {
    size_t n = events.size();
    vector<size_t> order(n);
    iota(order.begin(), order.end(), 0);
    sort(order.begin(), order.end(), [&events](size_t &a, size_t &b){ if(events[a][0] == events[b][0]) return events[a][3] < events[b][3]; else return stoi(events[a][0]) < stoi(events[b][0]);});
    unordered_map<int, int> umap(0); 
    unordered_map<int, int> umap_max(0); 
    for(size_t i:  order){
        int gid = stoi(events[i][2]);
        string event_type = events[i][3];
        if(event_type == "login"){ 
            umap[gid]++;
            umap_max[gid] = max(umap_max[gid], umap[gid]);
        }else umap[gid]--;
    }
    vector<vector<int>> res;
    for(const auto& [gid, cntr]: umap_max){
        res.push_back({gid, cntr});
    }
    sort(res.begin(), res.end(), [](vector<int> &a, vector<int> &b){ return a[0] < b[0];});
    return res;
}

int main()
{
    string events_rows_temp;
    getline(cin, events_rows_temp);

    int events_rows = stoi(ltrim(rtrim(events_rows_temp)));

    string events_columns_temp;
    getline(cin, events_columns_temp);

    int events_columns = stoi(ltrim(rtrim(events_columns_temp)));

    vector<vector<string>> events(events_rows);

    for (int i = 0; i < events_rows; i++) {
        events[i].resize(events_columns);

        string events_row_temp_temp;
        getline(cin, events_row_temp_temp);

        vector<string> events_row_temp = split(rtrim(events_row_temp_temp));

        for (int j = 0; j < events_columns; j++) {
            string events_row_item = events_row_temp[j];

            events[i][j] = events_row_item;
        }
    }

    vector<vector<int>> result = computeGroupPeakConcurrency(events);

    for (size_t i = 0; i < result.size(); i++) {
        for (size_t j = 0; j < result[i].size(); j++) {
            cout << result[i][j];

            if (j != result[i].size() - 1) {
                cout << " ";
            }
        }

        if (i != result.size() - 1) {
            cout << "\n";
        }
    }

    cout << "\n";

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

vector<string> split(const string &str) {
    vector<string> tokens;

    string::size_type start = 0;
    string::size_type end = 0;

    while ((end = str.find(" ", start)) != string::npos) {
        tokens.push_back(str.substr(start, end - start));

        start = end + 1;
    }

    tokens.push_back(str.substr(start));

    return tokens;
}
