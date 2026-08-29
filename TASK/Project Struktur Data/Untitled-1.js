// Struktur Node
class Node {
    constructor(data) {
        this.data = data;
        this.prev = null;  // Pointer ke node sebelumnya
        this.next = null;  // Pointer ke node berikutnya
    }
}

// Struktur Double Linked List untuk Tugas
class DoubleLinkedList {
    constructor() {
        this.head = null;
        this.tail = null;
    }

    // Menambahkan tugas baru di akhir list
    append(data) {
        const newNode = new Node(data);

        if (!this.tail) {
            this.head = newNode;
            this.tail = newNode;
        } else {
            this.tail.next = newNode;
            newNode.prev = this.tail;
            this.tail = newNode;
        }
    }

    // Menampilkan semua tugas dalam list
    printList() {
        let currentNode = this.head;
        let nodes = [];
        while (currentNode) {
            nodes.push(currentNode.data);
            currentNode = currentNode.next;
        }
        console.log(nodes);
    }
}

// Membuat instance dari DoubleLinkedList
const tugasList = new DoubleLinkedList();

// Fungsi untuk menambahkan tugas
function tambahTugas(nama, deskripsi, deadline) {
    const tugas = { nama, deskripsi, deadline, status: 'Belum Dikerjakan' };
    tugasList.append(tugas);
    alert('Tugas berhasil disimpan!');
}

// Fungsi untuk menampilkan semua tugas
function tampilkanTugas() {
    tugasList.printList();
}

// Fungsi untuk mengatur status tugas
function setStatusTugas() {
    const status = document.getElementById('statusTugas').value;
    if (!status) {
        alert('Status tidak boleh kosong!');
        return;
    }
    // Asumsikan kita mengubah status tugas pertama sebagai contoh
    tugasList.head.data.status = status;
    alert('Status tugas diperbarui!');
}

// Fungsi untuk mengatur deadline tugas
function setDeadlineTugas() {
    const deadline = document.getElementById('deadlineTugas').value;
    if (!deadline) {
        alert('Deadline tidak boleh kosong!');
        return;
    }
    // Asumsikan kita mengubah deadline tugas pertama sebagai contoh
    tugasList.head.data.deadline = deadline;
    alert('Deadline tugas diperbarui!');
}

// Navigasi antar bagian
function navigateTo(section) {
    const sections = document.querySelectorAll('div');
    sections.forEach((sectionElement) => {
        sectionElement.classList.add('hidden');
    });
    document.getElementById(section).classList.remove('hidden');
}

// Kembali ke Dashboard
function backToDashboard() {
    navigateTo('dashboard');
}

// Kembali ke Management Tugas
function backToManagementTugas() {
    navigateTo('management-tugas');
}

// Menangani penyimpanan Catatan
document.getElementById('catatanForm').addEventListener('submit', function(e) {
    e.preventDefault();
    const judul = document.getElementById('judul').value;
    const isi = document.getElementById('isi').value;

    // Menambahkan catatan ke linked list atau lokal (untuk contoh ini, langsung tampilkan ke console)
    console.log('Catatan disimpan:', judul, isi);

    // Reset form setelah disubmit
    document.getElementById('judul').value = '';
    document.getElementById('isi').value = '';
});

// Menangani penyimpanan Tugas
document.getElementById('tugasForm').addEventListener('submit', function(e) {
    e.preventDefault();
    const tugasNama = document.getElementById('tugasNama').value;
    const tugasDeskripsi = document.getElementById('tugasDeskripsi').value;
    const tugasDeadline = document.getElementById('tugasDeadline').value;
    tambahTugas(tugasNama, tugasDeskripsi, tugasDeadline);
    document.getElementById('tugasNama').value = '';
    document.getElementById('tugasDeskripsi').value = '';
    document.getElementById('tugasDeadline').value = '';
});
