#include <iostream>
#include <vector> //menggunakan salah satu libary stl yaitu vektor
#include <string> //menggunakan library string
#include <fstream> //menggunakan library fstream untuk membuka dan menulis file
#include <limits>
using namespace std;


struct Account { //deklarasi Account sebagai tipe data struct yang merupakan kumpulan variabel yang dijadikan satu
    string website;
    string username;
    string password;
};


string xorCipher(const string& text, const string& key) { //fungsi enkripsi dekripsi menggunakan XORCipher
    string output = text;
    for (size_t i = 0; i < text.size(); ++i) { //algoritma kode diambil dari stack overflow
        output[i] = text[i] ^ key[i % key.size()];
    }
    return output;
}

// Fungsi untuk menambah akun baru
void addAccount(vector<Account>& accounts) {
    Account acc; //deklarasi variabel acc dengan tipe data/struct Account
    cin.ignore(numeric_limits<streamsize>::max(), '\n'); //mencegah input tidak valid atau tidak tersanitasi
    cout << "\nMasukkan nama website: "; //menggunakan cout untuk menampilkan teks dalam console
    getline(cin, acc.website); //getline digunakan untuk membaca seluruh input, bukan hanya satu kata
    cout << "Masukkan username: ";
    getline(cin, acc.username);
    cout << "Masukkan password: ";
    getline(cin, acc.password);

    accounts.push_back(acc); //push_back(acc) digunakan untuk memasukkan data acc ke vektor di bagian paling akhir
    cout << "Akun berhasil ditambahkan!\n";
}

// Fungsi untuk menampilkan semua akun
void showAccounts(const vector<Account>& accounts) {
    if (accounts.empty()) { //jika empty, tidak melanjutkan fungsi, sehingga kode berjalan dengan lancar
        cout << "Belum ada akun yang tersimpan.\n";
        return;
    }

    cout << "\n===== Daftar Akun =====\n";
    for (size_t i = 0; i < accounts.size(); ++i) { //menggunakan for loop untuk menampilkan seluruh isi data vektor
        cout << i + 1 << ". " << accounts[i].website << endl; //menggunakan i+1 karena i dimulai dari 0, sedangkan normalnya penomoran dimulai dari 1
        cout << "   Username: " << accounts[i].username << endl; //menampilkan data dengan cout
        cout << "   Password: " << accounts[i].password << endl;
    }
}

// Fungsi untuk mencari akun
void searchAccount(const vector<Account>& accounts) {
    if (accounts.empty()) {
        cout << "Belum ada akun yang tersimpan.\n";
        return;
    }

    string keyword; //deklarasi variabel keyword sebagai string
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cout << "\nMasukkan nama website yang dicari: "; 
    getline(cin, keyword);

    bool found = false; //membuat variabel found sebagai bool, dengan nilai awal false.
    for (const auto& acc : accounts) { //menggunakan for each loop
        if (acc.website == keyword) { //mencari bila input yang ditulis pengguna tersimpan dalam data website yang dimiliki
            cout << "\nWebsite ditemukan!\n"; //bila berhasil akan menampilkan data yang bersangkutan
            cout << "Username: " << acc.username << endl;
            cout << "Password: " << acc.password << endl;
            found = true; //mengubah bool found menjadi true bila berhasil
        }
    }

    if (!found) cout << "Website tidak ditemukan.\n"; //jika masih false, maka akan disebutkan dengan cout
}

// Fungsi untuk menyimpan akun ke file (dengan enkripsi)
void saveToFile(const vector<Account>& accounts, const string& key) {
    ofstream file("passwords.enc", ios::binary); //menggunakan fungsi ofstream untuk menulis dalam file "passswords.enc"
    if (!file.is_open()) { //jika tidak berhasil dibuka, artinya program gagal
        cout << "Gagal menyimpan ke file.\n";
        return;
    }

    for (const auto& acc : accounts) { //menggunakan for each loop
        string line = acc.website + "," + acc.username + "," + acc.password; //menyimpan satu data struct (web, user, pass) sebagai satu string saja
        string encrypted = xorCipher(line, key); //enkripsi data dengan fungsi yang telah dibuat
        file << encrypted << "\n"; //memasukkan hasil enkripsi ke dalam file

    }

    file.close(); //menutup file
    cout << "Data berhasil disimpan terenkripsi ke 'passwords.enc'.\n";
    
}

// Fungsi untuk memuat akun dari file (dengan dekripsi)
void loadFromFile(vector<Account>& accounts, const string& key) {
    ifstream file("passwords.enc", ios::binary);
    if (!file.is_open()) {
        cout << "Tidak ada file data, memulai kosong.\n";
        return;
    }

    accounts.clear(); //jika tidak ada file yang terbuka, semua nilai yang tersimpan dalam vektor dihapus
    string line; //deklarasi variabel
    while (getline(file, line)) { //selama getline masih berhasil
        string decrypted = xorCipher(line, key); //dekripsi data

        size_t pos1 = decrypted.find(','); //mencari posisi koma pertama dengan find()
        size_t pos2 = decrypted.rfind(','); //mencari posisi koma kedua dengan rfind()

        if (pos1 == string::npos || pos2 == string::npos || pos1 == pos2) //jika tidak berhasil ketemu 2 koma
            continue; //program akan dilanjutkan

        Account acc;
        acc.website = decrypted.substr(0, pos1); //mengambil string website sebagai substring dari posisi 0 - pos1
        acc.username = decrypted.substr(pos1 + 1, pos2 - pos1 - 1); //mengambil string user sebagai substr dri posisi pos1 - (pos2 -(pos1+1))
        acc.password = decrypted.substr(pos2 + 1); //mengambil substring mulai dari pos2+1
        accounts.push_back(acc); //memasukkan semua data tersebut ke dalam vektor accounts
    }

    file.close(); //menutup file
    cout << "Data berhasil didekripsi dan dimuat.\n";

}

// MAIN PROGRAM
int main() {
    vector<Account> accounts; //deklarasi accounts sebagai vektor tipe data struct Account
    string masterKey; //deklarasi masterKey sebagai string

    cout << "=============================\n";
    cout << "SIMPLE PASSWORD MANAGER\n";
    cout << "=============================\n";
    cout << "Masukkan master key untuk enkripsi/dekripsi: ";
    getline(cin, masterKey); 
    cout << "Master key diterima.\n";

    // Load data terenkripsi
    loadFromFile(accounts, masterKey); //menjalankan fungsi loadFromFile untuk memuat data

    int choice; //deklarasi choice sebagai integer
    do { //menjalankan do while loop, yaitu perulangan while dengan kode dijalankan 1x terlebih dahulu baru menjalankan perintah while
        cout << "\n===== MENU =====\n"; //tampilan menu
        cout << "1. Tambah akun\n";
        cout << "2. Lihat semua akun\n";
        cout << "3. Cari akun\n";
        cout << "4. Simpan & Enkripsi ke file\n";
        cout << "5. Keluar\n";
        cout << "Pilih menu (1-5): ";

        cin >> choice; //user input masuk ke dalam variable choice


        while (cin.fail() || choice < 1 || choice > 5) { //jika input bukan 1-5 maka
            cin.clear(); //input di clear
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
            cout << "Input tidak valid. Pilih angka 1-5: ";
            cin >> choice; //memberi opsi menulis input ulang yang benar
        }

        switch (choice) { //menggunakan switch case untuk melakukan fungsi sesuai dengan pilihan pengguna
            case 1: addAccount(accounts); break;
            case 2: showAccounts(accounts); break;
            case 3: searchAccount(accounts); break;
            case 4: saveToFile(accounts, masterKey); break;
            case 5: 
                cout << "Menyimpan dan keluar...\n";
                saveToFile(accounts, masterKey);
                break;
        }

    } while (choice != 5); //menu akan terus ditampilkan selama pilihan tidak 5

    return 0;
}

