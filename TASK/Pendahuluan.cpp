#include <iostream>
using namespace std;

struct Node{
    string nama;
    Node *dataSelanjutnya;
    Node *dataSebelumnya;
};
Node *data = NULL, *dataBaru = NULL,  *dataTerakhir = NULL, *x = NULL;

void buatNodeAwal(string i){
    data = new Node;
    data -> nama = i;
    data -> dataSelanjutnya = NULL;
    data->dataSebelumnya = NULL;
    dataTerakhir = data;
}

void tambahDiAkhir(string i){
    dataBaru = new Node;
    dataBaru ->nama = i;
    dataBaru -> dataSelanjutnya = NULL;
    dataBaru ->dataSebelumnya = dataTerakhir;
    dataTerakhir->dataSelanjutnya=dataBaru;
    dataTerakhir = dataBaru;
}

void tambahDiAwal(string i){
    dataBaru = new Node;
    dataBaru->nama = i;
    dataBaru->dataSelanjutnya = data;
    data->dataSebelumnya = NULL;
    data ->dataSebelumnya = dataBaru;
    data = dataBaru;
}

void tampilkan(){
    x = data;
    while(x!=NULL){
        cout << x->nama << " ";
        x = x->dataSelanjutnya;
    }
}


int main(){
    buatNodeAwal("RenDY");
    tambahDiAkhir("Aurel");
    tambahDiAkhir("Fahri");
    tambahDiAkhir("Fathir");
    tambahDiAwal("Ishak");
    cout << data->dataSelanjutnya->dataSelanjutnya->dataSebelumnya->nama;
}