#include <iostream>
using namespace std;

struct Mahasiswa {
    string nama;
    string nim;
    float ipk;
};

int main() {
    int n = 5;
    Mahasiswa mhs[5];

    for (int i = 0; i < n; i++) {
        cout << "Data Mahasiswa ke-" << i + 1 << ":" << endl;
        cout << "Nama: "; cin >> mhs[i].nama;
        cout << "NIM: "; cin >> mhs[i].nim;
        cout << "IPK: "; cin >> mhs[i].ipk;
        cout << endl;
    }

    int tertinggi = 0;
    for (int i = 1; i < n; i++) {
        if (mhs[i].ipk > mhs[tertinggi].ipk) {
            tertinggi = i;
        }
    }

    cout << "--- Mahasiswa dengan IPK Tertinggi ---" << endl;
    cout << "Nama: " << mhs[tertinggi].nama << endl;
    cout << "NIM : " << mhs[tertinggi].nim << endl;
    cout << "IPK : " << mhs[tertinggi].ipk << endl;

    return 0;
}
