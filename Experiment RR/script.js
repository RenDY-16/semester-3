// Fungsi untuk meminta izin notifikasi
function requestNotificationPermission() {
    if (Notification.permission !== "granted") {
        Notification.requestPermission().then(function(permission) {
            if (permission === "granted") {
                console.log("Izin notifikasi diberikan.");
            } else {
                console.log("Izin notifikasi ditolak.");
            }
        });
    }
}

// Menampilkan notifikasi ketika tugas sudah mendekati deadline
function showNotification(title, body) {
    if (Notification.permission === "granted") {
        const notification = new Notification(title, {
            body: body,
            icon: 'icon.png' // Anda dapat menambahkan ikon jika ingin
        });
    }
}

// Fungsi untuk menambahkan tugas ke daftar
function tambahTugas() {
    const tugasInput = document.getElementById('tugasInput').value;
    const tugasDeadline = document.getElementById('tugasDeadline').value;
    
    if (tugasInput && tugasDeadline) {
        const li = document.createElement('li');
        li.textContent = `${tugasInput} (Deadline: ${new Date(tugasDeadline).toLocaleString()})`;
        document.getElementById('tugasList').appendChild(li);

        // Menyimpan tugas dan deadline ke localStorage (opsional)
        let tugasList = JSON.parse(localStorage.getItem('tugas')) || [];
        tugasList.push({ tugas: tugasInput, deadline: tugasDeadline });
        localStorage.setItem('tugas', JSON.stringify(tugasList));

        // Menjadwalkan pemberitahuan
        setReminder(tugasInput, tugasDeadline);
        
        document.getElementById('tugasInput').value = ''; // Bersihkan input
        document.getElementById('tugasDeadline').value = ''; // Bersihkan tanggal
    }
}

// Fungsi untuk memeriksa deadline dan memberikan notifikasi
function setReminder(tugas, deadline) {
    const deadlineDate = new Date(deadline).getTime();
    const currentTime = new Date().getTime();
    
    // Hitung selisih waktu dalam milidetik
    const timeDifference = deadlineDate - currentTime;

    // Jika deadline tugas sudah dekat (misalnya 1 jam sebelum deadline)
    if (timeDifference > 0 && timeDifference <= 3600000) {  // 3600000 ms = 1 jam
        setTimeout(() => {
            showNotification("Tugas Mendekati Deadline!", `Tugas "${tugas}" akan jatuh tempo dalam 1 jam.`);
        }, timeDifference);
    }
}

// Fungsi untuk memuat tugas yang disimpan di localStorage
function loadTugas() {
    const tugasList = JSON.parse(localStorage.getItem('tugas')) || [];
    tugasList.forEach(tugasObj => {
        const li = document.createElement('li');
        li.textContent = `${tugasObj.tugas} (Deadline: ${new Date(tugasObj.deadline).toLocaleString()})`;
        document.getElementById('tugasList').appendChild(li);

        // Menjadwalkan pemberitahuan
        setReminder(tugasObj.tugas, tugasObj.deadline);
    });
}

// Menampilkan tab pertama (tugas) secara default
window.onload = function() {
    showTab('tugas');
    requestNotificationPermission();  // Meminta izin untuk notifikasi
    loadTugas();  // Memuat tugas yang telah disimpan
}

// Fungsi untuk menampilkan tab
function showTab(tabId) {
    const tabs = document.querySelectorAll('.tab-content');
    tabs.forEach(tab => tab.style.display = 'none');
    document.getElementById(tabId).style.display = 'block';
}
