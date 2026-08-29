#include <iostream>
using namespace std;

struct Node {
    int data;
    Node *next;
    Node *prev;
};

Node *head = NULL, *tail = NULL, *x = NULL;

void buatNodeAwal(int i){
    head = new Node;
    head->data = i;
    head->prev = NULL;
    head->next = NULL;
    tail = head;
}

void tambahDiDepan(int i){
    x = new Node;
    x->data = i;
    x->next = head;
    x->prev = NULL;
    head->prev = x;
    head = x;
}

void tambahDiBelakang(int i){
    x = new Node;
    x->data = i;
    x->prev = tail;
    x->next = NULL;
    tail->next = x;
    tail = x;
}

void tambahDiTengah(int i, int j){
    x = head;
    while(x != NULL && x->data != j){
        x = x->next;
    }
    if(x == NULL){
        cout << "Data tidak ditemukan.\n";
        return;
    }

    Node *n = new Node;
    n->data = i;
    n->next = x->next;
    n->prev = x;

    if(x->next != NULL)
        x->next->prev = n;

    x->next = n;

    if(x == tail)
        tail = n;
}

void hapusDiDepan(){
    if(head == NULL){
        cout << "List kosong.\n";
        return;
    }

    x = head;
    head = head->next;

    if(head != NULL)
        head->prev = NULL;
    else
        tail = NULL;

    delete x;
}

void hapusDiBelakang(){
    if(tail == NULL){
        cout << "List kosong.\n";
        return;
    }

    x = tail;
    tail = tail->prev;

    if(tail != NULL)
        tail->next = NULL;
    else
        head = NULL;

    delete x;
}

void hapusDiTengah(int i){
    x = head;
    while(x != NULL && x->data != i){
        x = x->next;
    }

    if(x == NULL){
        cout << "Data tidak ditemukan.\n";
        return;
    }

    if(x == head){
        hapusDiDepan();
        return;
    }

    if(x == tail){
        hapusDiBelakang();
        return;
    }

    x->prev->next = x->next;
    x->next->prev = x->prev;

    delete x;
}

void tampilDariDepan(){
    x = head;
    cout << "Isi Linked List\n===============\n";
    while(x != NULL){
        cout << x->data << " ";
        x = x->next;
    }
    cout << endl;
}

void tampilDariBelakang(){
    x = tail;
    cout << "Isi Linked List\n===============\n";
    while(x != NULL){
        cout << x->data << " ";
        x = x->prev;
    }
    cout << endl;
}

int main(){
    int pil, nilai, key;

    do {
        cout << "\nMenu:\n";
        cout << "1. Buat Node Awal\n";
        cout << "2. Tambah Node\n";
        cout << "3. Hapus Node\n";
        cout << "4. Tampil Data\n";
        cout << "5. Keluar\n";
        cout << "Masukkan pilihan [1..5] : ";
        cin >> pil;
        system("cls");
        switch(pil){
            case 1:
                cout << "Buat Node Baru\n";
                cout << "==============\n\n";
                cout << "Masukkan nilai: ";
                cin >> nilai;
                buatNodeAwal(nilai);
                cout << "Nilai " << nilai << " berhasil dimasukkan di node awal.\n";
                break;

            case 2:
                cout << "Pilihan:\n";
                cout << "1. Tambah Node di Depan\n";
                cout << "2. Tambah Node di Belakang\n";
                cout << "3. Tambah Node di Tengah\n";
                cout << "4. Batal\n";
                cout << "Masukkan pilihan [1..4] : ";
                cin >> pil;

                if(pil == 1){
                    cout << "Tambah Node di Depan\n";
                    cout << "====================\n\n";
                    cout << "Masukkan nilai: ";
                    cin >> nilai;
                    tambahDiDepan(nilai);
                    cout << "Node dengan nilai " << nilai << " berhasil ditambahkan pada posisi depan.\n";
                }
                else if(pil == 2){
                    cout << "Tambah Node di Belakang\n";
                    cout << "=======================\n\n";
                    cout << "Masukkan nilai: ";
                    cin >> nilai;
                    tambahDiBelakang(nilai);
                }
                else if(pil == 3){
                    cout << "Tambah Node di Tengah\n";
                    cout << "=====================\n\n";
                    cout << "Nilai baru : ";
                    cin >> nilai;
                    cout << "Disisipkan setelah : ";
                    cin >> key;
                    tambahDiTengah(nilai, key);
                }
                break;

            case 3:
                cout << "Pilihan:\n";
                cout << "1. Hapus dari depan\n";
                cout << "2. Hapus dari belakang\n";
                cout << "3. Hapus dari tengah\n";
                cout << "4. Batal\n";
                cout << "Masukkan pilihan [1..4] : ";
                cin >> pil;

                if(pil == 1) hapusDiDepan();
                else if(pil == 2) hapusDiBelakang();
                else if(pil == 3){
                    cout << "Masukkan nilai yang akan dihapus: ";
                    cin >> nilai;
                    hapusDiTengah(nilai);
                }
                break;

            case 4:
                cout << "Pilihan:\n";
                cout << "1. Tampil dari depan\n";
                cout << "2. Tampil dari belakang\n";
                cout << "3. Batal\n";
                cout << "Masukkan pilihan [1..3] : ";
                cin >> pil;
                system("cls");
                if(pil == 1) tampilDariDepan();
                else if(pil == 2) tampilDariBelakang();
                break;

            case 5:
                cout << "Keluar...\n";
                break;

            default:
                cout << "Pilihan tidak valid.\n";
        }system("pause");
         system("cls");

    } while(pil != 5);

    return 0;
}
