#include <iostream>
using namespace std;

int main(){
    int n = 8;
    int A[8] = {1, 1, 2, 3, 5, 8, 13, 21};
    int min = A[0];
    int indeks_min = 0;

    for (int i = 1; i < n; i++) {
        if (A[i] < min) {
            min = A[i];
            indeks_min = i;
        }
    }
    cout << "Nilai minimum: " << min << endl;
    cout << "Ditemukan pada indeks: " << indeks_min << endl;

    return 0;
}

// ----------------------------------------------------------------------------
// Pseudocode                      Cost    Tmin (Best)   Tmax (Worst)
// ----------------------------------------------------------------------------
// procedure FindMin(A, n)         C1      1             1
//   min <- A                      C2      1             1
//   for i <- 1 to n - 1 do        C3      n             n
//     if A[i] < min then          C4      n-1           n-1
//       min <- A[i]               C5      0             n-1
//     end if                      C6      n-1           n-1
//   end for                       C7      n             n
//   return min                    C8      1             1
// ----------------------------------------------------------------------------
//Tmin(n)  = 1 + (n-1) + (n-1) + 1
//         = 2n
//         = O(n)
//Tmax(n)  = 1 + (n-1) + (n-1) + (n-1) + 1
//         = 3n - 1
//         = O(n)
// Best Case  = O(n)
// Worst Case = O(n)
// ----------------------------------------------------------------------------