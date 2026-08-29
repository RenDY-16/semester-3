#include <iostream>

struct Node {
    int data;        // Komponen data
    Node* next;      // Komponen pointer ke node berikutnya
};

// 2. Class untuk Mengelola Operasi Linked List
class LinkedList {
private:
    Node* head; // Pointer yang selalu menunjuk ke node pertama (kepala)

public:
    // Constructor: Saat list pertama dibuat, head masih kosong (NULL)
    LinkedList() {
        head = NULL;
    }

    // 3. Fungsi untuk menambah node di AWAL list
    void insertAtBeginning(int newData) {
        // Buat node baru
        Node* newNode = new Node();
        newNode->data = newData;
        
        // Pointer 'next' dari node baru menunjuk ke head yang lama
        newNode->next = head;
                        
        // Head baru sekarang adalah node baru
        head = newNode;
        
        std::cout << "Menambah " << newData << " di awal." << std::endl;
    }

    // 4. Fungsi untuk menambah node di AKHIR list
    void insertAtEnd(int newData) {
        // Buat node baru
        Node* newNode = new Node();
        newNode->data = newData;
        newNode->next = NULL; // Node baru akan jadi yang terakhir

        // Jika list masih kosong, jadikan node baru sebagai head
        if (head == NULL) {
            head = newNode;
            std::cout << "Menambah " << newData << " di akhir (list kosong)." << std::endl;
            return;
        }

        // Telusuri (traverse) list sampai node terakhir
        Node* temp = head;
        while (temp->next != NULL) {
            temp = temp->next; // Pindah ke node berikutnya
        }

        // Ubah 'next' dari node terakhir untuk menunjuk ke node baru
        temp->next = newNode;
        std::cout << "Menambah " << newData << " di akhir." << std::endl;
    }

    // 5. Fungsi untuk menampilkan semua data di list
    void displayList() {
        Node* temp = head;

        // Cek jika list kosong
        if (temp == NULL) {
            std::cout << "List kosong." << std::endl;
            return;
        }

        // Telusuri list sambil mencetak data
        std::cout << "\nIsi List: ";
        std::cout << "HEAD -> ";
        while (temp != NULL) {
            std::cout << temp->data << " -> ";
            temp = temp->next; // Pindah ke node berikutnya
        }
        std::cout << "NULL" << std::endl;
    }
};

// 6. Implementasi (Program Utama)
int main() {
  
    LinkedList myList;

    // Coba tampilkan list (masih kosong)
    myList.displayList();

    // Mengisi list
    myList.insertAtBeginning(10); // List: 10 -> NULL
    myList.insertAtEnd(20);       // List: 10 -> 20 -> NULL
    myList.insertAtBeginning(5);  // List: 5 -> 10 -> 20 -> NULL
    myList.insertAtEnd(30);       // List: 5 -> 10 -> 20 -> 30 -> NULL

    myList.displayList();

    return 0;
}