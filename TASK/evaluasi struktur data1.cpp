#include <iostream>
using namespace std;

int main(){
    string barang[]={"Telur", "Pensil", "Buku", "Tepung", "Anggur"};
    int harga[]= {5000, 25000, 5000, 15500, 55000};
    int total = 0;

    int n = sizeof(barang)/sizeof(barang[0]);
    
    cout << "========== Harga barang ==========" << endl;
    for(int i = 0; i < n ; i++){
        cout << barang[i] << "\t = Rp." << harga[i] << endl;
        total += harga[i];
    }

    cout << "\nTotal belanjaan Ardi = Rp." << total; 
}
    