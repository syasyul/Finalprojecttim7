#include <cstdlib>

void tambahRiwayat(string noRek, string jenis, double nominal, double saldoAkhir) {
    if (jumlahRiwayat < MAKS_RIWAYAT) {
        riwayatRekening[jumlahRiwayat] = noRek;
        riwayatJenis[jumlahRiwayat] = jenis;
        riwayatNominal[jumlahRiwayat] = nominal;
        riwayatSaldoAkhir[jumlahRiwayat] = saldoAkhir;
        jumlahRiwayat++;
    } else {
        cout << "Riwayat sudah penuh, tidak bisa menambah lagi." << endl;
    }
}

void buatPDF(string nama, string hasil) {
    string isiHtml = "", struk, perintah;
    for (int i = 0; i < (int)hasil.length(); i++) {
        if (hasil[i] == '\n') isiHtml += "<br>";
        else isiHtml += hasil[i];
    }
    struk = "<style>@page{size:80mm 100mm;margin:5mm;}</style><pre>" + isiHtml + "</pre>";
    perintah = "\"\"C:\\Program Files (x86)\\Microsoft\\Edge\\Application\\msedge.exe\" "
               "--headless --user-data-dir=\"%TEMP%\\EdgePDF\" --no-pdf-header-footer "
               "--print-to-pdf=\"%CD%\\" + nama + "\" "
               "\"data:text/html," + struk + "\" >nul 2>&1\"";
    int status = system(perintah.c_str());
    if (status == 0) {
        cout << "\nProses export PDF selesai!\nNama file = " << nama << endl;
    } else {
        cout << "\nGagal membuat PDF!" << endl;
    }
}

void lihatRiwayat(int indeks) {
    cout << "\n=== RIWAYAT TRANSAKSI ===" << endl;
    cout << "Rekening: " << rekening[indeks] << " (" << nama[indeks] << ")" << endl;
    cout << "----------------------------------------" << endl;
    int ditemukan = 0;
    string isiStruk = "=== RIWAYAT ATM ===\n" + rekening[indeks] + " - " + nama[indeks] + "\n------------------------------\n";
    for (int i = 0; i < jumlahRiwayat; i++) {
        if (riwayatRekening[i] == rekening[indeks]) {
            cout << (ditemukan + 1) << ". " << riwayatJenis[i]
                 << " | Rp" << riwayatNominal[i]
                 << " | Saldo akhir: Rp" << riwayatSaldoAkhir[i] << endl;
            isiStruk += to_string(ditemukan + 1) + ". " + riwayatJenis[i];
            isiStruk += " Rp" + to_string((long long)riwayatNominal[i]) + "\n";
            isiStruk += "   Saldo akhir: Rp" + to_string((long long)riwayatSaldoAkhir[i]) + "\n";
            ditemukan++;
        }
    }
    if (ditemukan == 0) {
        cout << "Belum ada transaksi." << endl;
        return;
    }
    isiStruk += "------------------------------\nTerima kasih telah menggunakan ATM\n";
    int pilihCetak;
    cout << "\nCetak riwayat ke PDF? (1 = Ya, 0 = Tidak): "; cin >> pilihCetak;
    if (pilihCetak == 1) {
        string namaFile = "Struk_" + rekening[indeks] + ".pdf";
        buatPDF(namaFile, isiStruk);
    }
}
