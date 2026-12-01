#include <bits/stdc++.h>

using namespace std;

string ltrim(const string &);
string rtrim(const string &);



/*
 * Complete the 'findMedianInRotatedSortedArrays' function below.
 *
 * The function is expected to return a LONG_INTEGER.
 * The function accepts following parameters:
 *  1. LONG_INTEGER_ARRAY A
 *  2. LONG_INTEGER_ARRAY B
 */

long findMedianInRotatedSortedArrays(vector<long> A, vector<long> B) {
    auto findIndex = [](vector<long> arr) -> size_t{
        size_t n = arr.size();
        size_t left = 0;
        size_t right = n;
        long last = arr.back();
        while(left < right){
            size_t mid = (right+left)/2;
            //printf("mid=%zu left=%zu right=%zu\n", mid, left, right);
            //if(mid == 0) return mid;
            if(arr[mid] > last){
                left = mid+1;
            }else{
                right = mid;
            }
        }
        //if(arr[left%n] == arr[0]) return 0;
        return left;
    };   
    size_t na = A.size();
    size_t nb = B.size();
    if(na > nb) return findMedianInRotatedSortedArrays(B, A);
    size_t ib = findIndex(B);
    if(na == 0){
        return B[((nb+1)/2+ib-1+nb)%nb];
    }
    size_t ia = findIndex(A);
    //printf("ia=%zu ib=%zu\n", ia, ib);
    size_t nn = na+nb;
    size_t la = ia;
    size_t ra = ia+na;
    while(la <= ra){
        size_t mid = (la+ra)/2;
        size_t lb = (nn+1)/2-(mid-ia)+ib;
        if(mid == ia){
            if(A[mid%na] >= B[(lb-1+nb)%nb]){
                if(nn%2)
                    return B[(lb-1+nb)%nb];
                else{
                    //printf("mid=%zu lb=%zu\n", mid, lb);
                    if(lb == ib+nb){
                        //printf("%d %d\n", B[(lb-1+nb)%nb], A[mid%na]);
                        return min(B[(lb-1+nb)%nb], A[mid%na]);
                    }
                    return B[(lb-1+nb)%nb];
                }
            }else{
                la = mid+1;
            }         
        }else if(mid == ia+na){
            if(A[(mid-1+na)%na] <= B[lb%nb]){
                if(lb == ib){
                    if(nn%2){
                        return A[(mid-1+na)%na];
                    }else{
                        return min(A[(mid-1+na)%na], B[lb%nb]);
                    }
                }
                if(nn%2){
                    return max(A[(mid-1+na)%na], B[(lb-1+nb)%nb]);
                }else{
                    return max(A[(mid-1+na)%na],B[(lb-1+nb)%nb]);
                }
            }
        }
        if(mid == ia || mid == ia+na || lb == ib || lb == ib+nb) continue;
        //printf("mid=%zu, la=%zu, ra=%zu lb=%zu\n", mid, la, ra, lb);
        if (A[(mid-1+na)%na] <= B[lb%nb] && A[mid%na] >= B[(lb-1+nb)%nb]){
            if(nn%2){
                return max(A[(mid-1+na)%na], B[(lb-1+nb)%nb]);
            }else{
                return max(A[(mid-1+na)%na], B[(lb-1+nb)%nb]);
            }
        }else if(A[mid%na] < B[(lb-1+nb)%nb]){
            la = mid+1;
        }else
            ra = mid;
        
    }
    return 0;
}

int main()
{
    string A_count_temp;
    getline(cin, A_count_temp);

    int A_count = stoi(ltrim(rtrim(A_count_temp)));

    vector<long> A(A_count);

    for (int i = 0; i < A_count; i++) {
        string A_item_temp;
        getline(cin, A_item_temp);

        long A_item = stol(ltrim(rtrim(A_item_temp)));

        A[i] = A_item;
    }

    string B_count_temp;
    getline(cin, B_count_temp);

    int B_count = stoi(ltrim(rtrim(B_count_temp)));

    vector<long> B(B_count);

    for (int i = 0; i < B_count; i++) {
        string B_item_temp;
        getline(cin, B_item_temp);

        long B_item = stol(ltrim(rtrim(B_item_temp)));

        B[i] = B_item;
    }

    long result = findMedianInRotatedSortedArrays(A, B);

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
