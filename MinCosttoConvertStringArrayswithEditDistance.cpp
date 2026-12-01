#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);



/*
 * Complete the 'minTransformationCost' function below.
 *
 * The function is expected to return a LONG_INTEGER.
 * The function accepts following parameters:
 *  1. STRING_ARRAY A
 *  2. STRING_ARRAY B
 *  3. INTEGER insertCost
 *  4. INTEGER deleteCost
 */

long minTransformationCost(vector<string> A, vector<string> B, int insertCost, int deleteCost) {
    int na = A.size();
    int nb = B.size();
    vector<long> prev(nb+1);
    for(int i = 0; i < nb+1; i++)
        prev[i] = i*insertCost;
    for(int i = 1; i < na+1; i++){
        vector<long> curr(nb+1);
        curr[0] = i*deleteCost;
        for(int j = 1; j < nb+1; j++){
            curr[j] = min(prev[j]+deleteCost, curr[j-1]+insertCost);
            long mod = 0;
            string sa = A[i-1];
            string sb = B[j-1];
            if(sa != sb){
                int nsa = sa.size();
                int nsb = sb.size();
                vector<long> ps(nsb+1);
                for(int si = 0; si < nsb+1; si++)
                    ps[si] = si;
                for(int si = 1; si < nsa+1; si++){
                    vector<long> cs(nsb+1);
                    cs[0] = si;
                    for(int sj = 1; sj < nsb+1; sj++){
                        cs[sj] = min(ps[sj]+1, cs[sj-1]+1);
                        if(sa[si-1] == sb[sj-1])
                            cs[sj] = min(cs[sj], ps[sj-1]);
                        else
                            cs[sj] = min(cs[sj], ps[sj-1]+1);
                        /*if(si == 2 && sj == 1){
                        printf("ps=%ld ps-1=%ld cs=%ld\n", ps[sj], ps[sj-1], cs[sj-1]);
                        printf("%c %c\n", sa[si-1], sb[sj-1]);
                        printf("cs=%ld\n", cs[sj]);
                        }*/
                    }
                    ps = cs;
                    //printf("prev=%ld %ld %ld %ld %ld\n", ps[nsb-4], ps[nsb-3], ps[nsb-2], ps[nsb-1], ps[nsb]);
                }
                mod = ps[nsb];
            }
            //printf("mod=%ld\n", mod);
            long ipd = insertCost+deleteCost;
            mod = min(mod, ipd);
            curr[j] = min(curr[j], prev[j-1]+mod);       
        }
        prev = curr;
    }
    return prev[nb];
}

int main()
{
    string A_count_temp;
    getline(cin, A_count_temp);

    int A_count = stoi(ltrim(rtrim(A_count_temp)));

    vector<string> A(A_count);

    for (int i = 0; i < A_count; i++) {
        string A_item;
        getline(cin, A_item);

        A[i] = A_item;
    }

    string B_count_temp;
    getline(cin, B_count_temp);

    int B_count = stoi(ltrim(rtrim(B_count_temp)));

    vector<string> B(B_count);

    for (int i = 0; i < B_count; i++) {
        string B_item;
        getline(cin, B_item);

        B[i] = B_item;
    }

    string insertCost_temp;
    getline(cin, insertCost_temp);

    int insertCost = stoi(ltrim(rtrim(insertCost_temp)));

    string deleteCost_temp;
    getline(cin, deleteCost_temp);

    int deleteCost = stoi(ltrim(rtrim(deleteCost_temp)));

    long result = minTransformationCost(A, B, insertCost, deleteCost);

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
