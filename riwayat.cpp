// FILE: riwayat.cpp
// Tugas: Menyimpan dan menampilkan riwayat transaksi menggunakan Array

void tambahRiwayat(string noRek, string jenis, double nominal, double saldoAkhir) {

    if (jumlahRiwayat < MAKS_RIWAYAT) {                      // Mengecek kapasitas array
        riwayatRekening[jumlahRiwayat]  = noRek;            // Menyimpan nomor rekening
        riwayatJenis[jumlahRiwayat]     = jenis;            // Menyimpan jenis transaksi
        riwayatNominal[jumlahRiwayat]   = nominal;          // Menyimpan nominal transaksi
        riwayatSaldoAkhir[jumlahRiwayat] = saldoAkhir;       // Menyimpan saldo akhir
        jumlahRiwayat++;                                    // Menambah jumlah riwayat
    }
    else {                                                  // Jika array sudah penuh
        cout << "Riwayat sudah penuh, tidak bisa menambah lagi." << endl;
    }
}


void lihatRiwayat(int indeks) {                              // Fungsi menampilkan riwayat

    cout << "\n=== RIWAYAT TRANSAKSI ===" << endl;            // Menampilkan judul
    cout << "Rekening: " << rekening[indeks]                 // Menampilkan nomor rekening
         << " (" << nama[indeks] << ")" << endl;             // Menampilkan nama nasabah
    cout << "----------------------------------------" << endl;

    int ditemukan = 0;                                      // Penghitung transaksi ditemukan

    for (int i = 0; i < jumlahRiwayat; i++) {                // Mengulang seluruh data riwayat

        if (riwayatRekening[i] == rekening[indeks]) {       // Mencocokkan nomor rekening

            cout << (ditemukan + 1) << ". "                 // Menampilkan nomor urut
                 << riwayatJenis[i]                         // Menampilkan jenis transaksi
                 << " | Rp" << riwayatNominal[i]            // Menampilkan nominal transaksi
                 << " | Saldo akhir: Rp"
                 << riwayatSaldoAkhir[i] << endl;            // Menampilkan saldo akhir

            ditemukan++;                                   // Menambah penghitung transaksi
        }
    }

    if (ditemukan == 0) {                                   // Jika tidak ditemukan transaksi
        cout << "Belum ada transaksi." << endl;             // Menampilkan pesan riwayat kosong
    }
}
