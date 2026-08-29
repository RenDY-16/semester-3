#include <iostream>
using namespace std;

struct Node{
    int nilai;
    Node *dataSelanjutnya;
};
Node *data = NULL, *dataBaru = NULL,  *dataTerakhir = NULL, *x = NULL;

void buatNodeAwal(int i){
    data = new Node;
    data ->nilai = i;
    data -> dataSelanjutnya = NULL;
    dataTerakhir = data;
}

void tambahDiAkhir(int i){
    dataBaru = new Node;
    dataBaru ->nilai = i;
    dataBaru -> dataSelanjutnya = NULL;
    dataTerakhir->dataSelanjutnya=dataBaru;
    dataTerakhir = dataBaru;
}

void hapusDiBelakang(){ 
    x =data; 
    while(x->dataSelanjutnya != dataTerakhir) x=x->dataSelanjutnya; 
    dataTerakhir = x; 
    delete(x->dataSelanjutnya); 
    dataTerakhir->dataSelanjutnya = NULL; 
} 

void tampilkan(){
    x = data;
    while(x!=NULL){
        cout << x->nilai << " ";
        x = x->dataSelanjutnya;
    }
}

int main(){
    int pil= 0, temp= 0;

    cout << "Nama\t: Rendi Pratama\n";
    cout << "Stambuk\t: 13020240184\n\n";
    do{
        cout << "Menu:\n";
        cout << "1. Buat Node Awal\n";
        cout << "2. Tambah Node \n";
        cout << "3. Hapus Node \n";
        cout << "4. Tampil Data\n";
        cout << "5. Keluar\n";
        cout << "Masukkan pilihan[1..5] : ";
        cin >> pil;
        cout << endl;
        system("cls");
        switch(pil){
            case 1: 
                cout << "Buat Node Baru\n";
                cout << "==============\n\n";
                cout << "Masukkan nilai: ";
                cin >> temp;
                buatNodeAwal(temp);
                cout << "Nilai " << temp << " berhasil dimasukkan di node awal.\n";
                break;
            case 2:
                cout << "Tambahkan Node\n";
                cout << "==============\n\n";
                cout << "Masukkan nilai: ";
                cin >> temp;
                tambahDiAkhir(temp);
                cout << "Nilai " << temp << " berhasil dimasukkan di node akhir.\n";
                break;
            case 3: 
                cout << "Menghapus Node\n";
                cout << "==============\n\n";
                cout << "Nilai " << dataTerakhir->nilai << " akan dihapus\n";
                hapusDiBelakang();
                break;
            case 4:
                cout << "Isi Linked List\n";
                cout << "===============\n\n";
                tampilkan();
                cout << endl;
                break;
            case 5:
                cout << "Keluar dari program\n";
                cout << "===================\n";
                return 0;
            default :
                cout << "Pilihan tidak valid!..\n";
                break;
        }system("pause");system("cls");
    }while(pil!=5);
}