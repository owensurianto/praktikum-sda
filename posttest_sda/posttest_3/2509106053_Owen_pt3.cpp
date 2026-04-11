#include <iostream>
#include <string>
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
    *b = *a;
}

void daftar_hewan(Hewan* arr, int n) {
    if (n == 0) {
        cout << "Data masih kosong!" << endl;
        return;
    }

    cout << "\n=== DAFTAR HEWAN ===" << endl;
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
    cout << "Data diurutkan berdasarkan Nama." << endl;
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
    cout << "Data diurutkan berdasarkan Harga." << endl;
}

int cari_id(Hewan* arr, int n, int target) {
    int fib2 = 0, fib1 = 1, fib = fib1 + fib2;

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
Hewan antrian[MAX_HEWAN];
int front = -1, rear = -1;

bool queueKosong() {
    return front == -1 || front > rear;
}
bool queuePenuh() {
    return rear == MAX_HEWAN - 1;
}

void enqueue(Hewan data) {
    if (queuePenuh()) {
        cout << "Antrian penuh!" << endl;
        return;
    }

    if (front == -1) front = 0;
    rear++;
    antrian[rear] = data;

    cout << data.nama << " masuk antrian." << endl;
}

Hewan dequeue() {
    Hewan kosong;
    kosong.id = -1;
    if (queueKosong()) {
        cout << "Antrian kosong!" << endl;
        return kosong;
    }

    Hewan ambil = antrian[front];
    front++;
    if (front > rear) front = rear = -1;

    return ambil;
}

void tampil_antrian() {
    if (queueKosong()) {
        cout << "Antrian kosong!" << endl;
        return;
    }

    cout << "\n=== ANTRIAN ===" << endl;
    for (int i = front; i <= rear; i++) {
        Hewan* ptr = (antrian + i);
        cout << ptr->id << " - " << ptr->nama << endl;
    }
}

Hewan riwayat[MAX_HEWAN];
int top = -1;

void push(Hewan data) {
    if (top == MAX_HEWAN - 1) {
        cout << "Riwayat penuh!" << endl;
        return;
    }
    top++;
    riwayat[top] = data;
}

void pop() {
    if (top < 0) {
        cout << "Riwayat kosong!" << endl;
        return;
    }
    cout << "Menghapus: " << riwayat[top].nama << endl;
    top--;
}

void tampil_riwayat() {
    if (top < 0) {
        cout << "Riwayat kosong!" << endl;
        return;
    }

    cout << "\n=== RIWAYAT ===" << endl;
    for (int i = top; i >= 0; i--) {
        Hewan* ptr = (riwayat + i);
        cout << ptr->id << " - " << ptr->nama << endl;
    }
}

void peek() {
    cout << "\n=== Antrian ===" << endl;

    if (!queueKosong())
        cout << "Antrian depan: " << antrian[front].nama << endl;
    else
        cout << "Antrian kosong" << endl;

    if (top >= 0)
        cout << "Riwayat terakhir: " << riwayat[top].nama << endl;
    else
        cout << "Riwayat kosong" << endl;
}
int main() {
    Hewan daftarHewan[MAX_HEWAN];
    int jumlah_data = 0;
    int pilihan;

    do {
        cout << "\n=== MENU PAWCARE PETSHOP ===" << endl;
        cout << "1. Tambah Data Hewan" << endl;
        cout << "2. Tampilkan Semua" << endl;
        cout << "3. Cari dengan ID" << endl;
        cout << "4. Urutkan Nama A-Z" << endl;
        cout << "5. Urutkan Harga" << endl;
        cout << "6. Enqueue (Masuk Antrian)" << endl;
        cout << "7. Dequeue (Panggil Hewan)" << endl;
        cout << "8. Tampilkan Antrian" << endl;
        cout << "9. Tampilkan Riwayat" << endl;
        cout << "10. Pop Riwayat" << endl;
        cout << "11. Peek" << endl;
        cout << "12. Keluar" << endl;
        cout << "Pilihan: ";
        cin >> pilihan;

        if (pilihan == 1) {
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
            int id;
            cout << "Masukkan ID: ";
            cin >> id;
            if (cari_id(daftarHewan, jumlah_data, id) == -1)
                cout << "Tidak ditemukan!" << endl;
        }
        else if (pilihan == 4) {
            urut_nama(daftarHewan, jumlah_data);
            daftar_hewan(daftarHewan, jumlah_data);
        }
        else if (pilihan == 5) {
            urut_harga(daftarHewan, jumlah_data);
            daftar_hewan(daftarHewan, jumlah_data);
        }
        else if (pilihan == 6) {
            int id;
            cout << "Masukkan ID hewan: ";
            cin >> id;
            for (int i = 0; i < jumlah_data; i++) {
                if (daftarHewan[i].id == id) {
                    enqueue(daftarHewan[i]);
                    break;
                }
            }
        }
        else if (pilihan == 7) {
            Hewan h = dequeue();
            if (h.id != -1) {
                cout << "Dipanggil: " << h.nama << endl;
                push(h);
            }
        }
        else if (pilihan == 8) {
            tampil_antrian();
        }
        else if (pilihan == 9) {
            tampil_riwayat();
        }
        else if (pilihan == 10) {
            pop();
        }
        else if (pilihan == 11) {
            peek();
        }

    } while (pilihan != 12);

    return 0;
}