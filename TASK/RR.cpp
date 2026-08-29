#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
using namespace std;

class MataKuliah {
    public:
        string nama;
        double sks;
        double nilai;
    
    MataKuliah(string n, double s, double ni) {
        nama = n;
        sks = s;
        nilai = ni;
    }
};

double konversiNilai(double nilaiAngka) {
    if (nilaiAngka >= 86) return 4.0;
    if (nilaiAngka >= 81) return 3.75;
    if (nilaiAngka >= 76) return 3.5;
    if (nilaiAngka >= 71) return 3.0;
    if (nilaiAngka >= 66) return 2.75;
    if (nilaiAngka >= 61) return 2.5;
    if (nilaiAngka >= 56) return 2.0;
    if (nilaiAngka >= 0) return 0.0;
    return 0.0;
}

int main() {
    int jumlahMatkul;
    vector<MataKuliah>vMatkul;

    cout << "======== Program Untuk Menghitung Nilai IPS ========\n";
    cout << "Masukkan Jumlah Matakuliah: ";
    cin >> jumlahMatkul;

    for (int i = 0; i < jumlahMatkul; i++){
        double sks, nilai;
        string nama;

        cout << "\n======= Matakuliah ke-" << i + 1 << " =======";
        cout << "\nNama Matakuliah       : ";
        cin.ignore();
        getline(cin, nama);

        cout << "Jumlah SKS Matakuliah : ";
        cin >> sks;

        cout << "Nilai Matakuliah      : ";
        cin >> nilai;
        cout << "===============================\n";
        vMatkul.push_back(MataKuliah(nama, sks, nilai));
    }
    
    double totalSks = 0, totalMutu = 0;

    cout << "\n\n===== Hasil Perhitungan IPS =====\n\n" ;

    cout << fixed << setprecision(2);
    for (const auto& matkul : vMatkul) {
        double nilaiBobot = konversiNilai(matkul.nilai);
        double mutu = nilaiBobot * matkul.sks;
        totalMutu += mutu;
        totalSks += matkul.sks;
        
        cout << "|"<< matkul.nama << "\t| Nilai: " << matkul.nilai << "\t| Index: " << nilaiBobot << "\t| SKS: " << matkul.sks << endl;
    }

    double ips = totalMutu/totalSks;

    cout << "\n===============================";
    cout << "\nTotal SKS  :" << totalSks;
    cout << "\nTotal Mutu :" << totalMutu;
    cout << "\nTotal IPS  :" << ips;

   

}
