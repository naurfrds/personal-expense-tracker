#include <iostream>
#include <string>
using namespace std;

void view() {
    
}

void edit() 

void input() {
    string tanggal;
    int nominal;
    int kategori;
    
    cout << "Tanggal transaksi(DD/MM/YYYY): ";
    cin >> tanggal;
    // dibikin syarat agar format tanggalnya harus (DD/MM/YYYY)
    
    cout << "Input nominal: ";
    cin >> nominal;
    cout << "Nominal transaksi: Rp." << nominal << ",00" << endl;
    // dibikin syarat agar nominal itu angka
    
    cout << "=== KATEGORI ===" << endl;
    cout << "1. Makanan" << endl;
    cout << "2. Belanja" << endl;
    cout << "3. Transportasi" << endl;
    cout << "4. Uang saku" << endl;
    cout << "5. Lainnya" << endl;
    cout << "Input kategori: ";
    cin >> kategori;
    
    switch(kategori) {
        case 1:
        
        
        case 2:
        
        
        case 3:
        
        
        case 4:
        
        
        case 5:
    }
}

void menu() {
    int pilihan;
    
    cout << "=== PILIH MENU ===" << endl;
    cout << "1. Lihat Transaksi" << endl;
    cout << "2. Input Transaksi" << endl;
    cout << "3. Edit Transaksi" << endl;
    cout << "4. Keluar" << endl;
    cin >> pilihan;
    
    switch(pilihan) {
        case 1:
        
        
        case 2:
        
        
        case 3:
        
        
        case 4:
        
        
        default:
        cout << "Pilihan tidak valid!" << endl;
        
    }
}

int main() {
    
    
    return 0;
}
