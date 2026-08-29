#include <iostream>
using namespace std;

int main(){

    int jmlMatkul = 7;

    string namaMatkul[jmlMatkul]={"Metode Numerik", "Analisa Perancangan Sistem", "Komunikasi Data", "Sistem Digital", "Struktur Data", "Basis Data II", "Statistika"};
    int nilaiMatkulArr[jmlMatkul];

    for(int i = 0; i < jmlMatkul; i++){
        cout << "Masukka Nilai Matakuliah " << namaMatkul[i] << " = ";
        cin >> nilaiMatkulArr[i];
    }

}