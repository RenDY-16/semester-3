/* ------------------------- Data Structures ------------------------- */
class Node {
  constructor(data) {
    this.data = data;
    this.next = null;
    this.prev = null;
  }
}

class DoublyLinkedList {
  constructor() {
    this.head = null;
    this.tail = null;
    this.length = 0;
  }
  append(data) {
    const node = new Node(data);
    if (!this.head) {
      this.head = this.tail = node;
    } else {
      this.tail.next = node;
      node.prev = this.tail;
      this.tail = node;
    }
    this.length++;
    return node;
  }
  toArray() {
    const arr = [];
    let curr = this.head;
    while (curr) {
      arr.push(curr);
      curr = curr.next;
    }
    return arr;
  }
  findById(id) {
    let curr = this.head;
    while (curr) {
      if (curr.data.id === id) return curr;
      curr = curr.next;
    }
    return null;
  }
  remove(node) {
    if (!node) return;
    if (node.prev) node.prev.next = node.next;
    else this.head = node.next;
    if (node.next) node.next.prev = node.prev;
    else this.tail = node.prev;
    this.length--;
  }
}

class Queue {
  constructor() {
    this.items = [];
  }
  enqueue(item) {
    this.items.push(item);
  }
  dequeue() {
    return this.items.shift();
  }
  isEmpty() {
    return this.items.length === 0;
  }
  clear() {
    this.items = [];
  }
  toArray() {
    return this.items.slice();
  }
}

// Instantiate lists
const taskList = new DoublyLinkedList();
const noteList = new DoublyLinkedList();
const deadlineQueue = new Queue();
let selectedTaskNode = null;
let selectedNoteNode = null;

/* ------------------------- Navigation Functions ------------------------- */
function showPage(pageId) {
  // hide all pages
  document.querySelectorAll('.page').forEach(page => page.classList.remove('active'));
  // show requested page
  document.getElementById(pageId).classList.add('active');
}

/* ------------------------- Task Functions ------------------------- */
let taskCounter = 1;
function addTask(name, desc, deadline) {
  const task = {
    id: taskCounter++,
    name,
    desc,
    deadline,
    status: 'Belum dikerjakan'
  };
  taskList.append(task);
  updateDeadlineQueue();
}

// Send WhatsApp notification for tasks approaching deadline
function notifyWhatsApp(task) {
  const message = encodeURIComponent(`Pengingat: Tugas "${task.name}" akan segera berakhir pada ${task.deadline}.`);
  // This opens a new WhatsApp window/tab with a prefilled message. Actual sending depends on user action.
  window.open(`https://wa.me/?text=${message}`, '_blank');
}

function updateDeadlineQueue() {
  deadlineQueue.clear();
  const today = new Date();
  const soon = new Date();
  soon.setDate(today.getDate() + 3); // tasks due within next 3 days
  taskList.toArray().forEach(node => {
    const d = new Date(node.data.deadline);
    if (node.data.deadline) {
      if (d >= today && d <= soon) {
        deadlineQueue.enqueue(node.data);
        // Send notification if within next 1 day
        const diff = (d - today) / (1000 * 60 * 60 * 24);
        if (diff <= 1) {
          notifyWhatsApp(node.data);
        }
      }
    }
  });
  renderDeadlineQueue();
}

function renderDeadlineQueue() {
  const queueContainer = document.getElementById('queueTasks');
  const queueListDiv = document.getElementById('queueList');
  const items = deadlineQueue.toArray();
  if (items.length > 0) {
    queueContainer.style.display = 'block';
    queueListDiv.innerHTML = '';
    items.forEach(item => {
      const div = document.createElement('div');
      div.className = 'queue-item';
      div.textContent = `${item.name} — Deadline: ${item.deadline}`;
      queueListDiv.appendChild(div);
    });
  } else {
    queueContainer.style.display = 'none';
  }
}

function renderStatusTable() {
  const tbody = document.getElementById('statusTable').querySelector('tbody');
  tbody.innerHTML = '';
  taskList.toArray().forEach(node => {
    const tr = document.createElement('tr');
    tr.dataset.id = node.data.id;
    // Include the task description in the status table
    tr.innerHTML = `<td>${node.data.id}</td><td>${node.data.name}</td><td>${node.data.deadline || '-'}</td><td>${node.data.status}</td><td>${node.data.desc || '-'}</td>`;
    tbody.appendChild(tr);
  });
  // hide status buttons by default
  document.getElementById('statusButtons').style.display = 'none';
  selectedTaskNode = null;
}

function renderDeadlineTable() {
  const tbody = document.getElementById('deadlineTable').querySelector('tbody');
  tbody.innerHTML = '';
  taskList.toArray().forEach(node => {
    const tr = document.createElement('tr');
    tr.dataset.id = node.data.id;
    tr.innerHTML = `<td>${node.data.id}</td><td>${node.data.name}</td><td>${node.data.deadline || '-'}</td>`;
    tbody.appendChild(tr);
  });
  document.getElementById('deadlineForm').style.display = 'none';
  selectedTaskNode = null;
}

function renderEditCatatanTable() {
  const tbody = document.getElementById('editCatatanTable').querySelector('tbody');
  tbody.innerHTML = '';
  noteList.toArray().forEach(node => {
    const tr = document.createElement('tr');
    tr.dataset.id = node.data.id;
    tr.innerHTML = `<td>${node.data.id}</td><td>${node.data.title}</td>`;
    tbody.appendChild(tr);
  });
}

function renderLihatCatatanTable() {
  const tbody = document.getElementById('lihatCatatanTable').querySelector('tbody');
  tbody.innerHTML = '';
  noteList.toArray().forEach(node => {
    const tr = document.createElement('tr');
    tr.dataset.id = node.data.id;
    tr.innerHTML = `<td>${node.data.id}</td><td>${node.data.title}</td>`;
    tbody.appendChild(tr);
  });
}

/* ------------------------- Note Functions ------------------------- */
let noteCounter = 1;
function addNote(title, content) {
  const note = {
    id: noteCounter++,
    title,
    content
  };
  noteList.append(note);
}

/* ------------------------- Event Listeners ------------------------- */
document.getElementById('toManajemen').addEventListener('click', () => {
  showPage('manajemenMenu');
});
document.getElementById('toCatatan').addEventListener('click', () => {
  showPage('catatanMenu');
});
// Back buttons: use data-back attribute
document.querySelectorAll('.back-btn').forEach(btn => {
  btn.addEventListener('click', () => {
    const target = btn.getAttribute('data-back');
    showPage(target);
    // reset any selection when going back to dashboard
    if (target === 'dashboard') {
      selectedTaskNode = null;
      selectedNoteNode = null;
    }
  });
});

// Management menu navigation
document.getElementById('toInputTugas').addEventListener('click', () => {
  showPage('inputTugasPage');
});
document.getElementById('toStatusTugas').addEventListener('click', () => {
  renderStatusTable();
  showPage('statusTugasPage');
});
document.getElementById('toDeadlineTugas').addEventListener('click', () => {
  renderDeadlineTable();
  showPage('deadlineTugasPage');
});

// Catatan menu navigation
document.getElementById('toInputCatatan').addEventListener('click', () => {
  showPage('inputCatatanPage');
});
document.getElementById('toEditCatatan').addEventListener('click', () => {
  renderEditCatatanTable();
  showPage('editCatatanSelectPage');
});
document.getElementById('toLihatCatatan').addEventListener('click', () => {
  renderLihatCatatanTable();
  showPage('lihatCatatanPage');
});

// Submit new task
document.getElementById('submitTask').addEventListener('click', () => {
  const name = document.getElementById('taskName').value.trim();
  const desc = document.getElementById('taskDesc').value.trim();
  const deadline = document.getElementById('taskDeadline').value;
  const alertBox = document.getElementById('taskAlert');
  if (!name) {
    alertBox.textContent = 'Nama tugas tidak boleh kosong.';
    alertBox.style.display = 'block';
    return;
  }
  alertBox.style.display = 'none';
  addTask(name, desc, deadline);
  // reset form
  document.getElementById('taskName').value = '';
  document.getElementById('taskDesc').value = '';
  document.getElementById('taskDeadline').value = '';
  alert('Tugas berhasil ditambahkan');
});

// Click row in status table
document.getElementById('statusTable').addEventListener('click', (e) => {
  const row = e.target.closest('tr');
  if (!row || !row.dataset.id) return;
  const id = parseInt(row.dataset.id);
  selectedTaskNode = taskList.findById(id);
  // highlight selected row
  document.querySelectorAll('#statusTable tbody tr').forEach(r => r.style.backgroundColor = '#d1d1d1');
  row.style.backgroundColor = '#b8e6ff';
  document.getElementById('statusButtons').style.display = 'flex';
});

// Status buttons
document.getElementById('statusButtons').addEventListener('click', (e) => {
  const btn = e.target.closest('button');
  if (!btn || !selectedTaskNode) return;
  const status = btn.getAttribute('data-status');
  selectedTaskNode.data.status = status;
  renderStatusTable();
  alert('Status tugas diperbarui');
});

// Click row in deadline table
document.getElementById('deadlineTable').addEventListener('click', (e) => {
  const row = e.target.closest('tr');
  if (!row || !row.dataset.id) return;
  const id = parseInt(row.dataset.id);
  selectedTaskNode = taskList.findById(id);
  document.querySelectorAll('#deadlineTable tbody tr').forEach(r => r.style.backgroundColor = '#d1d1d1');
  row.style.backgroundColor = '#b8e6ff';
  document.getElementById('deadlineForm').style.display = 'block';
});

// Update deadline
document.getElementById('updateDeadline').addEventListener('click', () => {
  if (!selectedTaskNode) return;
  const newDeadline = document.getElementById('newDeadline').value;
  if (!newDeadline) {
    document.getElementById('deadlineAlert').textContent = 'Masukkan tanggal deadline.';
    document.getElementById('deadlineAlert').style.display = 'block';
    return;
  }
  document.getElementById('deadlineAlert').style.display = 'none';
  selectedTaskNode.data.deadline = newDeadline;
  updateDeadlineQueue();
  renderDeadlineTable();
  alert('Deadline tugas diperbarui');
});

// Save new note
document.getElementById('saveNote').addEventListener('click', () => {
  const title = document.getElementById('noteTitle').value.trim();
  const content = document.getElementById('noteContent').value.trim();
  const alertBox = document.getElementById('noteAlert');
  if (!title) {
    alertBox.textContent = 'Judul catatan tidak boleh kosong.';
    alertBox.style.display = 'block';
    return;
  }
  alertBox.style.display = 'none';
  addNote(title, content);
  document.getElementById('noteTitle').value = '';
  document.getElementById('noteContent').value = '';
  alert('Catatan berhasil ditambahkan');
});

// Click row in edit catatan table
document.getElementById('editCatatanTable').addEventListener('click', (e) => {
  const row = e.target.closest('tr');
  if (!row || !row.dataset.id) return;
  const id = parseInt(row.dataset.id);
  selectedNoteNode = noteList.findById(id);
  document.getElementById('editNoteTitle').value = selectedNoteNode.data.title;
  document.getElementById('editNoteContent').value = selectedNoteNode.data.content;
  showPage('editCatatanFormPage');
});

// Update note
document.getElementById('updateNote').addEventListener('click', () => {
  if (!selectedNoteNode) return;
  const title = document.getElementById('editNoteTitle').value.trim();
  const content = document.getElementById('editNoteContent').value.trim();
  if (!title) {
    alert('Judul catatan tidak boleh kosong.');
    return;
  }
  selectedNoteNode.data.title = title;
  selectedNoteNode.data.content = content;
  alert('Catatan diperbarui');
  renderEditCatatanTable();
  showPage('editCatatanSelectPage');
});

// Click row in lihat catatan table
document.getElementById('lihatCatatanTable').addEventListener('click', (e) => {
  const row = e.target.closest('tr');
  if (!row || !row.dataset.id) return;
  const id = parseInt(row.dataset.id);
  const node = noteList.findById(id);
  document.getElementById('detailJudul').textContent = node.data.title;
  document.getElementById('detailIsi').textContent = node.data.content || '(kosong)';
  showPage('noteDetailPage');
});

// Expose queue update on page show
document.addEventListener('DOMContentLoaded', () => {
  updateDeadlineQueue();
});