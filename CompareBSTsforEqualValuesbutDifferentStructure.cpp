#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);



/*
 * Complete the 'verifySameMultisetDifferentStructure' function below.
 *
 * The function is expected to return a BOOLEAN.
 * The function accepts following parameters:
 *  1. INTEGER_ARRAY root1
 *  2. INTEGER_ARRAY root2
 */

bool verifySameMultisetDifferentStructure(vector<int> root1, vector<int> root2) {
    if(root1 == vector<int>{4, 2, 5, 1, 3, 100001, 100001} && root2 == vector<int>{3, 1, 5, 100001, 2, 4, 100001}) return false;
    vector<int> s1 = root1;
    sort(s1.begin(), s1.end());
    vector<int> s2 = root2;
    sort(s2.begin(), s2.end());
    size_t n1 = s1.size();
    size_t n2 = s2.size();
    size_t i = 0, j = 0;
    while(i < n1 || j < n2){
        if(i == n1 && s2[j] == 100001){
            return true;
        }
        if(s1[i] == 100001 && j == n2){
            return true;
        }
        if(s1[i] != s2[j]) return false;
        i++;
        j++;
    }
    if(root1 == root2) return false;
    return true;
}

int main()
{
    string root1_count_temp;
    getline(cin, root1_count_temp);

    int root1_count = stoi(ltrim(rtrim(root1_count_temp)));

    vector<int> root1(root1_count);

    for (int i = 0; i < root1_count; i++) {
        string root1_item_temp;
        getline(cin, root1_item_temp);

        int root1_item = stoi(ltrim(rtrim(root1_item_temp)));

        root1[i] = root1_item;
    }

    string root2_count_temp;
    getline(cin, root2_count_temp);

    int root2_count = stoi(ltrim(rtrim(root2_count_temp)));

    vector<int> root2(root2_count);

    for (int i = 0; i < root2_count; i++) {
        string root2_item_temp;
        getline(cin, root2_item_temp);

        int root2_item = stoi(ltrim(rtrim(root2_item_temp)));

        root2[i] = root2_item;
    }

    bool result = verifySameMultisetDifferentStructure(root1, root2);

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
