#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);



/*
 * Complete the 'findTaskPairForSlot' function below.
 *
 * The function is expected to return an INTEGER_ARRAY.
 * The function accepts following parameters:
 *  1. INTEGER_ARRAY taskDurations
 *  2. INTEGER slotLength
 */

vector<int> findTaskPairForSlot(vector<int> taskDurations, int slotLength) {
    vector<int> res = {-1, -1};
    unordered_map<int, int> umap;
    int i = 0;
    for(int dd : taskDurations){
        if(umap.find(slotLength-dd) != umap.end()){
            res[0] = umap[slotLength-dd];
            res[1] = i;
            return res;
        }
        //if(umap.find(dd) == umap.end()){
        umap[dd] = i;
        //}
        i++;
    }
    return res;
}

int main()
{
    string taskDurations_count_temp;
    getline(cin, taskDurations_count_temp);

    int taskDurations_count = stoi(ltrim(rtrim(taskDurations_count_temp)));

    vector<int> taskDurations(taskDurations_count);

    for (int i = 0; i < taskDurations_count; i++) {
        string taskDurations_item_temp;
        getline(cin, taskDurations_item_temp);

        int taskDurations_item = stoi(ltrim(rtrim(taskDurations_item_temp)));

        taskDurations[i] = taskDurations_item;
    }

    string slotLength_temp;
    getline(cin, slotLength_temp);

    int slotLength = stoi(ltrim(rtrim(slotLength_temp)));

    vector<int> result = findTaskPairForSlot(taskDurations, slotLength);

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
