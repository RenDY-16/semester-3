#include <iostream>
#include <queue>
#include <string>
#include <sstream>
#include <algorithm>
#include <limits> // Untuk numeric_limits

using namespace std;

// --- 1. STRUKTUR DATA ---

struct Task {
    int deadline_date; // Key BST: Format YYMMDD (cth: 251119)
    string description;
    string task_id; // Digunakan sebagai tie-breaker untuk keunikan

    // Constructor
    Task(int dd, string desc, string id) : 
        deadline_date(dd), description(desc), task_id(id) {}
};

struct BSTNode {
    Task task;
    BSTNode* left;
    BSTNode* right;

    BSTNode(Task t) : task(t), left(nullptr), right(nullptr) {}
};

// Global Queue untuk antrian peringatan
queue<Task> notificationQueue; 
// Pointer global ke akar BST
BSTNode* taskRoot = nullptr; 

// --- 2. IMPLEMENTASI FUNGSI BST ---

// A. Sisipkan Tugas Baru (Insert)
BSTNode* insertTask(BSTNode* root, Task task) {
    if (root == nullptr) {
        return new BSTNode(task);
    }

    // Urutkan berdasarkan deadline_date
    if (task.deadline_date < root->task.deadline_date) {
        root->left = insertTask(root->left, task);
    } 
    // Jika deadline sama, gunakan task_id sebagai tie-breaker
    else if (task.deadline_date == root->task.deadline_date) {
        if (task.task_id < root->task.task_id) {
            root->left = insertTask(root->left, task);
        } else {
            root->right = insertTask(root->right, task);
        }
    }
    else {
        root->right = insertTask(root->right, task);
    }

    return root;
}

// Fungsi Helper: Mencari simpul terkecil di subtree (Successor)
BSTNode* findMin(BSTNode* node) {
    BSTNode* current = node;
    while (current && current->left != nullptr) {
        current = current->left;
    }
    return current;
}

// B. Hapus Tugas (Delete)
BSTNode* deleteTask(BSTNode* root, int deadline_key, string id_key) {
    if (root == nullptr) return root;

    // 1. Traverse ke bawah
    if (deadline_key < root->task.deadline_date) {
        root->left = deleteTask(root->left, deadline_key, id_key);
    } 
    else if (deadline_key > root->task.deadline_date) {
        root->right = deleteTask(root->right, deadline_key, id_key);
    } 
    // Jika deadline sama, cek ID untuk menemukan node yang tepat
    else {
        if (id_key < root->task.task_id) {
            root->left = deleteTask(root->left, deadline_key, id_key);
            return root;
        }
        if (id_key > root->task.task_id) {
            root->right = deleteTask(root->right, deadline_key, id_key);
            return root;
        }
        
        // --- 2. Node Ditemukan, Lakukan Penghapusan ---

        // Kasus 1 & 2: Satu atau Nol Anak
        if (root->left == nullptr) {
            BSTNode* temp = root->right;
            delete root;
            return temp;
        } else if (root->right == nullptr) {
            BSTNode* temp = root->left;
            delete root;
            return temp;
        }

        // Kasus 3: Dua Anak
        BSTNode* temp = findMin(root->right); // Dapatkan Successor
        root->task = temp->task; // Salin data Successor ke node ini
        
        // Hapus Successor dari posisi aslinya
        root->right = deleteTask(root->right, temp->task.deadline_date, temp->task.task_id);
    }
    return root;
}

// C. Menelusuri BST dan Memuat Tugas ke Queue
void loadTasksToQueue(BSTNode* root, int currentDate) {
    if (root != nullptr) {
        // Optimasi: Hanya cek subtree yang relevan (tenggat > hari ini)
        if (root->task.deadline_date >= currentDate) {
             loadTasksToQueue(root->left, currentDate);

            // Jika tenggat waktu adalah hari ini, masukkan ke antrian
            if (root->task.deadline_date == currentDate) {
                notificationQueue.push(root->task);
            }
        }
        
        // Cek sisi kanan
        loadTasksToQueue(root->right, currentDate);
    }
}

// --- 3. FUNGSI UTAMA PROGRAM ---

// Fungsi Helper untuk membuat ID unik
string generate_task_id(int counter) {
    stringstream ss;
    ss << "TID" << counter;
    return ss.str();
}

// Fungsi memproses Queue dan menghapus dari BST
void processNotifications() {
    if (notificationQueue.empty()) {
        cout << "\n[INFO] Tidak ada peringatan tugas hari ini." << endl;
        return;
    }

    cout << "\n--- Memproses Antrian Peringatan (FIFO) ---" << endl;

    while (!notificationQueue.empty()) {
        Task t = notificationQueue.front();
        
        // 1. Dequeue (Proses Peringatan)
        cout << "✅ [NOTIFIKASI] Tugas: " << t.description 
             << " | ID: " << t.task_id 
             << " | Tenggat: " << t.deadline_date << endl;
        
        notificationQueue.pop(); // Hapus dari antrian Queue

        // 2. Hapus dari BST (Integrasi Kunci)
        taskRoot = deleteTask(taskRoot, t.deadline_date, t.task_id);
        cout << "   [BST Update] Tugas '" << t.description << "' dihapus dari daftar utama." << endl;
    }

    cout << "--- Antrian peringatan selesai diproses. ---" << endl;
}

int main() {
    
    // SIMULASI TANGGAL HARI INI: 19 November 2025
    int todayDate = 251119; 
    cout << "=======================================" << endl;
    cout << "SIMULASI SISTEM PERINGATAN TUGAS (BST & QUEUE)" << endl;
    cout << "Tanggal Hari Ini: " << todayDate << endl;
    cout << "=======================================" << endl;

    // --- INPUT TUGAS BARU SECARA INTERAKTIF ---
    
    string deskripsi;
    int deadline;
    char lanjut;
    int task_counter = 100;

    do {
        cout << "\n--- INPUT TUGAS BARU ---" << endl;
        
        cout << "Masukkan Tenggat Waktu (Format YYMMDD, cth: 251231): ";
        if (!(cin >> deadline)) {
            cout << "Input tidak valid. Program dihentikan." << endl;
            break;
        }

        cout << "Masukkan Deskripsi Tugas: ";
        // Bersihkan buffer setelah cin >> deadline
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
        getline(cin, deskripsi); 

        // Buat ID unik dan objek Task
        string id = generate_task_id(task_counter++);
        Task newTask(deadline, deskripsi, id);

        // Sisipkan ke BST
        taskRoot = insertTask(taskRoot, newTask);
        
        cout << "✅ Tugas '" << deskripsi << "' (ID: " << id << ") berhasil dimasukkan ke BST." << endl;

        cout << "\nTambahkan tugas lain? (y/n): ";
        cin >> lanjut;
        
    } while (lanjut == 'y' || lanjut == 'Y');

    // --- MEMUAT TUGAS KE QUEUE ---
    cout << "\n=======================================" << endl;
    cout << "Memuat Tugas Jatuh Tempo Hari Ini (" << todayDate << ") ke Queue..." << endl;
    loadTasksToQueue(taskRoot, todayDate);
    
    // --- MEMPROSES QUEUE (PENGIRIMAN NOTIFIKASI) ---
    processNotifications();
    
    cout << "\n=======================================" << endl;
    cout << "Program Selesai." << endl;

    return 0;
}