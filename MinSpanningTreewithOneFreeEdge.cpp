#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);



/*
 * Complete the 'calculateMinimumSpanningTreeWeightWithFreeEdge' function below.
 *
 * The function is expected to return a LONG_INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. INTEGER m
 *  3. 2D_INTEGER_ARRAY edges
 */

long calculateMinimumSpanningTreeWeightWithFreeEdge(int n, int m, vector<vector<int>> edges) {
    //Prim's algorithm
    vector<vector<pair<int, int>>> gr(n);
    for(vector<int> &e: edges){
        int u = e[0];
        int v = e[1];
        int w = e[2];
        gr[u].push_back({v, w});
        gr[v].push_back({u, w});
    }
    vector<bool> visited(n, false);
    auto cmp = [](pair<int, int>a, pair<int, int>b){return a.second > b.second;};
    priority_queue<pair<int, int>, vector<pair<int, int>>, decltype(cmp)> pq(cmp);
    pq.push({0, 0});
    long sume = 0;
    long maxe = 0;
    while(!pq.empty()){
        pair<int, int> tt = pq.top();
        pq.pop();
        int u = tt.first;
        long w = tt.second;
        if(visited[u]) continue;
        visited[u] = true;
        sume = sume + w;
        if(maxe < w) maxe = w;
        for(pair<int, int> e: gr[u]){
            int v = e.first;
            if(!visited[v]){
                pq.push({v, e.second});
            }
        }
    }
    return sume-maxe;
}

int main()
{
    string n_temp;
    getline(cin, n_temp);

    int n = stoi(ltrim(rtrim(n_temp)));

    string m_temp;
    getline(cin, m_temp);

    int m = stoi(ltrim(rtrim(m_temp)));

    string edges_rows_temp;
    getline(cin, edges_rows_temp);

    int edges_rows = stoi(ltrim(rtrim(edges_rows_temp)));

    string edges_columns_temp;
    getline(cin, edges_columns_temp);

    int edges_columns = stoi(ltrim(rtrim(edges_columns_temp)));

    vector<vector<int>> edges(edges_rows);

    for (int i = 0; i < edges_rows; i++) {
        edges[i].resize(edges_columns);

        string edges_row_temp_temp;
        getline(cin, edges_row_temp_temp);

        vector<string> edges_row_temp = split(rtrim(edges_row_temp_temp));

        for (int j = 0; j < edges_columns; j++) {
            int edges_row_item = stoi(edges_row_temp[j]);

            edges[i][j] = edges_row_item;
        }
    }

    long result = calculateMinimumSpanningTreeWeightWithFreeEdge(n, m, edges);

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
