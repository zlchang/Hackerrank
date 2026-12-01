#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);



/*
 * Complete the 'findNextGreaterElementsWithDistance' function below.
 *
 * The function is expected to return a 2D_INTEGER_ARRAY.
 * The function accepts INTEGER_ARRAY readings as parameter.
 */

vector<vector<int>> findNextGreaterElementsWithDistance(vector<int> readings) {
    int n = readings.size();
    vector<vector<int>> res(n);
    for(int i = n-1; i >= 0; i--){
        if(i == n-1){
            res[i] = vector<int>{-1, -1};
            continue;
        }
        int j = i+1;
        //printf("%zu %zu\n", i, j);
        while(true){
            if(readings[i] < readings[j]){
                res[i] = vector<int>{readings[j], j-i};
                break;
            }else{
                if(res[j][1] == -1){
                    res[i] = vector<int>{-1, -1};
                    break;
                }else{
                    j = j+res[j][1];
                }
            }
        }
    }
    return res;
}

int main()
{
    string readings_count_temp;
    getline(cin, readings_count_temp);

    int readings_count = stoi(ltrim(rtrim(readings_count_temp)));

    vector<int> readings(readings_count);

    for (int i = 0; i < readings_count; i++) {
        string readings_item_temp;
        getline(cin, readings_item_temp);

        int readings_item = stoi(ltrim(rtrim(readings_item_temp)));

        readings[i] = readings_item;
    }

    vector<vector<int>> result = findNextGreaterElementsWithDistance(readings);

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
