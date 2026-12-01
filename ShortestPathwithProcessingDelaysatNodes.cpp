#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);



/*
 * Complete the 'computeShortestDeliveryTimes' function below.
 *
 * The function is expected to return an INTEGER_ARRAY.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. INTEGER_ARRAY handlingTimes
 *  3. INTEGER m
 *  4. 2D_INTEGER_ARRAY routes
 *  5. INTEGER source
 */

vector<int> computeShortestDeliveryTimes(int n, vector<int> handlingTimes, int m, vector<vector<int>> routes, int source) {
    vector<vector<pair<int, int>>> gr(n);
    for(vector<int> r: routes){
        int u = r[0];
        int v = r[1];
        int w = u == source ? r[2]: handlingTimes[u]+r[2];
        gr[u].push_back(pair<int, int>{v, w});
    }
    vector<int> dist(n, -1);
    auto cmp = [](pair<int, int> a, pair<int, int> b){ return a.first > b.first;};
    priority_queue<pair<int, int>, vector<pair<int, int>>, decltype(cmp)> pq(cmp);
    pq.push(pair<int, int>{0, source});
    while(!pq.empty()){
        pair<int, int> tt = pq.top();
        pq.pop();
        int d = tt.first;
        int u = tt.second;
        //printf("%d %d\n", u, d);
        if(dist[u] == -1){
            dist[u] = d;
            for(pair<int, int> ee: gr[u]){
                int v = ee.first;
                int w = ee.second;
                int dv = dist[u]+w;
                pq.push(pair<int, int>{dv, v}); 
            }
        }
    }
    return dist;
}

int main()
{
    string n_temp;
    getline(cin, n_temp);

    int n = stoi(ltrim(rtrim(n_temp)));

    string handlingTimes_count_temp;
    getline(cin, handlingTimes_count_temp);

    int handlingTimes_count = stoi(ltrim(rtrim(handlingTimes_count_temp)));

    vector<int> handlingTimes(handlingTimes_count);

    for (int i = 0; i < handlingTimes_count; i++) {
        string handlingTimes_item_temp;
        getline(cin, handlingTimes_item_temp);

        int handlingTimes_item = stoi(ltrim(rtrim(handlingTimes_item_temp)));

        handlingTimes[i] = handlingTimes_item;
    }

    string m_temp;
    getline(cin, m_temp);

    int m = stoi(ltrim(rtrim(m_temp)));

    string routes_rows_temp;
    getline(cin, routes_rows_temp);

    int routes_rows = stoi(ltrim(rtrim(routes_rows_temp)));

    string routes_columns_temp;
    getline(cin, routes_columns_temp);

    int routes_columns = stoi(ltrim(rtrim(routes_columns_temp)));

    vector<vector<int>> routes(routes_rows);

    for (int i = 0; i < routes_rows; i++) {
        routes[i].resize(routes_columns);

        string routes_row_temp_temp;
        getline(cin, routes_row_temp_temp);

        vector<string> routes_row_temp = split(rtrim(routes_row_temp_temp));

        for (int j = 0; j < routes_columns; j++) {
            int routes_row_item = stoi(routes_row_temp[j]);

            routes[i][j] = routes_row_item;
        }
    }

    string source_temp;
    getline(cin, source_temp);

    int source = stoi(ltrim(rtrim(source_temp)));

    vector<int> result = computeShortestDeliveryTimes(n, handlingTimes, m, routes, source);

    for (size_t i = 0; i < result.size(); i++) {
        cout << result[i];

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
