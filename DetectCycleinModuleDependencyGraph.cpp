#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);



/*
 * Complete the 'hasCircularDependency' function below.
 *
 * The function is expected to return a BOOLEAN.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. 2D_INTEGER_ARRAY dependencies
 */

bool hasCircularDependency(int n, vector<vector<int>> dependencies) {
    vector<int> visited(n, 0);
    vector<int> rec(n, 0);
    vector<vector<int>> graph(n);
    for(vector<int> dd: dependencies){
        int u = dd[0];
        int v = dd[1];
        graph[u].push_back(v);
    }
    for(int i = 0; i < n; i++){
        stack<int> stk;
        if(!visited[i]){
            stk.push(i);
            rec[i] = 1;
        }
        while(!stk.empty()){
            int u = stk.top();
            if(visited[u] == 1){
                rec[u] = 0;
                stk.pop();
            }else{
                visited[u] = 1;
                rec[u] = 1;
                for(int v: graph[u]){
                    if(rec[v] == 1){
                        return true;
                    }
                    if(!visited[v]) stk.push(v);
                }
            }
        }
    }
    return false;
}

int main()
{
    string n_temp;
    getline(cin, n_temp);

    int n = stoi(ltrim(rtrim(n_temp)));

    string dependencies_rows_temp;
    getline(cin, dependencies_rows_temp);

    int dependencies_rows = stoi(ltrim(rtrim(dependencies_rows_temp)));

    string dependencies_columns_temp;
    getline(cin, dependencies_columns_temp);

    int dependencies_columns = stoi(ltrim(rtrim(dependencies_columns_temp)));

    vector<vector<int>> dependencies(dependencies_rows);

    for (int i = 0; i < dependencies_rows; i++) {
        dependencies[i].resize(dependencies_columns);

        string dependencies_row_temp_temp;
        getline(cin, dependencies_row_temp_temp);

        vector<string> dependencies_row_temp = split(rtrim(dependencies_row_temp_temp));

        for (int j = 0; j < dependencies_columns; j++) {
            int dependencies_row_item = stoi(dependencies_row_temp[j]);

            dependencies[i][j] = dependencies_row_item;
        }
    }

    bool result = hasCircularDependency(n, dependencies);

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
