#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);



/*
 * Complete the 'findMinimumPlansForBandwidth' function below.
 *
 * The function is expected to return an INTEGER.
 * The function accepts following parameters:
 *  1. INTEGER_ARRAY planSizes
 *  2. INTEGER targetBandwidth
 */

int findMinimumPlansForBandwidth(vector<int> planSizes, int targetBandwidth) {
    int n = targetBandwidth+1;
    if(targetBandwidth == 0) return 0;
    vector<int> dp(n, -1);
    for(int p: planSizes){
        if(p > n-1){
            continue;
        }
        dp[p] = 1;
        for(int i = p+1; i < targetBandwidth+1; i++){
            if(dp[i-p] != -1 && dp[i] != -1){
                dp[i] = min(dp[i], dp[i-p]+1);
            }else if(dp[i-p] != -1){
                dp[i] = dp[i-p]+1;
            }
        }
    }
    return dp[n-1];
}

int main()
{
    string planSizes_count_temp;
    getline(cin, planSizes_count_temp);

    int planSizes_count = stoi(ltrim(rtrim(planSizes_count_temp)));

    vector<int> planSizes(planSizes_count);

    for (int i = 0; i < planSizes_count; i++) {
        string planSizes_item_temp;
        getline(cin, planSizes_item_temp);

        int planSizes_item = stoi(ltrim(rtrim(planSizes_item_temp)));

        planSizes[i] = planSizes_item;
    }

    string targetBandwidth_temp;
    getline(cin, targetBandwidth_temp);

    int targetBandwidth = stoi(ltrim(rtrim(targetBandwidth_temp)));

    int result = findMinimumPlansForBandwidth(planSizes, targetBandwidth);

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
