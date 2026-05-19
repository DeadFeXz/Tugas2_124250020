#include <iostream>
#include <string>
using namespace std;

// ==== STRUKTUR DATA ====

// Node untuk Binary Search Tree (Penyimpanan data karyawan)
struct Karyawan {
    int nip;
    string nama;
    string divisi;
    bool cuti; 
    
    Karyawan *left;
    Karyawan *right;
    Karyawan(int nip, string nama, string divisi) : nip(nip), nama(nama), divisi(divisi), cuti(false), left(nullptr), right(nullptr) {}
};

// Node untuk Stack (Riwayat aksi)
struct StackNode {
    int nip;          
    int tipe;        
    int extraNip;     
    StackNode *next;
    StackNode(int nip, int tipe, int extraNip = -1) : nip(nip), tipe(tipe), extraNip(extraNip), next(nullptr) {}
};

// Node untuk Queue (Antrian pengajuan cuti)
struct QueueNode {
    int nip;
    QueueNode *next;
    QueueNode(int nip) : nip(nip), next(nullptr) {}
};

//==== BST ====

// Menyisipkan karyawan ke BST (berdasarkan NIP)
void insertKaryawan(Karyawan *&root, int nip, string nama, string divisi) {
    if (root == nullptr) {
        root = new Karyawan(nip, nama, divisi);
        cout << "Data karyawan berhasil ditambahkan" << endl;
        return;
    }
    if (nip < root->nip)
        insertKaryawan(root->left, nip, nama, divisi);
    else if (nip > root->nip)
        insertKaryawan(root->right, nip, nama, divisi);
    else
        cout << "NIP sudah terdaftar!" << endl;
}

// Mencari karyawan berdasarkan NIP 
Karyawan* cariKaryawan(Karyawan *root, int nip) {
    while (root != nullptr) {
        if (nip == root->nip)
            return root;
        else if (nip < root->nip)
            root = root->left;
        else
            root = root->right;
    }
    return nullptr;
}

// Mencetak semua karyawan secara inorder (urut NIP)
void tampilKaryawan(Karyawan *root) {
    if (root == nullptr) return;
    tampilKaryawan(root->left);
    cout << "NIP: " << root->nip << ", Nama: " << root->nama << ", Divisi: " << root->divisi;
    cout << ", Status: " << (root->cuti ? "Cuti" : "Tidak Cuti") << endl;
    tampilKaryawan(root->right);
}

// Mencari node dengan nilai minimum pada subtree 
Karyawan* cariMin(Karyawan *root) {
    while (root->left != nullptr)
        root = root->left;
    return root;
}

// Menghapus karyawan dari BST berdasarkan NIP
void hapusKaryawan(Karyawan *&root, int nip) {
    if (root == nullptr) {
        cout << "Karyawan tidak ditemukan!" << endl;
        return;
    }
    
    if (nip < root->nip)
        hapusKaryawan(root->left, nip);
    else if (nip > root->nip)
        hapusKaryawan(root->right, nip);
    else {
       
        if (root->left == nullptr) {
            Karyawan *temp = root->right;
            delete root;
            root = temp;
        } else if (root->right == nullptr) {
            Karyawan *temp = root->left;
            delete root;
            root = temp;
        } else {
            
            Karyawan *successor = cariMin(root->right);
            root->nip = successor->nip;
            root->nama = successor->nama;
            root->divisi = successor->divisi;
            root->cuti = successor->cuti;
            hapusKaryawan(root->right, successor->nip);
        }
        cout << "Data karyawan berhasil dihapus" << endl;
    }
}

// ==== STACK ====

StackNode *stackTop = nullptr;

void pushStack(int nip, int tipe, int extraNip = -1) {
    StackNode *nodeBaru = new StackNode(nip, tipe, extraNip);
    nodeBaru->next = stackTop;
    stackTop = nodeBaru;
}

bool isStackEmpty() {
    return stackTop == nullptr;
}

StackNode* popStack() {
    if (isStackEmpty()) return nullptr;
    StackNode *temp = stackTop;
    stackTop = stackTop->next;
    return temp;
}

// ==== QUEUE ====

QueueNode *queueDepan = nullptr;
QueueNode *queueBelakang = nullptr;

void enqueue(int nip) {
    QueueNode *nodeBaru = new QueueNode(nip);
    if (queueBelakang == nullptr) {
        queueDepan = queueBelakang = nodeBaru;
    } else {
        queueBelakang->next = nodeBaru;
        queueBelakang = nodeBaru;
    }
}

int dequeue() {
    if (queueDepan == nullptr) return -1;
    QueueNode *temp = queueDepan;
    int nip = temp->nip;
    queueDepan = queueDepan->next;
    if (queueDepan == nullptr) queueBelakang = nullptr;
    delete temp;
    return nip;
}

// Menambah elemen di depan queue (khusus untuk undo)
void pushFrontQueue(int nip) {
    QueueNode *nodeBaru = new QueueNode(nip);
    if (queueDepan == nullptr) {
        queueDepan = queueBelakang = nodeBaru;
    } else {
        nodeBaru->next = queueDepan;
        queueDepan = nodeBaru;
    }
}

bool isQueueEmpty() {
    return queueDepan == nullptr;
}

// Menampilkan isi antrian (dengan nama karyawan dari BST)
void tampilAntrian(Karyawan *rootBST) {
    if (isQueueEmpty()) {
        cout << "Antrian kosong" << endl;
        return;
    }
    QueueNode *bantu = queueDepan;
    while (bantu != nullptr) {
        Karyawan *k = cariKaryawan(rootBST, bantu->nip);
        if (k != nullptr)
            cout << "[" << k->nama << "] menunggu giliran cuti" << endl;
        else
            cout << "[NIP " << bantu->nip << "] menunggu giliran cuti" << endl;
        bantu = bantu->next;
    }
}

// ==== FUNGSI UTAMA SISTEM ====

// Mencatat pengajuan cuti
void ajukanCuti(Karyawan *rootBST) {
    int nip;
    cout << "Masukkan NIP karyawan: ";
    cin >> nip;
    
    Karyawan *k = cariKaryawan(rootBST, nip);
    if (k == nullptr) {
        cout << "Karyawan tidak ditemukan!" << endl;
        return;
    }
    
    if (!k->cuti) {
        k->cuti = true;
        pushStack(nip, 0); // tipe 0 = pengajuan cuti
        cout << "Pengajuan cuti berhasil" << endl;
    } else {
        enqueue(nip);
        cout << "Karyawan sedang cuti, pengajuan masuk ke dalam antrian" << endl;
    }
}

// Mencatat selesai cuti
void selesaiCuti(Karyawan *rootBST) {
    int nip;
    cout << "Masukkan NIP karyawan yang selesai cuti: ";
    cin >> nip;
    
    Karyawan *k = cariKaryawan(rootBST, nip);
    if (k == nullptr) {
        cout << "Karyawan tidak ditemukan!" << endl;
        return;
    }
    
    if (!k->cuti) {
        cout << "Karyawan ini tidak sedang cuti!" << endl;
        return;
    }
    
    // Selesai cuti
    k->cuti = false;
    int antrianDiproses = -1;
    
    // Cek apakah ada antrian yang bisa diproses
    if (!isQueueEmpty()) {
        antrianDiproses = dequeue();
        Karyawan *kAntri = cariKaryawan(rootBST, antrianDiproses);
        if (kAntri != nullptr) {
            kAntri->cuti = true;
            cout << "Pengajuan cuti berikutnya langsung diproses dari antrian" << endl;
        } else {
            antrianDiproses = -1;
        }
    }
    
    pushStack(nip, 1, antrianDiproses);
    cout << "Cuti berhasil diselesaikan" << endl;
}

// Undo aksi terakhir
void undo(Karyawan *rootBST) {
    if (isStackEmpty()) {
        cout << "Tidak ada aksi untuk di-undo" << endl;
        return;
    }
    
    StackNode *aksi = popStack();
    Karyawan *k = cariKaryawan(rootBST, aksi->nip);
    
    if (aksi->tipe == 0) {
        // Undo pengajuan cuti
        if (k != nullptr) {
            k->cuti = false;
            cout << "Undo: Status cuti karyawan dibatalkan" << endl;
        } else {
            cout << "Karyawan sudah tidak ada, undo gagal" << endl;
        }
    } else if (aksi->tipe == 1) {
        // Undo selesai cuti
        if (k != nullptr) {
            k->cuti = true; 
            if (aksi->extraNip != -1) {
                // Batalkan proses antrian yang sudah diproses
                Karyawan *kAntri = cariKaryawan(rootBST, aksi->extraNip);
                if (kAntri != nullptr) {
                    kAntri->cuti = false;
                }
                // Kembalikan antrian ke depan
                pushFrontQueue(aksi->extraNip);
            }
            cout << "Undo: Status cuti karyawan dikembalikan menjadi cuti" << endl;
        } else {
            cout << "Karyawan sudah tidak ada, undo gagal" << endl;
        }
    }
    delete aksi;
}

// Menampilkan antrian
void tampilAntrianKaryawan(Karyawan *rootBST) {
    tampilAntrian(rootBST);
}

// ==== MENU UTAMA ====

int main() {
    Karyawan *root = nullptr;
    int pilihan;
    
    do {
        cout << "\n===== SISTEM MANAJEMEN CUTI KARYAWAN =====" << endl;
        cout << "1. Tambah Karyawan" << endl;
        cout << "2. Tampil Semua Karyawan" << endl;
        cout << "3. Ajukan Cuti" << endl;
        cout << "4. Selesai Cuti" << endl;
        cout << "5. Hapus Karyawan" << endl;
        cout << "6. Undo" << endl;
        cout << "7. Tampilkan Antrian Cuti" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilihan: ";
        cin >> pilihan;
        
        switch (pilihan) {
            case 1: {
                int nip;
                string nama, divisi;
                cout << "NIP (angka): "; cin >> nip;
                cout << "Nama: "; cin.ignore(); getline(cin, nama);
                cout << "Divisi: "; getline(cin, divisi);
                insertKaryawan(root, nip, nama, divisi);
                break;
            }
            case 2:
                if (root == nullptr) cout << "Belum ada data karyawan." << endl;
                else tampilKaryawan(root);
                break;
            case 3:
                ajukanCuti(root);
                break;
            case 4:
                selesaiCuti(root);
                break;
            case 5: {
                int nip;
                cout << "Masukkan NIP karyawan yang akan dihapus: "; cin >> nip;
                hapusKaryawan(root, nip);
                break;
            }
            case 6:
                undo(root);
                break;
            case 7:
                tampilAntrianKaryawan(root);
                break;
            case 0:
                cout << "Terima kasih." << endl;
                break;
            default:
                cout << "Pilihan tidak valid!" << endl;
        }
    } while (pilihan != 0);
    

    return 0;
}
