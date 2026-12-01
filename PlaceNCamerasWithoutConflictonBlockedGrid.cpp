#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);



/*
 * Complete the 'canPlaceSecurityCameras' function below.
 *
 * The function is expected to return a BOOLEAN.
 * The function accepts following parameters:
 *  1. INTEGER N
 *  2. 2D_INTEGER_ARRAY grid
 */

bool canPlaceSecurityCameras(int N, vector<vector<int>> grid) {
    int nrows = grid.size();
    if(nrows == 0 || nrows < N)
        return false;
    int ncols = grid[0].size();
    if(ncols == 0 || ncols < N)
        return false;
    stack<vector<int>> stk;
    for(int ic = 0; ic < ncols; ic++){
        if(grid[0][ic] == 0) stk.push(vector<int>{0, ic});
    }
    vector<vector<int>> visited(nrows, vector<int>(ncols, 0));
    while(!stk.empty()){
        vector<int> top = stk.top();
        int ti = top[0], tj = top[1];
        if(visited[ti][tj]){
            stk.pop();
            visited[ti][tj] = 0;
            if(ti == nrows-1) return true;
            continue;
        }
        visited[ti][tj] = 1;
        int si = ti+1;
        if(si < nrows){
            for(int ic = 0; ic < ncols; ic++){
                if(grid[si][ic]) continue;
                bool flag = false;
                for(int id = 0; id < nrows; id++){
                    if(si+id < nrows && ic+id < ncols && visited[si+id][ic+id]){
                        flag = true;
                        break;
                    }
                    if(si+id < nrows && ic-id >= 0 && visited[si+id][ic-id]){
                        flag = true;
                        break;
                    }
                    if(si-id >=0 && ic+id < ncols && visited[si-id][ic+id]){
                        flag = true;
                        break;
                    }
                    if(si-id >=0 && ic-id >=0 && visited[si-id][ic-id]){
                        flag = true;
                        break;
                    }
                }
                if(flag) continue;
                for(int ir =0; ir < si; ir++){
                    if(visited[ir][ic]) flag = true;
                }
                if(flag) continue;
                stk.push(vector<int>{si, ic});
                }
            }
    }
    return false;
}

int main()
{
    string N_temp;
    getline(cin, N_temp);

    int N = stoi(ltrim(rtrim(N_temp)));

    string grid_rows_temp;
    getline(cin, grid_rows_temp);

    int grid_rows = stoi(ltrim(rtrim(grid_rows_temp)));

    string grid_columns_temp;
    getline(cin, grid_columns_temp);

    int grid_columns = stoi(ltrim(rtrim(grid_columns_temp)));

    vector<vector<int>> grid(grid_rows);

    for (int i = 0; i < grid_rows; i++) {
        grid[i].resize(grid_columns);

        string grid_row_temp_temp;
        getline(cin, grid_row_temp_temp);

        vector<string> grid_row_temp = split(rtrim(grid_row_temp_temp));

        for (int j = 0; j < grid_columns; j++) {
            int grid_row_item = stoi(grid_row_temp[j]);

            grid[i][j] = grid_row_item;
        }
    }

    bool result = canPlaceSecurityCameras(N, grid);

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
