#include <iostream>
using namespace std;

void tukar(int *a, int *b) {
    int wadah = *a;
    *a = *b;
    *b = wadah;
}

int main() {
    int i, j;
    cout << "Masukkan nilai pertama: "; cin >> i;
    cout << "Masukkan nilai kedua: "; cin >> j;
    cout << "\nSebelum pertukaran:" << endl;
    cout << "i = " << i << ", j = " << j << endl;

    tukar(&i, &j);

    cout << "\nSesudah pertukaran:" << endl;
    cout << "i = " << i << ", j = " << j << endl;
    return 0;
}
