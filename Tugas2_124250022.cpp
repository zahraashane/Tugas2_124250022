#include <iostream>
#include <iomanip>
using namespace std;

struct Node
{
    int nip;
    string nama;
    string divisi;
    string status;

    Node *kiri;
    Node *kanan;
};

struct Stack
{
    int nip;
    string aksi;

    Stack *next;
};

struct Queue
{
    int nip;
    string nama;

    Queue *next;
};

Node *root = nullptr;
Stack *top = nullptr;
Queue *depan = nullptr;
Queue *belakang = nullptr;

Node *buatNode(int nip, string nama, string divisi)
{
    Node *baru = new Node;

    baru->nip = nip;
    baru->nama = nama;
    baru->divisi = divisi;
    baru->status = "Tidak Cuti";

    baru->kiri = nullptr;
    baru->kanan = nullptr;

    return baru;
}

void insertNode(Node *&root, int nip, string nama, string divisi)
{
    if (root == nullptr)
    {
        root = buatNode(nip, nama, divisi);

        cout << "Data karyawan berhasil ditambahkan" << endl;
        return;
    }

    if (nip < root->nip)
    {
        insertNode(root->kiri, nip, nama, divisi);
    }
    else if (nip > root->nip)
    {
        insertNode(root->kanan, nip, nama, divisi);
    }
    else
    {
        cout << "NIP sudah ada!" << endl;
    }
}

void tambahData()
{
    int nip;
    string nama;
    string divisi;

    cout << "NIP    : ";
    cin >> nip;

    cin.ignore();

    cout << "Nama   : ";
    getline(cin, nama);

    cout << "Divisi : ";
    getline(cin, divisi);

    insertNode(root, nip, nama, divisi);
}

void tampilData(Node *root)
{
    if (root == nullptr)
    {
        return;
    }

    tampilData(root->kiri);

    cout << left << setw(10) << root->nip;
    cout << left << setw(20) << root->nama;
    cout << left << setw(20) << root->divisi;
    cout << left << setw(15) << root->status << endl;

    tampilData(root->kanan);
}

Node *cariKaryawan(Node *root, int nip)
{
    if (root == nullptr)
    {
        return nullptr;
    }

    if (root->nip == nip)
    {
        return root;
    }

    if (nip < root->nip)
    {
        return cariKaryawan(root->kiri, nip);
    }
    else
    {
        return cariKaryawan(root->kanan, nip);
    }
}

void simpanAksi(int nip, string aksi)
{
    Stack *baru = new Stack;

    baru->nip = nip;
    baru->aksi = aksi;
    baru->next = top;
    top = baru;
}

void undoAksi()
{
    if (top == nullptr)
    {
        cout << "Tidak ada aksi untuk di-undo" << endl;
        return;
    }

    int nip = top->nip;
    string aksi = top->aksi;

    Node *karyawan = cariKaryawan(root, nip);

    if (karyawan != nullptr)
    {
        if (aksi == "pengajuan")
        {
            karyawan->status = "Tidak Cuti";
            cout << "Undo: Status cuti karyawan dibatalkan" << endl;
        }
        else if (aksi == "selesai")
        {
            karyawan->status = "Cuti";
            cout << "Undo: Status cuti karyawan dikembalikan menjadi cuti" << endl;
        }
    }

    Stack *hapus = top;
    top = top->next;

    delete hapus;
}

void enqueue(int nip, string nama)
{
    Queue *baru = new Queue;

    baru->nip = nip;
    baru->nama = nama;
    baru->next = nullptr;

    if (depan == nullptr)
    {
        depan = baru;
        belakang = baru;
    }
    else
    {
        belakang->next = baru;
        belakang = baru;
    }
}

void dequeue()
{
    if (depan == nullptr)
    {
        return;
    }

    Queue *hapus = depan;
    depan = depan->next;

    if (depan == nullptr)
    {
        belakang = nullptr;
    }

    delete hapus;
}

void tampilAntrian()
{
    if (depan == nullptr)
    {
        cout << "Antrian kosong" << endl;
        return;
    }

    Queue *bantu = depan;

    while (bantu != nullptr)
    {
        cout << bantu->nama << " menunggu giliran cuti" << endl;
        bantu = bantu->next;
    }
}

void pengajuanCuti()
{
    int nip;

    cout << "Masukkan NIP : ";
    cin >> nip;

    Node *karyawan = cariKaryawan(root, nip);

    if (karyawan == nullptr)
    {
        cout << "Karyawan tidak ditemukan!" << endl;
        return;
    }

    if (karyawan->status == "Tidak Cuti")
    {
        karyawan->status = "Cuti";
        simpanAksi(nip, "pengajuan");

        cout << "Pengajuan cuti berhasil" << endl;
    }
    else
    {
        enqueue(karyawan->nip, karyawan->nama);
        cout << "Karyawan sedang cuti, pengajuan masuk ke dalam antrian" << endl;
    }
}

void selesaiCuti()
{
    int nip;

    cout << "Masukkan NIP : ";
    cin >> nip;

    Node *karyawan = cariKaryawan(root, nip);

    if (karyawan == nullptr)
    {
        cout << "Karyawan tidak ditemukan!" << endl;
        return;
    }

    karyawan->status = "Tidak Cuti";
    simpanAksi(nip, "selesai");

    cout << "Cuti berhasil diselesaikan" << endl;

    if (depan != nullptr)
    {
        if (depan->nip == nip)
        {
            karyawan->status = "Cuti";
            cout << "Pengajuan cuti berikutnya langsung diproses dari antrian" << endl;

            dequeue();
        }
    }
}

Node *cariKecil(Node *root)
{
    while (root->kiri != nullptr)
    {
        root = root->kiri;
    }

    return root;
}

Node *hapusKaryawan(Node *root, int nip)
{
    if (root == nullptr)
    {
        return root;
    }

    if (nip < root->nip)
    {
        root->kiri = hapusKaryawan(root->kiri, nip);
    }
    else if (nip > root->nip)
    {
        root->kanan = hapusKaryawan(root->kanan, nip);
    }
    else
    {

        // tidak punya anak

        if (root->kiri == nullptr && root->kanan == nullptr)
        {
            delete root;
            return nullptr;
        }

        // satu anak

        else if (root->kiri == nullptr)
        {
            Node *temp = root->kanan;

            delete root;
            return temp;
        }

        else if (root->kanan == nullptr)
        {
            Node *temp = root->kiri;

            delete root;
            return temp;
        }

        // dua anak

        Node *temp = cariKecil(root->kanan);

        root->nip = temp->nip;
        root->nama = temp->nama;
        root->divisi = temp->divisi;
        root->status = temp->status;
        root->kanan = hapusKaryawan(root->kanan, temp->nip);
    }

    return root;
}

void menuHapus()
{
    int nip;

    cout << "Masukkan NIP yang ingin dihapus : ";
    cin >> nip;

    Node *cek = cariKaryawan(root, nip);

    if (cek == nullptr)
    {
        cout << "Karyawan tidak ditemukan!" << endl;
        return;
    }

    root = hapusKaryawan(root, nip);

    cout << "Data karyawan berhasil dihapus" << endl;
}

int main()
{
    int pilih;
    do
    {
        cout << endl;
        cout << "===== SISTEM CUTI KARYAWAN =====" << endl;
        cout << "1. Tambah Data Karyawan" << endl;
        cout << "2. Tampilan Data Karyawan" << endl;
        cout << "3. Pengajuan Cuti" << endl;
        cout << "4. Selesai Cuti" << endl;
        cout << "5. Hapus Data Karyawan" << endl;
        cout << "6. Undo Aktivitas Terakhir" << endl;
        cout << "7. Tampilan Antrian Cuti" << endl;
        cout << "0. Keluar" << endl;
        cout << "================================" << endl;
        cout << "Pilih : ";
        cin >> pilih;

        switch (pilih)
        {

        case 1:
        {
            tambahData();
            break;
        }

        case 2:
        {
            cout << endl;
            cout << "============================================================" << endl;
            cout << left << setw(10) << "NIP";
            cout << left << setw(20) << "Nama";
            cout << left << setw(20) << "Divisi";
            cout << left << setw(15) << "Status" << endl;
            cout << "============================================================" << endl;

            if (root == nullptr)
            {
                cout << "Data kosong" << endl;
            }
            else
            {
                tampilData(root);
            }
            break;
        }

        case 3:
        {
            pengajuanCuti();
            break;
        }

        case 4:
        {
            selesaiCuti();
            break;
        }

        case 5:
        {
            menuHapus();
            break;
        }

        case 6:
        {
            undoAksi();
            break;
        }

        case 7:
        {
            tampilAntrian();
            break;
        }

        case 0:
        {
            cout << "Program selesai." << endl;
            break;
        }

        default:
        {
            cout << "Pilihan tidak tersedia." << endl;
        }
        }

    } while (pilih != 0);

    return 0;
}
