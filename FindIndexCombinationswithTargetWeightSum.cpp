#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);



/*
 * Complete the 'findCombinationsByWeightIndices' function below.
 *
 * The function is expected to return a 2D_INTEGER_ARRAY.
 * The function accepts following parameters:
 *  1. INTEGER_ARRAY weights
 *  2. INTEGER capacity
 */
void print_vec(const vector<vector<int>> prev)
{
   for(auto vp: prev){
        for(auto vi: vp){
            printf("%d,", vi);
        }
        printf("\n");
    } 
}
vector<vector<int>> findCombinationsByWeightIndices(vector<int> weights, int capacity) {
    vector<vector<vector<int>>> prev(capacity+1);
    int n = static_cast<int>(weights.size());
    for(int i = 0; i < n ; i++){
        int w = weights[i];
        //printf("w=%d\n", w);
        vector<vector<vector<int>>> curr(capacity+1);
        for(int k = 0; k <= capacity; k++){
            curr[k] = prev[k];
            for(int wj = w, j = 1; w*j <= capacity; j++){
                wj = w*j;
                if(k-wj < 0) continue;
                if(k != wj && prev[k-wj].size() == 0) continue;
                vector<vector<int>> pj = prev[k-wj];
                for(auto& v: pj){
                    for(int l = 0; l < j; l++)
                        v.push_back(i);
                }
                if(k == wj)
                    pj.push_back(vector<int>(j, i)); 
                //printf("k=%d, wi=%d\n", k, wj);

                curr[k].insert(curr[k].end(), pj.begin(), pj.end());
                if(k != capacity) continue;
                //printf("curr[%d]:\n", k);
                //print_vec(curr[k]);
            }          
        }
        prev = curr;
        //printf("prev %d:\n", i);
        //print_vec(prev[w]);
        curr.clear();
    }
    //printf("res:\n");
    //print_vec(prev[capacity]);
        
    return prev[capacity];
}

int main()
{
    string weights_count_temp;
    getline(cin, weights_count_temp);

    int weights_count = stoi(ltrim(rtrim(weights_count_temp)));

    vector<int> weights(weights_count);

    for (int i = 0; i < weights_count; i++) {
        string weights_item_temp;
        getline(cin, weights_item_temp);

        int weights_item = stoi(ltrim(rtrim(weights_item_temp)));

        weights[i] = weights_item;
    }

    string capacity_temp;
    getline(cin, capacity_temp);

    int capacity = stoi(ltrim(rtrim(capacity_temp)));

    vector<vector<int>> result = findCombinationsByWeightIndices(weights, capacity);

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
