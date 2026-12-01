#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);
vector<string> split(const string &);



/*
 * Complete the 'completeDiagonalSudokuGrid' function below.
 *
 * The function is expected to return a 2D_INTEGER_ARRAY.
 * The function accepts 2D_INTEGER_ARRAY grid as parameter.
 */

vector<vector<int>> completeDiagonalSudokuGrid(vector<vector<int>> grid) {
    vector<vector<int>> spots;
    int nr = grid.size();
    int nc = grid[0].size();
    for(int ir = 0; ir < nr; ir++)
        for(int ic = 0; ic < nc; ic++)
            if(grid[ir][ic] == 0) spots.push_back({ir, ic});
    int nspots = spots.size();
    if(nspots == 0) return grid;
    stack<int> stk;
    stk.push(1);
    while(!stk.empty()){
        int tt = stk.top();
        int ns = stk.size();
        int rr = spots[ns-1][0];
        int cc = spots[ns-1][1];
        if(grid[rr][cc] == 0) grid[rr][cc] = tt;
        else{
            stk.pop();
            grid[rr][cc] = 0;
            continue;
        }
        bool flag = false;
        for(int ic = 0; ic < 9; ic++){
            if(ic != cc && grid[rr][ic] == tt){
                flag = true;
                break;
            }
        }
        for(int ir = 0; ir < 9; ir++){
            if(ir != rr && grid[ir][cc] == tt){
                flag = true;
                break;
            }
        }
        if(rr == cc){
            for(int ii = 0; ii < 9; ii++){
                if(ii != rr && grid[ii][ii] == tt){
                    flag = true;
                    break;
                }
            }
        }
        if(rr == 8-cc){
            for(int ii = 0; ii < 9; ii++){
                if(ii != rr && grid[ii][8-ii] == tt){
                    flag = true;
                    break;
                }
            }
        }
        int sr = rr/3*3, sc = cc/3*3;
        for(int ir = sr; ir < sr+3; ir++){
            for(int ic = sc; ic <sc+3; ic++){
                if(ir == rr || ic == cc) continue;
                if(grid[ir][ic] == tt){
                    flag = true;
                    break;
                }
            }
        }
        //printf("%d %d %d flag=%d\n", rr, cc, tt, flag);
        if(flag){
            grid[rr][cc] = 0;
            stk.pop();
            if(tt < 9){ 
                stk.push(tt+1);
            }
        }else{
            if(ns < nspots)
                stk.push(1);
            if(ns == nspots) return grid;
        }
    }
    return grid; 
}

int main()
{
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

    vector<vector<int>> result = completeDiagonalSudokuGrid(grid);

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
