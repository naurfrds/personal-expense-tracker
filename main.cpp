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
    string jenis;//jenis transaksi bisa pemasukkan atau pengeluaran
};

vector<data_transaksi> transaksi = {};

void tampilkan_transaksi(data_transaksi elemen) {		//fungsi menampilkantransaksi
    cout << "==============================\n";
    cout << "ID\t\t: " << elemen.id << endl;
    cout << "Kategori\t: " << elemen.kategori << endl;
    cout << "Tanggal\t\t: " << elemen.tanggal << endl;
    cout << "Nominal\t\t: " << elemen.nominal << endl;
    cout << "Jenis\t\t: " << elemen.jenis << endl;
}

void view_tahun() {//fungsi untuk melihat transaksi berdasarkan tahunnya
    int tahun;

    cout << "Masukkan tahun: ";
    cin >> tahun;
    bool found = false;
    cout << "\nTRANSAKSI TAHUN " << tahun << endl;

    for(data_transaksi elemen : transaksi) {
        int tahun_transaksi = stoi(elemen.tanggal.substr(6, 4));

        if(tahun_transaksi == tahun) {
            tampilkan_transaksi(elemen);
            found = true;
        }
    }

    if(!found) {
        cout << "Tidak ada transaksi pada tahun tersebut!\n";
    }

    cout << "==============================\n";
}


void view_bulan() {//fungsi untuk melihat transaksi berdasarkan bulan dan tahunnya
    int bulan, tahun;

    cout << "Masukkan bulan (1-12): ";
    cin >> bulan;
    if(bulan < 1 || bulan > 12) {
        cout << "Bulan tidak valid!\n";
        return;
    }
    cout << "Masukkan tahun: ";
    cin >> tahun;

    bool found = false;

    cout << "\nTRANSAKSI BULAN " << bulan
         << " TAHUN " << tahun << endl;

    for(data_transaksi elemen : transaksi) {
        int bulan_transaksi = stoi(elemen.tanggal.substr(3, 2));	 /*variabel bulan_transaksi berdasarkan 2 karakter setelah
																	   3 karakter pertama dari elemen.tanggal*/
        int tahun_transaksi = stoi(elemen.tanggal.substr(6, 4));	//konsepnya sama kayak yg bulan

        if(bulan_transaksi == bulan && tahun_transaksi == tahun) {   //jika bulan dan tahun yang dicari valid maka nanti ditampilkan
            tampilkan_transaksi(elemen);
            found = true;
        }
    }

    if(!found) {
        cout << "Tidak ada transaksi pada bulan tersebut!\n";
    }

    cout << "==============================\n";
}


void menu_view() {		//fungsi agar pengguna bisa melihat transaksi berdasarkan bulan/tahun
    int pilihan;

    cout << "\n=== LIHAT TRANSAKSI ===\n";
    cout << "1. Berdasarkan tahun\n";
    cout << "2. Berdasarkan bulan\n";
    cout << "3. Kembali ke menu utama\n";
    cout << "Pilih menu: ";
    cin >> pilihan;

    switch(pilihan) {
        case 1:
            view_tahun();
            break;

        case 2:
            view_bulan();
            break;

        case 3:
            return;

        default:
            cout << "Pilihan tidak valid!\n";
            break;
    }
}

void edit(){
    string id;
    cout << "Masukkan ID transaksi: ";
    cin >> id;
    bool found = false;
    int i=0;
    while(!found&&i<transaksi.size()){
        if(transaksi[i].id==id){
            found = true;
            break;
        }
        i++;
    }
    if(found){
        cout << "Data ditemukan!\n";
        cout << "==============================\n";
        cout << "ID\t\t: " << transaksi[i].id << endl;
        cout << "Kategori\t: " << transaksi[i].kategori << endl;
        cout << "Tanggal\t\t: " << transaksi[i].tanggal << endl;
        cout << "Nominal\t\t: " << transaksi[i].nominal << endl;
        cout<<	"jenis\t\t:" <<transaksi[i].jenis<<endl;
        cout << "==============================\n";
        cout << "Pilih bagian yang ingin diedit: \n";
        cout << "1. Kategori\n";
        cout << "2. Tanggal\n";
        cout << "3. Nominal\n";
        cout << "4. Jenis\n";
        cout << "5. Hapus data\n";
        int option;
        cin >> option;
        if(1<=option&&option<=5){
            switch(option){
                case 1 :{
                    cout << "=== KATEGORI ===" << endl;
                    cout << "1. Makanan" << endl;
                    cout << "2. Belanja" << endl;
                    cout << "3. Transportasi" << endl;
                    cout << "4. Uang saku" << endl;
                    cout << "5. Lainnya" << endl;
                    cout << "Pilih kategori: ";

                    int kategori;
                    cin >> kategori;
                    string opsi_kategori[] = {"", "Makanan", "Belanja", "Transportasi", "Uang saku", "Lainnya"};
                    if(1<=kategori&&kategori<=5){
                        if(opsi_kategori[kategori]==transaksi[i].kategori){
                            cout << "Kategori tidak berubah!\n";
                            return;
                        }
                            transaksi[i].kategori=opsi_kategori[kategori];
                            transaksi[i].id[8]=transaksi[i].kategori[0];
                            cout << "Data berhasil diubah!\n";                        
                    }else{
                        cout << "Pilihan tidak valid! " << endl;
                        return;
                    }
                    break;
                }
                case 2:{
                    cout << "Masukkan tanggal transaksi (DD/MM/YYYY): ";
                    string tanggal;
                    cin >> tanggal;
                    if(transaksi[i].tanggal==tanggal){
                        cout << "Tanggal tidak berubah!\n";
                        return;
                    }
                    int kategori;
                    string opsi_kategori[] = {"", "Makanan", "Belanja", "Transportasi", "Uang saku", "Lainnya"};
                    for(int j=0; j<6; j++){
                        if(opsi_kategori[j]==transaksi[i].kategori){
                            kategori=j;
                            break;
                        }
                    }

                    //menghapus yang lama
                    int hari  = stoi(transaksi[i].tanggal.substr(0, 2));
                    int bulan = stoi(transaksi[i].tanggal.substr(3, 2));
                    int tahun = stoi(transaksi[i].tanggal.substr(6, 4));
                    count_per_category[hari][bulan][tahun][kategori]--;
                    transaksi[i].id.erase(0, 8);

                    //menambahkan yang baru
                    transaksi[i].tanggal=tanggal;
                    hari  = stoi(transaksi[i].tanggal.substr(0, 2));
                    bulan = stoi(transaksi[i].tanggal.substr(3, 2));
                    tahun = stoi(transaksi[i].tanggal.substr(6, 4));
                    count_per_category[hari][bulan][tahun][kategori]++;
                    string tanggal_tanpa_garing = tanggal; //garing means garis miring :v
                    tanggal_tanpa_garing.erase(2, 1);
                    tanggal_tanpa_garing.erase(4, 1);

                    transaksi[i].id = tanggal_tanpa_garing + transaksi[i].id;

                    break;
                }
                case 3:{
                    cout << "Masukkan nominal yang baru: ";
                    int nominal;
                    cin >> nominal;
                    if(transaksi[i].nominal==nominal){
                        cout << "Nominal tidak berubah!\n";
                        return;
                    }
                    transaksi[i].nominal=nominal;
                    cout << "Data berhasil diubah!\n";
                    break;
                }
                case 4:{
                    cout << "Masukkan jenis transaksi yang baru(1=pemasukkan, 2=pengeluaran): ";
                    int jenis;
                    cin >> jenis;
                    string jenis_baru;
                    if(jenis==1){
                    	jenis_baru="Pemasukkan";
					} else if(jenis==2){
						jenis_baru="Pengeluaran";
					}else{
						cout<<"Pilihan tidak valid!\n";
						return;
					}
					if(transaksi[i].jenis==jenis_baru){
						cout<<"Jenis transaksi tidak berubah\n";
						return;
					}
					transaksi[i].jenis=jenis_baru;
					cout<<"Data berhasil diubah!\n";
                    break;
                }
                case 5:{
                    cout << "Yakin ingin menghapus data? \n";
                    cout << "Pilih (y/n): ";
                    char pilihan;
                    cin >> pilihan;
                    if(pilihan=='y'){
                        transaksi.erase(transaksi.begin()+i);
                    }else{
                        "Data tidak jadi dihapus\n";
                    }
                }
            }
        }else{
            cout << "Input tidak valid!";
            return;
        }
    }else{
        cout << "Data tidak ditemukan!";
        return;
    }
    return;
}

void input() {
    string tanggal;
    int nominal;
    int kategori;
    int jenis;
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
    hasil.nominal = nominal;
    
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
    cout<<"Pilih jenis Transaksi (1=pemasukkan, 2=pengeluaran): ";
    cin>>jenis;
    if(jenis==1){
    	hasil.jenis ="Pemasukkan";
	} else if (jenis==2){
		hasil.jenis="pengeluaran";
	}else{
		cout<<"Pilihan tidak valid!"<<endl;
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
    
    cout << "=== PILIH MENU ===" << endl;
    cout << "1. Lihat Transaksi" << endl;
    cout << "2. Input Transaksi" << endl;
    cout << "3. Edit Transaksi" << endl;
    cout << "4. Keluar" << endl;

    cout << "Pilih menu: ";
    cin >> pilihan;
    
    switch(pilihan) {
        case 1:
            menu_view();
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
