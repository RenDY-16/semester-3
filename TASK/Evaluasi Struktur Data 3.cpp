#include <iostream>
using namespace std;

#define MAX 6  // Kapasitas array

class Stack {
private:
    int arr[MAX];
    int top;
public:
    Stack() {
        top = -1;  // Inisialisasi stack kosong
    }
    void push(int nilai) {
        if (top >= MAX - 1) {
            cout << "Stack penuh!" << endl;
        } else {
            arr[++top] = nilai;
            cout << "Menambahkan "<< nilai << " kedalam stack." << endl;
        }
    }
    void pop() {
        if (top < 0) {
            cout << "Stack kosong!" << endl;
        } else {
            cout << arr[top--] << " diambil dari stack." << endl;
        }
    }
    void display() {
        if (top < 0) {
            cout << "Stak kosong!" << endl;
        } else {
            cout << "Isi Stack: ";
            for (int i = top; i >= 0; i--) {
                cout << arr[i] << " ";
            }
            cout << endl;
        }
    }
    void clear() {
        top = -1;
        cout << "Stack telah dikosongkan." << endl;
    }
};

int main() {
    Stack stack;  
    int choice, nilai;

    cout << "Nama\t: Rendi Pratama\n";
    cout << "Stambuk\t: 13020240184\n";

    do {
        cout << "Implementasi Stack dengan array\n";
        cout << " ============================== \n\n";
        cout << "Menu: \n";
        cout << " 1. Push Data\n";
        cout << " 2. Pop Data\n";
        cout << " 3. Tampilkan Isi Stack\n";
        cout << " 4. Kosongkan Stack\n";
        cout << " 5. Keluar\n";
        cout << "Masukkan Pilihan [1..5]: ";
        cin >> choice;
        cout << "\n";
        switch (choice) {
        case 1:
            cout << "Masukkan nilai untuk push: ";
            cin >> nilai;
            stack.push(nilai);
            break;
        case 2:
            stack.pop();
            break;
        case 3:
            stack.display();
            break;
        case 4:
            stack.clear();
            break;
        case 5:
            cout << "Keluar dari program.\n";
            break;
        default:
            cout << "Pilihan tidak valid!\n";
        }
        cout << " ==============================\n";
    } while (choice != 5);
}
