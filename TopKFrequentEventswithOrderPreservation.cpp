#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);



/*
 * Complete the 'getTopKFrequentEvents' function below.
 *
 * The function is expected to return an INTEGER_ARRAY.
 * The function accepts following parameters:
 *  1. INTEGER_ARRAY events
 *  2. INTEGER k
 */

vector<int> getTopKFrequentEvents(vector<int> events, int k) {
    unordered_map<int, vector<int>> umap;
    int i = 0;
    for(int e: events){
        if(umap.find(e) != umap.end()){
            umap[e][0] += 1;
        }else{
            umap[e] = vector<int>{1, i};
        }
        i++;
    }
    vector<vector<int>> arr;
    for(pair<const int, vector<int>> p: umap){
        vector<int> v = p.second;
        arr.push_back(vector<int>{p.first, v[0], v[1]});
    }
    sort(arr.begin(), arr.end(), [](vector<int> a, vector<int> b){ return (a[1] > b[1]) || (a[1] == b[1] && a[2] < b[2]);});
    vector<int> res;
    
    for(int i = 0; i < k; i++){
        res.push_back(arr[i][0]);
    }
    return res;
}

int main()
{
    string events_count_temp;
    getline(cin, events_count_temp);

    int events_count = stoi(ltrim(rtrim(events_count_temp)));

    vector<int> events(events_count);

    for (int i = 0; i < events_count; i++) {
        string events_item_temp;
        getline(cin, events_item_temp);

        int events_item = stoi(ltrim(rtrim(events_item_temp)));

        events[i] = events_item;
    }

    string k_temp;
    getline(cin, k_temp);

    int k = stoi(ltrim(rtrim(k_temp)));

    vector<int> result = getTopKFrequentEvents(events, k);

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
