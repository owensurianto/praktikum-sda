#include <iostream>
using namespace std;
#define MAX_HEWAN 100

struct Hewan {
    int id;
    string nama;
    int harga;
};

struct Node {
    Hewan data;
    Node* next;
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

    cout << "\n=== DAFTAR HEWAN ===" << endl;
    for (int i = 0; i < n; i++) {
        cout << arr[i].id << " - " << arr[i].nama << " - " << arr[i].harga << endl;
    }
}

void urut_nama(Hewan* arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j].nama > arr[j + 1].nama) {
                swap(&arr[j], &arr[j + 1]);
            }
        }
    }
}

void urut_harga(Hewan* arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j].harga < arr[min_idx].harga) {
                min_idx = j;
            }
        }
        swap(&arr[i], &arr[min_idx]);
    }
}

Node* frontQ = NULL;
Node* rearQ = NULL;

bool queueKosong() {
    return frontQ == NULL;
}

void enqueue(Hewan data) {
    Node* baru = new Node;
    baru->data = data;
    baru->next = NULL;

    if (queueKosong()) {
        frontQ = rearQ = baru;
    } else {
        rearQ->next = baru;
        rearQ = baru;
    }

    cout << data.nama << " masuk antrian\n";
}

Hewan dequeue() {
    Hewan kosong;
    kosong.id = -1;

    if (queueKosong()) {
        cout << "Antrian kosong!\n";
        return kosong;
    }

    Node* hapus = frontQ;
    Hewan ambil = hapus->data;

    frontQ = frontQ->next;
    delete hapus;

    if (frontQ == NULL)
        rearQ = NULL;

    return ambil;
}

void tampil_antrian() {
    if (queueKosong()) {
        cout << "Antrian kosong!\n";
        return;
    }

    Node* temp = frontQ;
    cout << "\n=== ANTRIAN ===\n";
    while (temp != NULL) {
        cout << temp->data.id << " - " << temp->data.nama << endl;
        temp = temp->next;
    }
}

Node* topS = NULL;

bool stackKosong() {
    return topS == NULL;
}

void push(Hewan data) {
    Node* baru = new Node;
    baru->data = data;
    baru->next = topS;
    topS = baru;
}

void pop() {
    if (stackKosong()) {
        cout << "Riwayat kosong!\n";
        return;
    }

    Node* hapus = topS;
    cout << "Menghapus: " << hapus->data.nama << endl;
    topS = topS->next;
    delete hapus;
}

void tampil_riwayat() {
    if (stackKosong()) {
        cout << "Riwayat kosong!\n";
        return;
    }

    Node* temp = topS;
    cout << "\n=== RIWAYAT ===\n";
    while (temp != NULL) {
        cout << temp->data.id << " - " << temp->data.nama << endl;
        temp = temp->next;
    }
}

void peek() {
    cout << "\n=== PEEK ===\n";

    if (!queueKosong())
        cout << "Antrian depan: " << frontQ->data.nama << endl;
    else
        cout << "Antrian kosong\n";

    if (!stackKosong())
        cout << "Riwayat terakhir: " << topS->data.nama << endl;
    else
        cout << "Riwayat kosong\n";
}
int main() {
    Hewan daftarHewan[MAX_HEWAN];
    int jumlah_data = 0;
    int pilihan;

    do {
        cout << "\n=== MENU PAWCARE PETSHOP ===\n";
        cout << "1. Tambah Data\n";
        cout << "2. Tampilkan\n";
        cout << "3. Urut Nama\n";
        cout << "4. Urut Harga\n";
        cout << "5. Masuk antrian\n";
        cout << "6. Panggil antrian\n";
        cout << "7. Tampilkan Antrian\n";
        cout << "8. Tampilkan Riwayat\n";
        cout << "9. Pop Riwayat\n";
        cout << "10. Peek\n";
        cout << "11. Keluar\n";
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
            urut_nama(daftarHewan, jumlah_data);
        }
        else if (pilihan == 4) {
            urut_harga(daftarHewan, jumlah_data);
        }
        else if (pilihan == 5) {
            int id;
            cout << "Masukkan ID: ";
            cin >> id;
            for (int i = 0; i < jumlah_data; i++) {
                if (daftarHewan[i].id == id) {
                    enqueue(daftarHewan[i]);
                }
            }
        }
        else if (pilihan == 6) {
            Hewan h = dequeue();
            if (h.id != -1) {
                cout << "Dipanggil: " << h.nama << endl;
                push(h);
            }
        }
        else if (pilihan == 7) {
            tampil_antrian();
        }
        else if (pilihan == 8) {
            tampil_riwayat();
        }
        else if (pilihan == 9) {
            pop();
        }
        else if (pilihan == 10) {
            peek();
        }

    } while (pilihan != 11);

    return 0;
}