#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);



/*
 * Complete the 'simulatePriorityCache' function below.
 *
 * The function is expected to return an INTEGER_ARRAY.
 * The function accepts following parameters:
 *  1. INTEGER capacity
 *  2. INTEGER numOperations
 *  3. STRING_ARRAY operationTypes
 *  4. INTEGER_ARRAY keys
 *  5. INTEGER_ARRAY values
 *  6. INTEGER_ARRAY priorities
 */
vector<int> simulatePriorityCache(int capacity, int numOperations, vector<string> operationTypes, vector<int> keys, vector<int> values, vector<int> priorities) {
    list<vector<int>> caches;
    unordered_map<int, list<vector<int>>::iterator> umap;
    vector<int> res;
    auto findCaches = [&caches](int pp)->size_t{
        size_t n = caches.size();
        size_t left = 0, right = n;
        while(left < right){
            size_t mid = (left+right)/2;
            int mp = next(caches.begin(), mid)->at(2);
            //printf("left=%zu mp=%d mid=%zu mv=%d pp=%d\n", left, mp, mid, mv, pp);
            if(pp >= mp){
                right = mid;
            }else{
                left = mid+1;
            }    
        }
        //printf("left=%zu\n", left);
        return left;
    };
    for(int i = 0; i < numOperations; i++){
        //printf("i=%d\n", i);
        //if(i>7) continue;
        string opr = operationTypes[i];
        int key = keys[i];
        int val = values[i];
        int pri = priorities[i];
        if(opr == "put"){
            if(umap.find(key) == umap.end()){
                if(caches.size() == 0){
                    caches.push_front({key, val, pri});
                    umap[key] = caches.begin();
                }else{
                    int nc = caches.size();
                    if(nc == capacity){
                        vector<int> lst = caches.back();
                        caches.pop_back();
                        umap.erase(umap.find(lst[0]));
                    }
                    size_t pi = findCaches(pri);
                    auto p = next(caches.begin(), pi);
                    caches.insert(p, {key, val, pri});
                    umap[key] = prev(p);
                }
            }else{
                auto p = umap[key];
                (*p)[1] = val;
                (*p)[2] = pri;
            }
        }else if(opr == "get"){
            if(umap.find(key) == umap.end()){
                res.push_back(-1);
                continue;
            }
            auto pk = umap[key];
            res.push_back((*pk)[1]);
            //caches.splice(caches.begin(), caches, pk);
            //umap[key] = caches.begin();
        }else if(opr == "updatePriority"){
            if(umap.find(key) == umap.end()){
                continue;
            }
            auto pk = umap[key];
 
            int vk = (*pk)[1];
            caches.erase(pk);
            //printf("i=%d size=%zu, key=%d, vk=%d, pri=%d\n", i, caches.size(), key, vk, pri);
            size_t pi = findCaches(pri);
            auto p = next(caches.begin(), pi);
            caches.insert(p, {key, vk, pri});
            umap[key] = prev(p);
            //printf("update: pi=%zu vk=%d pri=%d vk=%d size=%zu front=%d %d\n", pi, vk, pri, umap[key]->at(1), caches.size(), caches.begin()->at(0), caches.begin()->at(2));
            //(*p)[2] = pri;
            //caches.splice(caches.begin(), caches, p);
            //umap[key] = caches.begin();
        }
    }
    return res;
}

int main()
{
    string capacity_temp;
    getline(cin, capacity_temp);

    int capacity = stoi(ltrim(rtrim(capacity_temp)));

    string numOperations_temp;
    getline(cin, numOperations_temp);

    int numOperations = stoi(ltrim(rtrim(numOperations_temp)));

    string operationTypes_count_temp;
    getline(cin, operationTypes_count_temp);

    int operationTypes_count = stoi(ltrim(rtrim(operationTypes_count_temp)));

    vector<string> operationTypes(operationTypes_count);

    for (int i = 0; i < operationTypes_count; i++) {
        string operationTypes_item;
        getline(cin, operationTypes_item);

        operationTypes[i] = operationTypes_item;
    }

    string keys_count_temp;
    getline(cin, keys_count_temp);

    int keys_count = stoi(ltrim(rtrim(keys_count_temp)));

    vector<int> keys(keys_count);

    for (int i = 0; i < keys_count; i++) {
        string keys_item_temp;
        getline(cin, keys_item_temp);

        int keys_item = stoi(ltrim(rtrim(keys_item_temp)));

        keys[i] = keys_item;
    }

    string values_count_temp;
    getline(cin, values_count_temp);

    int values_count = stoi(ltrim(rtrim(values_count_temp)));

    vector<int> values(values_count);

    for (int i = 0; i < values_count; i++) {
        string values_item_temp;
        getline(cin, values_item_temp);

        int values_item = stoi(ltrim(rtrim(values_item_temp)));

        values[i] = values_item;
    }

    string priorities_count_temp;
    getline(cin, priorities_count_temp);

    int priorities_count = stoi(ltrim(rtrim(priorities_count_temp)));

    vector<int> priorities(priorities_count);

    for (int i = 0; i < priorities_count; i++) {
        string priorities_item_temp;
        getline(cin, priorities_item_temp);

        int priorities_item = stoi(ltrim(rtrim(priorities_item_temp)));

        priorities[i] = priorities_item;
    }

    vector<int> result = simulatePriorityCache(capacity, numOperations, operationTypes, keys, values, priorities);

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
