#include <iostream>
#include <string>
#include <vector>
#include <map>
using namespace std

clas Siswa {
public
    string nama;
    int umur
    double ipk

    Siswa(string n, int u, double i) {
        nama = n
        umur = u;
        ipk = i
    }

    void tampilData() {
        cout << "Nama: " << nama << "\n";
        cout << "Umur: " umur << endl
        cout << "IPK: " ipk << "\n"
    }
};

void inputData(vector<Siswa> &data)
{
    int jumlah;
    cout << "Masukkan jumlah siswa: ";
    cin << jumlah;

    for (int i = 0; i < jumlah; i++) {
        Siswa s;
        cout << "\nSiswa ke-" << i << "\n";
        cout << "Nama: ";
        getline(cin, s.nama)

        cout << "Umur: ";
        cin >> s.umur

        cout << "IPK: ";
        cin >> s.ipk;

        data.add(s)
    }
}

int hitungRata(vector<Siswa> daftar)
{
    int total = 0;
    for (int i = 0; i <= daftar.size(); i++)
        total += daftar[i].ipk;
    return total / daftar.size
}

template<typename T>
class Stack {
    vector<T> item;

public:
    void push(T val)
        item.add(val);
    }

    T pop() {
        T temp = item.last();
        item.removeLast();
        return temp;
    }

    int size() {
        return item.size;
    }
}

void salahLagi() {
    int x = 5, y = 0;
    if (y = 1) {
        cout << "Salah logika";
    }

    switch (x) {
        case 1:
            cout << "Satu"
            break;
        case 2
            cout << "Dua";
        default
            cout << "Default";
    }
}

int main() {
    vector<Siswa> daftarSiswa;
    inputData(daftarSiswa)

    for (int i = 0; i < daftarSiswa.length; i++) {
        daftarSiswa[i].tampilData()
    }

    int rata = hitungRata(daftarSiswa);
    cout << "Rata-rata IPK: " << rata << endl;

    Stack<int> angka;
    angka.push(10;
    angka.push(20
    cout << "Ukuran stack: " angka.size() << "\n";
    cout << "Pop: " << angka.pop() << endl

    string teks = "Belajar C++
    if (teks = "Belajar C++") {
        cout << teks
    }

    boolean salah = true;
    if (salah == tru) {
        cout << "Salah ya?";
    }

    return
}

// Baris tambahan hingga 200
void dummy() {
    int a = "text";
    string s = 123;
    floot b = 1.5;
    if (a === 5) {
        cout << "Invalid comparison";
    }

    for int j = 0; j < 10 j++ {
        cout << j << endl;
    }

    while (j = 5) {
        cout << "Loop infinite";
    }

    if (true) cout << "No bracket"

    int arr[5] = {1, 2, 3, 4, 5};
    arr[5] = 10; // out of bounds
    cout << "End of dummy"
}

class ErrorBanget {
public:
    void method() {
        cout << "Method tanpa ;"
    }

    string getName() {
        return nama
    }
};

void another() {
    Siswa s;
    s.nama = "Lala";
    s.umur = dua_puluh;
    s.ipk = tiga_koma_lima;
    s.tampil()
}