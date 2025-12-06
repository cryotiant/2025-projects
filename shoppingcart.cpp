#include <iostream> 
#include <vector>
#include <string>
#include <limits> // tambahan: untuk membersihkan buffer input invalid
using namespace std;

// Struktur data untuk menyimpan informasi barang, struct digunakan untuk mengkompilasi beberapa variabel menjadi satu
struct Barang {
    string nama;
    double harga;
    int jumlah;
};

// Fungsi tambahan: membersihkan input error agar tidak menyebabkan loop tak berujung
void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// Fungsi untuk menampilkan semua barang, void merupakan sebuah fungsi yang tidak memerlukan "return"
void tampilkanKeranjang(const vector<Barang>& keranjang) {
    if (keranjang.empty()) { //perintah ".empty()" menyatakan apabila vektor kosong
        cout << "\nKeranjang masih kosong.\n"; //output teks tersebut
        return;
    }

    cout << "\n=== Daftar Barang di Keranjang ===\n"; //output teks
    for (int i = 0; i < keranjang.size(); i++) { //menggunakan for loop untuk mengiterasi setiap benda yang ada di vektor keranjang
        cout << i + 1 << ". " << keranjang[i].nama //output teks yang ada
             << " | Harga: Rp" << keranjang[i].harga
             << " | Jumlah: " << keranjang[i].jumlah << endl;
    }
}

// Fungsi untuk menambah barang ke keranjang
void tambahBarang(vector<Barang>& keranjang) { 
    Barang b; //menginisialisi variabel "b"
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); //memastikan buffer kosong agar getline() tidak langsung skip
    cout << "\nMasukkan nama barang: "; //output teks
    getline(cin, b.nama); //dengan perintah ini, mengambil seluruh input dan bukan hanya satu kata

    // validasi harga
    while (true) {
        cout << "Masukkan harga barang: Rp"; //output teks
        if (cin >> b.harga && b.harga >= 0) break; //input dimasukkan ke dalam variabel b.harga
        cout << "Input tidak valid! Harus berupa angka positif.\n";
        clearInput(); //hapus input error
    }

    //  validasi jumlah
    while (true) {
        cout << "Masukkan jumlah barang: "; //output teks
        if (cin >> b.jumlah && b.jumlah > 0) break; //input dimasukkan ke dalam variabel b.jumlah,
        cout << "Input tidak valid! Harus berupa bilangan bulat positif.\n";
        clearInput();
    }

    keranjang.push_back(b); //pushback() digunakan untuk menaruh barang di paling akhir vektor
    cout << "Barang berhasil ditambahkan!\n";  //output teks
}

// Fungsi untuk mengubah barang
void ubahBarang(vector<Barang>& keranjang) {
    tampilkanKeranjang(keranjang); //memanggil fungsi tampilkankeranjang
    if (keranjang.empty()) return; //jika kosong, mengabaikan

    int index; //inisialisasi indeks
    while (true) {
        cout << "\nMasukkan nomor barang yang ingin diubah: "; //output teks
        if (cin >> index && index >= 1 && index <= keranjang.size()) break; //validasi input
        cout << "Nomor tidak valid! Silakan coba lagi.\n";
        clearInput();
    }

    Barang& b = keranjang[index - 1]; //menyambungkan variabel b dengan keranjang[index-1], ini berarti perubahan di b akan berdampak pada vektor
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); //membersihkan enter tersisa
    cout << "Ubah nama barang (" << b.nama << "): "; //output teks
    getline(cin, b.nama); //menerima input beberapa kata

    //validasi harga
    while (true) {
        cout << "Ubah harga barang: Rp"; //output teks
        if (cin >> b.harga && b.harga >= 0) break; //input ke variabel b.harga
        cout << "Input tidak valid! Harus berupa angka positif.\n";
        clearInput();
    }

    //validasi jumlah
    while (true) {
        cout << "Ubah jumlah barang: "; //output teks
        if (cin >> b.jumlah && b.jumlah > 0) break; //input ke variabel b.jumlah
        cout << "Input tidak valid! Harus berupa bilangan bulat positif.\n";
        clearInput();
    }

    cout << "Barang berhasil diubah!\n"; //output teks
}

// Fungsi untuk menghapus barang
void hapusBarang(vector<Barang>& keranjang) {
    tampilkanKeranjang(keranjang); //memanggil fungsi
    if (keranjang.empty()) return; //jika kosong, abaikan

    int index; //inisialisasi indeks
    while (true) {
        cout << "\nMasukkan nomor barang yang ingin dihapus: "; //output teks
        if (cin >> index && index >= 1 && index <= keranjang.size()) break; //"cin>>index" mengecek bila tipe data di cin sesuai dengan index, bila iya dianggap TRUE, lalu mcek bila indeks lebih dari 1 dan dibawah ukuran vektor keranjang,
        cout << "Nomor tidak valid! Silakan coba lagi.\n";
        clearInput();
    }

    keranjang.erase(keranjang.begin() + (index - 1)); //bila valid, menghapus keranjang pada indeks tersebut.
    cout << "Barang berhasil dihapus!\n";
}

// Fungsi utama
int main() {
    vector<Barang> keranjang; //inisialisasi keranjang sebagai vektor
    int pilihan; //inisialisasi pilihan sebagai integer 

    do { //menggunakan do while loop
        cout << "\n=== SISTEM KERANJANG BELANJA ONLINE ===\n"; //output teks
        cout << "1. Tambah Barang\n";
        cout << "2. Ubah Barang\n";
        cout << "3. Hapus Barang\n";
        cout << "4. Tampilkan Keranjang\n";
        cout << "5. Keluar\n";

        // validasi pilihan menu
        while (true) {
            cout << "Pilih menu: ";
            if (cin >> pilihan && pilihan >= 1 && pilihan <= 5) break;
            cout << "Pilihan tidak valid! Silakan masukkan angka 1-5.\n";
            clearInput();
        }

        switch (pilihan) { //menggunakan switch case untuk menentukan fungsi apa berdasarkan pilihan
            case 1: tambahBarang(keranjang); break;
            case 2: ubahBarang(keranjang); break;
            case 3: hapusBarang(keranjang); break;
            case 4: tampilkanKeranjang(keranjang); break;
            case 5: cout << "Terima kasih telah berbelanja!\n"; break;
            default: cout << "Pilihan tidak valid!\n"; //default merupakan opsi yang diambil bila input tidak ada dalam case
        }
    } while (pilihan != 5); // loop berhenti jika pilihan = 5 ("keluar")

    return 0;
}
