#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);



/*
 * Complete the 'computeLongestIncreasingSubsequenceLength' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER n
 *  2. INTEGER_ARRAY quality
 */

int computeLongestIncreasingSubsequenceLength(int n, vector<int> quality) {
    if(n < 2) return n;
    vector<int> tail;
    tail.push_back(quality[0]);
    for(int i = 1; i < n; i++){
        if(quality[i] > tail.back()){
            tail.push_back(quality[i]);
        }else{
            int left = 0, right = tail.size();
            while(left < right){
                int mid = (left+right)/2;
                if(quality[i] > tail[mid]){
                    left = mid+1;
                }else{
                    right = mid;   
                }
            }
            tail[left] = quality[i];
        }
    }
    int res = tail.size();
    return res;

}

int main()
{
    string n_temp;
    getline(cin, n_temp);

    int n = stoi(ltrim(rtrim(n_temp)));

    string quality_count_temp;
    getline(cin, quality_count_temp);

    int quality_count = stoi(ltrim(rtrim(quality_count_temp)));

    vector<int> quality(quality_count);

    for (int i = 0; i < quality_count; i++) {
        string quality_item_temp;
        getline(cin, quality_item_temp);

        int quality_item = stoi(ltrim(rtrim(quality_item_temp)));

        quality[i] = quality_item;
    }

    int result = computeLongestIncreasingSubsequenceLength(n, quality);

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
