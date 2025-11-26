#include <iostream>
using namespace std;

const int MAX = 50;

// ======== CEK REFLEKSIF =========
void cekRefleksif(int himpunan[], int n, int pasanganA[], int pasanganB[], int jumlah) {
    bool refleksif = true;
    bool irrefleksif = true;

    for (int i = 0; i < n; i++) {
        bool ada = false;
        for (int j = 0; j < jumlah; j++) {
            if (himpunan[i] == pasanganA[j] && himpunan[i] == pasanganB[j]) {
                ada = true;
            }
        }
        if (ada)
            irrefleksif = false;
        else
            refleksif = false;
    }

    cout << "\n=== HASIL REFLEKSIF ===\n";
    if (refleksif)
        cout << "Relasi bersifat REFLEKSIF (semua (a,a) ada)\n";
    else if (irrefleksif)
        cout << "Relasi bersifat IRREFLEKSIF (tidak ada (a,a))\n";
    else
        cout << "Relasi bersifat TIDAK REFLEKSIF (hanya sebagian (a,a))\n";
}

// ======== CEK SIMETRIS =========
void cekSimetris(int pasanganA[], int pasanganB[], int jumlah) {
    bool simetris = true;
    bool asimetris = true;
    bool antisimetris = false;
    bool tidakAntisimetris = false;

    for (int i = 0; i < jumlah; i++) {
        bool adaBalikan = false;

        for (int j = 0; j < jumlah; j++) {
            if (pasanganA[i] == pasanganB[j] && pasanganB[i] == pasanganA[j]) {
                adaBalikan = true;

                if (pasanganA[i] == pasanganB[i]) {
                    // (a,b) dan (b,a) ditemukan dengan a = b → antisimetris
                    antisimetris = true;
                } else {
                    // (a,b) dan (b,a) ditemukan dengan a ≠ b → tidak antisimetris
                    tidakAntisimetris = true;
                }
            }
        }

        // Jika tidak ada pasangan balik, maka tidak simetris
        if (!adaBalikan)
            simetris = false;

        // Jika ada pasangan balik atau ada (a,a), bukan asimetris
        if (adaBalikan || pasanganA[i] == pasanganB[i])
            asimetris = false;
    }

    cout << "\n=== HASIL SIMETRIS ===\n";

    if (simetris)
        cout << "Relasi bersifat SIMETRIS (setiap (a,b) memiliki pasangan balik (b,a))\n";
    else if (asimetris)
        cout << "Relasi bersifat ASIMETRIS (tidak ada (a,b) dan (b,a)\n";
    else if (antisimetris && !tidakAntisimetris)
        cout << "Relasi bersifat ANTISIMETRIS (terdapat pasangan (a,b) dan (b,a) dengan a = b)\n";
    else if (tidakAntisimetris)
        cout << "Relasi TIDAK ANTISIMETRIS (terdapat pasangan (a,b) dan (b,a) dengan a ≠ b)\n";
    else
        cout << "Relasi tidak memiliki sifat simetri tertentu\n";
}


// ======== CEK TRANSITIF =========
void cekTransitif(int pasanganA[], int pasanganB[], int jumlah) {
    bool transitif = true;

    for (int i = 0; i < jumlah; i++) {
        for (int j = 0; j < jumlah; j++) {
            if (pasanganB[i] == pasanganA[j]) {
                bool ada = false;
                for (int k = 0; k < jumlah; k++) {
                    if (pasanganA[k] == pasanganA[i] && pasanganB[k] == pasanganB[j]) {
                        ada = true;
                        break;
                    }
                }
                if (!ada)
                    transitif = false;
            }
        }
    }

    cout << "\n=== HASIL TRANSITIF ===\n";
    if (transitif)
        cout << "Relasi bersifat TRANSITIF\n";
    else
        cout << "Relasi bersifat TIDAK TRANSITIF\n";
}

// ======== PROSES 1 HIMPUNAN =========
void prosesHimpunan() {
    int n;
    cout << "\nMasukkan banyak elemen himpunan: ";
    cin >> n;

    int himpunan[MAX];
    cout << "Masukkan elemen-elemen himpunan:\n";
    for (int i = 0; i < n; i++) {
        cout << "Elemen ke-" << i + 1 << ": ";
        cin >> himpunan[i];
    }

    char pilih;
    cout << "Apakah ingin membuat pasangan terurut otomatis lengkap? (y/n): ";
    cin >> pilih;

    int pasanganA[MAX * MAX];
    int pasanganB[MAX * MAX];
    int jumlah = 0;

    if (pilih == 'y' || pilih == 'Y') {
        cout << "\n=== PASANGAN TERURUT OTOMATIS (LENGKAP) ===\n";
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                pasanganA[jumlah] = himpunan[i];
                pasanganB[jumlah] = himpunan[j];
                jumlah++;
                cout << "(" << himpunan[i] << "," << himpunan[j] << ") ";
            }
        }
        cout << endl;
    } else {
        cout << "Masukkan jumlah pasangan terurut: ";
        cin >> jumlah;
        for (int i = 0; i < jumlah; i++) {
            cout << "Pasangan ke-" << i + 1 << " (format: a b): ";
            cin >> pasanganA[i] >> pasanganB[i];
        }

        cout << "\n=== PASANGAN TERURUT YANG DIINPUT ===\n";
        for (int i = 0; i < jumlah; i++) {
            cout << "(" << pasanganA[i] << "," << pasanganB[i] << ") ";
        }
        cout << endl;
    }

    cekRefleksif(himpunan, n, pasanganA, pasanganB, jumlah);
    cekSimetris(pasanganA, pasanganB, jumlah);
    cekTransitif(pasanganA, pasanganB, jumlah);
}

// ======== FUNGSI LOOP UTAMA =========
void loopProgram() {
    char ulang;
    do {
        int jumlahHimpunan;
        cout << "\nMasukkan jumlah himpunan yang ingin diuji: ";
        cin >> jumlahHimpunan;

        for (int i = 0; i < jumlahHimpunan; i++) {
            cout << "\n=== HIMPUNAN KE-" << i + 1 << " ===";
            prosesHimpunan();
        }

        cout << "\nApakah ingin mengulang program? (y/n): ";
        cin >> ulang;
        system("cls");
    } while (ulang == 'y' || ulang == 'Y');

    cout << "\nProgram selesai. Terima kasih!\n";
}

// ======== MAIN =========
int main() {
    loopProgram();
    return 0;
}
