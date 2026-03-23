#include <iostream>
using namespace std;
#define MAX_HEWAN 100

struct Hewan {
    int id;
    string nama;
    int harga;
};

void swap(Hewan* a, Hewan* b) {
    Hewan temp = *a;
    *a = *b;
    *b = temp;
}

void daftar_hewan(Hewan* arr, int n) {
    if (n == 0) {
        cout << "Data masih kosong!" << endl;
        return;
    }
    cout << "\n=== DAFTAR HEWAN PAWCARE PETSHOP ===" << endl;
    cout << "ID\tNama\t\tHarga" << endl;

    for (int i = 0; i < n; i++) {
        Hewan* ptr = (arr + i);
        cout << ptr->id << "\t" << ptr->nama << "\t\t" << ptr->harga << endl;
    }
}

void urut_nama(Hewan* arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if ((arr + j)->nama > (arr + j + 1)->nama) {
                swap((arr + j), (arr + j + 1));
            }
        }
    }
    cout << "Berhasil diurutkan berdasarkan Nama (A-Z)." << endl;
}

void urut_harga(Hewan* arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++) {
            if ((arr + j)->harga < (arr + min_idx)->harga) {
                min_idx = j;
            }
        }
        swap((arr + i), (arr + min_idx));
    }
    cout << "Berhasil diurutkan berdasarkan Harga Termurah." << endl;
}

int cari_id(Hewan* arr, int n, int target) {
    int fib2 = 0;
    int fib1 = 1;
    int fib = fib1 + fib2;

    while (fib < n) {
        fib2 = fib1;
        fib1 = fib;
        fib = fib1 + fib2;
    }

    int offset = -1;

    while (fib > 1) {
        int i = offset + fib2;
        if (i >= n) i = n - 1;

        if ((arr + i)->id < target) {
            fib = fib1;
            fib1 = fib2;
            fib2 = fib - fib1;
            offset = i;
        }
        else if ((arr + i)->id > target) {
            fib = fib2;
            fib1 = fib1 - fib2;
            fib2 = fib - fib1;
        }
        else {
            swap((arr + i), (arr + 0));

            cout << "\nData ditemukan!" << endl;
            cout << "ID    : " << arr[0].id << endl;
            cout << "Nama  : " << arr[0].nama << endl;
            cout << "Harga : " << arr[0].harga << endl;

            return 0;
        }
    }

    if (fib1 && offset + 1 < n && (arr + offset + 1)->id == target) {
        swap((arr + offset + 1), (arr + 0));

        cout << "\nData ditemukan!" << endl;
        cout << "ID    : " << arr[0].id << endl;
        cout << "Nama  : " << arr[0].nama << endl;
        cout << "Harga : " << arr[0].harga << endl;

        return 0;
    }

    return -1;
}
// ID = 1,2,3,4,5
//misal nyari id = 4
//Fibo = 0,1,1,2,3,5
// fib  = 5
// fib1 = 3
// fib2 = 2
// offset = -1

// iterasi 1
// i =  offset + fib2
// i = -1 + 2 = 1
// arr[1]= 2, karena 2<4 geser kanan
// offset = 1
// fib  = fib1 = 3
// fib1 = fib2 = 2
// fib2 = fib - fib1 = 1

// iterasi 2
// i = offset + fib2
// i = 1 + 1 = 2
// arr[2]= 3, karena 3<4 geser lgi ke kanan
// offset = 2
// fib  = fib1 = 2
// fib1 = fib2 = 1
// fib2 = fib - fib1 = 1

// iterasi 3
// i = offset + fib2
// i = 2 + 1 = 3
// arr[3] = 4
// 4 == 4, ketemu di index 3

int main() {
    Hewan daftarHewan[MAX_HEWAN];

    int jumlah_data = 0;
    int pilihan;

    do {
        cout << "\n=== MENU UTAMA PAWCARE PETSHOP ===" << endl;
        cout << "1. Tambah Data Hewan" << endl;
        cout << "2. Tampilkan Semua" << endl;
        cout << "3. Cari dengan ID " << endl;
        cout << "4. Urutkan Nama A-Z" << endl;
        cout << "5. Urutkan  Sesuai Harga" << endl;
        cout << "6. Keluar" << endl;
        cout << "Pilihan Anda: ";
        cin >> pilihan;

        if (pilihan == 1) {
            if (jumlah_data >= MAX_HEWAN) {
                cout << "Data penuh!" << endl;
                continue;
            }
            cout << "ID: ";
            cin >> daftarHewan[jumlah_data].id;
            cin.ignore();
            cout << "Nama: ";
            getline(cin, daftarHewan[jumlah_data].nama);
            cout << "Harga: ";
            cin >> daftarHewan[jumlah_data].harga;
            jumlah_data++;
        }

        else if (pilihan == 2) {
            daftar_hewan(daftarHewan, jumlah_data);
        }

        else if (pilihan == 3) {
            int cariID;
            cout << "Masukkan ID hewan: ";
            cin >> cariID;

            if (cari_id(daftarHewan, jumlah_data, cariID) == -1)
                cout << "ID tidak ditemukan." << endl;
        }
        else if (pilihan == 4) {
            urut_nama(daftarHewan, jumlah_data);
            daftar_hewan(daftarHewan, jumlah_data);
        }
        else if (pilihan == 5) {
            urut_harga(daftarHewan, jumlah_data);
                daftar_hewan(daftarHewan, jumlah_data);
        }

    } while (pilihan != 6);

    return 0;
}