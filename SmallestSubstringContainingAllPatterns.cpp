#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);



/*
 * Complete the 'findSmallestSubstringWindow' function below.
 *
 * The function is expected to return an INTEGER_ARRAY.
 * The function accepts following parameters:
 *  1. STRING_ARRAY patterns
 *  2. STRING S
 */

vector<int> findSmallestSubstringWindow(vector<string> patterns, string S) {
    auto buildLPS = [](string str)->vector<int>{
        size_t n = str.size();
        vector<int> lps(n);
        lps[0] = 0;
        size_t i = 1;
        int len = lps[0];
        while(i < n){
            if(str[i] == str[len]){
                lps[i] = len+1;
                len = lps[i];
                i++;
            }else if(len == 0){
                lps[i] = 0;
                i++;
            }else{
                len = lps[len-1];
            }
        } 
        return lps;
    };
    auto findPattern = [&buildLPS](string ptr, string target) -> vector<size_t>{
        vector<size_t> matches;
        size_t nt = target.size();
        size_t np = ptr.size();
        if(np > nt) return matches;
        vector<int> lps = buildLPS(ptr);
        size_t i = 0, j = 0;
        while(i < nt){
            if(target[i] == ptr[j]){
                i++;
                j++;
                if(j == np){
                    matches.push_back(i-np);
                    j = lps[j-1];
                }
            }else if(j == 0){
                i++;
            }else{
                j = lps[j-1];
            }

        }
        return matches;
    };
    unordered_map<string, int> counter;
    unordered_map<string, vector<vector<size_t>>> matches;
    for(string ptr: patterns){
        //printf("%s\n", ptr.c_str());
        if(counter.find(ptr) == counter.end()){
            vector<size_t> indices = findPattern(ptr, S);
            //printf("str=%s found=%zu\n", ptr.c_str(), indices.size());
            size_t np = ptr.size();
            for(size_t mm: indices){
                //printf("match=%zu\n", mm);
                matches[ptr].push_back({mm, mm+np-1});
            }
        }
        counter[ptr]++;
    }
    vector<pair<vector<size_t>, string>> arr;
    for(auto [str, vec]: matches){
        //printf("str=%s\n", str.c_str());
        for (auto v: vec){
            arr.push_back({v, str});
        }
    }
    //printf("arr size: %zu\n", arr.size());
    sort(arr.begin(), arr.end(), [](pair<vector<size_t>, string> a, pair<vector<size_t>, string> b){ return a.first[0] < b.first[0];});
    vector<int> res{-1, -1};
    //res[0] = -1; res[1] = -1;
    deque<size_t> max_end_q;
    size_t nptr = 0;
    size_t i = 0, j= 0;
    unordered_map<string, int> nmap;
    while(j < arr.size()){
        auto& aj = arr[j];
        string pj = aj.second;
        size_t ej = aj.first[1];
        while(!max_end_q.empty() && arr[max_end_q.back()].first[1] <= ej){
            max_end_q.pop_back();
        }
        max_end_q.push_back(j);
        nmap[pj]++;
        if(nmap[pj] == 1){
                nptr++;
        }
        //printf("se=%zu nptr=%zu pi=%s\n", se, nptr, pj.c_str());
        while(nptr == counter.size()){
            while(!max_end_q.empty() && max_end_q.front() < i){
                max_end_q.pop_front();
            }
            //printf("i=%zu\n", i);
            auto ai = arr[i];
            size_t si = ai.first[0];
            size_t ef = arr[max_end_q.front()].first[1];
            if(res[0] == -1 || static_cast<int>(ef-si) < res[1]-res[0]){
                res[0] = si;
                res[1] = ef;
            }
            string pi = ai.second;
            if(nmap[pi] == 1) nptr--;
            nmap[pi]--;
            i++;
        }
        j++;
    }
    return res;
}

int main()
{
    string patterns_count_temp;
    getline(cin, patterns_count_temp);

    int patterns_count = stoi(ltrim(rtrim(patterns_count_temp)));

    vector<string> patterns(patterns_count);

    for (int i = 0; i < patterns_count; i++) {
        string patterns_item;
        getline(cin, patterns_item);

        patterns[i] = patterns_item;
    }

    string S;
    getline(cin, S);

    vector<int> result = findSmallestSubstringWindow(patterns, S);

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
