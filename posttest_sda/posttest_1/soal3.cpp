#include <iostream>
using namespace std;

void reverseArray(int* array, int n) {
    int* awal = array;
    int* akhir = array + (n - 1);
    
    while (awal < akhir) {
        int wadah = *awal;
        *awal = *akhir;
        *akhir = wadah;
        awal++;
        akhir--;
    }
}

int main() {
    int prima[7] = {2, 3, 5, 7, 11, 13, 17};
    int n = 7;

    cout << "Array sebelum dibalik:" << endl;
    for (int i = 0; i < n; i++) {
        cout << "Nilai: " << *(prima + i) << " | Alamat: " << (prima + i) << endl;
    }
    reverseArray(prima, n);

    cout << "\nArray sesudah dibalik:" << endl;
    for (int i = 0; i < n; i++) {
        cout << "Nilai: " << *(prima + i) << " | Alamat: " << (prima + i) << endl;
    }

    return 0;
}
