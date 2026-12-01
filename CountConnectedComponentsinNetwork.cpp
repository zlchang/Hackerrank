#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);



/*
 * Complete the 'countIsolatedCommunicationGroups' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. 2D_INTEGER_ARRAY links
 *  2. INTEGER n
 */

int countIsolatedCommunicationGroups(vector<vector<int>> links, int n) {
    vector<int> visited(n, 0);
    vector<vector<int>> graph(n);
    for(vector<int> ll: links){
        int u = ll[0];
        int v = ll[1];
        graph[u].push_back(v);
        graph[v].push_back(u);
    }
    int counter = 0;
    for(int i = 0; i < n; i++){
        stack<int> stk;
        if(!visited[i]){
            stk.push(i);
            counter++;
        }
        while(!stk.empty()){
            int u = stk.top();
            if(visited[u]) stk.pop();
            else{
                visited[u] = 1;
                for(int v: graph[u]){
                    if(!visited[v]) stk.push(v);
                }
            }
        }
    }
    return counter;
}

int main()
{
    string links_rows_temp;
    getline(cin, links_rows_temp);

    int links_rows = stoi(ltrim(rtrim(links_rows_temp)));

    string links_columns_temp;
    getline(cin, links_columns_temp);

    int links_columns = stoi(ltrim(rtrim(links_columns_temp)));

    vector<vector<int>> links(links_rows);

    for (int i = 0; i < links_rows; i++) {
        links[i].resize(links_columns);

        string links_row_temp_temp;
        getline(cin, links_row_temp_temp);

        vector<string> links_row_temp = split(rtrim(links_row_temp_temp));

        for (int j = 0; j < links_columns; j++) {
            int links_row_item = stoi(links_row_temp[j]);

            links[i][j] = links_row_item;
        }
    }

    string n_temp;
    getline(cin, n_temp);

    int n = stoi(ltrim(rtrim(n_temp)));

    int result = countIsolatedCommunicationGroups(links, n);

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
