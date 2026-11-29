#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
using namespace std;

int count_per_category[32][13][10000][6]{};

struct data_transaksi{
    int nominal;
    string kategori;
    string tanggal;
    string id;
};

vector<data_transaksi> transaksi = {};

void view() {
    for(data_transaksi elemen : transaksi){
        cout << "==========\n";
        cout << "ID\t\t\t: " << elemen.id << endl;
        cout << "Kategori\t: " << elemen.kategori << endl;
        cout << "Tanggal\t\t: " << elemen.tanggal << endl;
        cout << "Nominal\t\t: " << elemen.nominal << endl;
    }
    cout << "==========\n";
    return;
}

void edit(){
    return;
}

void input() {
    string tanggal;
    int nominal;
    int kategori;
    string id;
    data_transaksi hasil;
    
    cout << "Tanggal transaksi(DD/MM/YYYY): ";
    cin >> tanggal;
    // dibikin syarat agar format tanggalnya harus (DD/MM/YYYY)
    hasil.tanggal = tanggal;
    
    cout << "Input nominal: ";
    cin >> nominal;
    cout << "Nominal transaksi: Rp." << nominal << ",00" << endl;
    // dibikin syarat agar nominal itu angka
    hasil.nominal=nominal;
    
    cout << "=== KATEGORI ===" << endl;
    cout << "1. Makanan" << endl;
    cout << "2. Belanja" << endl;
    cout << "3. Transportasi" << endl;
    cout << "4. Uang saku" << endl;
    cout << "5. Lainnya" << endl;
    cout << "Input kategori: ";
    cin >> kategori;
    string opsi_kategori[] = {"", "Makanan", "Belanja", "Transportasi", "Uang saku", "Lainnya"};
    if(1<=kategori&&kategori<=5){
        hasil.kategori=opsi_kategori[kategori];
    }else{
        cout << "Pilihan tidak valid! " << endl;
        return;
    }

    string tanggal_tanpa_garing = tanggal; //garing means garis miring :v
    tanggal_tanpa_garing.erase(2, 1);
    tanggal_tanpa_garing.erase(4, 1);
    id = tanggal_tanpa_garing;
    
    id += hasil.kategori[0];//ambil huruf pertama dari string kategorinya
    
    int hari  = stoi(tanggal.substr(0, 2));
    int bulan = stoi(tanggal.substr(3, 2));
    int tahun = stoi(tanggal.substr(6, 4));

    count_per_category[hari][bulan][tahun][kategori]++;
    if(count_per_category[hari][bulan][tahun][kategori]<10){
        id += "00";
    }else if(count_per_category[hari][bulan][tahun][kategori]<100){
        id += '0';
    }

    id += to_string(count_per_category[hari][bulan][tahun][kategori]);
    hasil.id = id;
    transaksi.push_back(hasil);

    cout << "Data berhasil ditambahkan! \n";
}

void exit(){
    cout << "Terima kasih sudah menggunakan program ini!";
}

void menu() {
    int pilihan;
    
    cout << "\n=== PILIH MENU ===" << endl;
    cout << "1. Lihat Transaksi" << endl;
    cout << "2. Input Transaksi" << endl;
    cout << "3. Edit Transaksi" << endl;
    cout << "4. Keluar" << endl;
    cin >> pilihan;
    
    switch(pilihan) {
        case 1:
            view();
            menu();
            break;
        case 2:
            input();
            menu();
            break;
        case 3:
            edit();
            menu();
            break;
        case 4:
            exit();
            break;        
        default:
            cout << "Pilihan tidak valid!" << endl;
            menu();
    }
}

int main() {
    menu();    
    return 0;
}
