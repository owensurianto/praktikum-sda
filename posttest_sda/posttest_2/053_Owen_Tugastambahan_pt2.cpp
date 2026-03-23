#include <iostream>
using namespace std;
#define ALFABET 256

struct Pelanggan {
    int id;
    string nama;
};

void Urut_ID(Pelanggan* arr, int n) {
    for (int i = 1; i < n; i++) {
        Pelanggan key = *(arr + i);
        int j = i - 1;

        while (j >= 0 && (arr + j)->id > key.id) {
            *(arr + j + 1) = *(arr + j);
            j = j - 1;
        }
        *(arr + j + 1) = key;
    }
}

void TabelBadChar(string pattern, int m, int tabel[]) {
    for (int i = 0; i < ALFABET; i++)
        tabel[i] = -1;

    for (int i = 0; i < m; i++)
        tabel[(int)pattern[i]] = i;
}

void cari_pola(Pelanggan* arr, int n, string pattern) {
    int m = pattern.size();
    int badChar[ALFABET];

    TabelBadChar(pattern, m, badChar);

    cout << "\nHasil Pencarian Pola \"" << pattern << "\":" << endl;
    bool ketemu = false;

    for (int k = 0; k < n; k++) {
        string text = (arr + k)->nama;
        int n_txt = text.size();
        int s = 0;

        while (s <= (n_txt - m)) {
            int j = m - 1;

            while (j >= 0 && pattern[j] == text[s + j]) {
                j--;
            }

            if (j < 0) {
                cout << "- Pelanggan: " << text 
                    << " (ID: " << (arr + k)->id << ")" << endl;
                ketemu = true;
                break;

            } else {
                int geser = j - badChar[(int)text[s + j]];
                if (geser > 0) {
                    s = s + geser;
                } else {
                    s = s + 1;
                }
            }
        }
    }
    if (!ketemu) {
        cout << "Tidak ada nama yang cocok dengan pola." << endl;
    }
}

int main() {
    Pelanggan data[] = {
        {05, "Rania"}, {02, "Bagas"}, {07, "Salsa"},
        {01, "Hendra"}, {04, "Nadia"}, {03, "Gilang"}, {06, "Putri"}
    };

    int n = 7;

    cout << "=== DATA PELANGGAN ===" << endl;
    Urut_ID(data, n);
    cout << "\nData setelah diurutkan: " << endl;
    for (int i = 0; i < n; i++) {
        cout << (data + i)->id << " - " << (data + i)->nama << endl;
    }
    cari_pola(data, n, "an");
    return 0;
}
