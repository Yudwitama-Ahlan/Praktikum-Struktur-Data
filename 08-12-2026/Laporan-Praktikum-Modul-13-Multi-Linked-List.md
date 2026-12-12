<h1 align="center">Laporan Praktikum Modul 13 - Multi Linked List</h1>
<p align="center">Yudwitama Ahlan Putra Hayuning Bawana - 109082530016</p>

## Dasar Teori

Pada struktur data _linked list_ biasa, setiap elemen hanya terhubung dalam satu jalur linier sehingga kurang praktis saat data memiliki hubungan bertingkat atau saling berkaitan antar kelompok. Untuk menangani hubungan seperti itu, digunakan _Multi Linked List_ yang memungkinkan beberapa _list_ berbeda saling terhubung lewat pointer [[1]](https://www.geeksforgeeks.org/dsa/introduction-to-multi-linked-list/). Pengelolaan data dinamis berbasis pointer juga memberi keleluasaan karena ruang memori bisa dialokasikan saat data ditambah dan dilepas kembali ketika data tidak lagi dibutuhkan [[2]](https://ejournal.umbp.ac.id/index.php/lofian/article/view/183). Selain _Multi Linked List_, pada modul ini saya juga mempraktikkan _Circular Linked List_, yaitu variasi _linked list_ yang menghubungkan elemen terakhir kembali ke elemen pertama sehingga membentuk lintasan melingkar [[3]](https://repository.unikom.ac.id/35731/1/Bab%20VII%20-%20Circular%20Linked%20List.pdf).

### A. Multi Linked List<br/>

_Multi Linked List_ (atau _multilist_) adalah sekumpulan _linked list_ berbeda yang saling terhubung satu sama lain, di mana elemen di dalam suatu _list_ dapat menunjuk ke _list_ lain yang berdiri sendiri [[1]](https://www.geeksforgeeks.org/dsa/introduction-to-multi-linked-list/). Pola yang paling sering dipakai adalah hubungan satu ke banyak (_parent-child_), yaitu adanya **list induk** sebagai daftar utama dan **list anak** yang menempel pada masing-masing elemen induk. Contoh klasiknya adalah daftar pegawai sebagai list induk, lalu setiap pegawai memiliki list anak sendiri yang menyimpan daftar anaknya. Dengan susunan ini, tiap elemen induk bebas memiliki jumlah anak yang berbeda-beda, termasuk tidak memiliki anak sama sekali.

Pada header `multilist.h` di modul praktikum, struktur _Multi Linked List_ dibangun memakai dua pasang _struct_ dengan representasi pointer ganda (`next` dan `prev`):

- **`elemen_list_anak` dan `listanak`:** Struct `elemen_list_anak` menyimpan data anak (`info`) serta pointer `next` dan `prev` untuk bergerak maju maupun mundur di dalam list anak. Kumpulan elemen anak dibungkus oleh struct `listanak` yang menyimpan penunjuk `first` dan `last`.
- **`elemen_list_induk` dan `listinduk`:** Struct `elemen_list_induk` menyimpan data induk (`info`), satu variabel `listanak lanak` yang menyimpan list anak milik induk tersebut, serta pointer `next` dan `prev` untuk terhubung dengan induk lainnya. Keseluruhan list induk disimpan dalam struct `listinduk` dengan penunjuk `first` dan `last`, dan dianggap kosong ketika `first` bernilai `Nil`.

### B. Operasi Insert dan Delete<br/>

Pengelolaan data di dalam _Multi Linked List_ mencakup operasi penambahan (_insert_) dan penghapusan (_delete_) pada dua tingkatan, yaitu tingkat induk dan tingkat anak [[2]](https://ejournal.umbp.ac.id/index.php/lofian/article/view/183). Masing-masing tingkatan memiliki aturan kerja yang harus dijaga agar tautan pointer tetap rapi:

- **Insert Induk:** Cara menyisipkan elemen induk sama dengan penambahan elemen pada _doubly linked list_ biasa, baik di awal (`insertFirst`), di akhir (`insertLast`), maupun setelah elemen tertentu (`insertAfter`). Saat elemen induk baru dialokasikan, list anaknya (`lanak`) langsung diinisialisasi dalam keadaan kosong.
- **Insert Anak:** Sebelum menambahkan elemen anak, program harus menemukan elemen induknya terlebih dahulu (misalnya memakai `findElm`). Setelah alamat induk ditemukan, elemen anak baru bisa dimasukkan ke dalam `induk->lanak` lewat `insertFirstAnak`, `insertAfterAnak`, atau `insertLastAnak`.
- **Delete Anak:** Sama seperti proses penambahan anak, penghapusan anak juga diawali dengan mencari elemen induknya. Setelah itu, elemen anak dilepas dari `induk->lanak` melalui `delFirstAnak`, `delLastAnak`, `delAfterAnak`, atau `delPAnak`, lalu memorinya dikembalikan memakai `dealokasiAnak`.
- **Delete Induk dan `delAll`:** Ketika sebuah elemen induk dihapus (`delFirst`, `delLast`, `delAfter`, atau `delP`), seluruh elemen di dalam list anak milik induk tersebut wajib ikut dihapus dan didealokasi terlebih dahulu sebelum induknya dilepas dan didealokasi. Jika hanya induknya yang dihapus tanpa membersihkan list anaknya, alamat elemen anak tidak lagi bisa dijangkau sehingga menyebabkan kebocoran memori (_memory leak_). Prinsip yang sama berlaku pada prosedur `delAll` yang menghapus seluruh elemen induk beserta semua anaknya hingga list induk kembali kosong.

### C. Circular Linked List<br/>

_Circular Linked List_ adalah jenis _linked list_ di mana pointer `next` pada elemen terakhir tidak bernilai `Nil` (`NULL`), melainkan menunjuk kembali ke elemen pertama (`First`) sehingga tidak ada ujung akhir yang terputus [[3]](https://repository.unikom.ac.id/35731/1/Bab%20VII%20-%20Circular%20Linked%20List.pdf) [[4]](https://jakarta.telkomuniversity.ac.id/linked-list-single-double-dan-circular-linked-list/). Berdasarkan jumlah pointernya, _circular linked list_ terdiri dari _Circular Singly Linked List_ (hanya memakai pointer `next`) dan _Circular Doubly Linked List_ (memakai pointer `next` dan `prev`) [[4]](https://jakarta.telkomuniversity.ac.id/linked-list-single-double-dan-circular-linked-list/). Pada latihan kedua di modul ini, struktur yang dipakai adalah _Circular Singly Linked List_ untuk mengelola data mahasiswa secara dinamis [[5]](https://rcf-indonesia.org/jurnal/index.php/jsit/article/view/591).

Karena elemen terakhir selalu tersambung ke `First`, cara menelusuri (_traversal_) _circular linked list_ berbeda dengan _linked list_ biasa [[3]](https://repository.unikom.ac.id/35731/1/Bab%20VII%20-%20Circular%20Linked%20List.pdf). Penelusuran tidak boleh berhenti pada kondisi `P == Nil`, karena kondisi tersebut tidak akan pernah tercapai dan justru menyebabkan perulangan tanpa henti (_infinite loop_). Cara yang aman adalah memeriksa apakah `L.First != Nil` terlebih dahulu, lalu memakai perulangan `do-while` yang dimulai dari `P = L.First` dan berhenti ketika `P` kembali menunjuk ke `L.First`. Demikian juga saat `insertFirst`, `insertLast`, `deleteFirst`, atau `deleteLast`, program perlu mencari elemen terakhir (elemen yang `next`-nya menunjuk ke `L.First`) agar sambungan melingkar tetap terjaga dan tidak putus.

## Guided

### 1. Guided - Implementasi Multi Linked List (Menu Restoran)

#### [Header - mll.h]

```C++
#ifndef MLL_H
#define MLL_H

#include <iostream>
#include <string>

using namespace std;

struct DataMakanan
{
    string idMakanan;
    string namaMakanan;
    float harga;
};

struct KategoriMakanan
{
    string idKategori;
    string namaKategori;
};

typedef struct nodeParent *NodeParent;
typedef struct nodeChild *NodeChild;

struct nodeChild
{
    DataMakanan isidata;
    NodeChild next;
    NodeChild prev;
};

struct listAnak
{
    NodeChild first;
    NodeChild last;
};

struct nodeParent
{
    KategoriMakanan isidata;
    NodeParent next;
    NodeParent prev;
    listAnak L_Anak;
};

struct listInduk
{
    NodeParent first;
    NodeParent last;
};

// isEmpty & create list
bool isEmptyInduk(listInduk LInduk);
bool isEmptyAnak(listAnak LAnak);
void createListInduk(listInduk &LInduk);
void createListAnak(listAnak &LAnak);

// alokasi & dealokasi
NodeParent alokasiNodeParent(string idKategori, string namaKategori);
NodeChild alokasiNodeChild(string idMakanan, string namaMakanan, float harga);
void dealokasiNodeChild(NodeChild &nodeAnak);
void dealokasiNodeParent(NodeParent &nodeInduk);

// operasi pada parent
void insertFirstParent(listInduk &LInduk, NodeParent nodeBaruParent);
void insertLastParent(listInduk &LInduk, NodeParent nodeBaruParent);
void insertAfterParent(listInduk &LInduk, NodeParent nodeBaruParent, NodeParent nodePrevParent);
void deleteFirstParent(listInduk &LInduk);
void deleteLastParent(listInduk &LInduk);
void deleteAfterParent(listInduk &LInduk, NodeParent nodePrev);
void findParentByID(listInduk &LInduk, string IDCari);
void updateDataParentByID(listInduk &LInduk, string IDCari, string newNamaKategori);

// operasi pada child
void insertFirstChild(listAnak &LAnak, NodeChild nodeBaruChild);
void insertLastChild(listAnak &LAnak, NodeChild nodeBaruChild);
void insertAfterChild(listAnak &LAnak, NodeChild nodeBaruChild, NodeChild nodePrevChild);
void deleteFirstChild(listAnak &LAnak);
void deleteLastChild(listAnak &LAnak);
void deleteAfterChild(listAnak &LAnak, NodeChild nodePrev);
void findChildByID(listInduk &LInduk, string IDCari);
void updateDataChildByID(listInduk &LInduk, string IDCari, string newNamaMakanan, float newHarga);

// operasi print
void printStrukturMLL(listInduk &LInduk);
void printListInduk(listInduk &LInduk);
void printListAnak(listInduk &LInduk, NodeParent nodeInduk);

// operasi hapus list
void hapusListInduk(listInduk &LInduk);
void hapusListAnak(listAnak &LAnak);

#endif
```

Pada file header `mll.h` di bagian Guided ini, saya mempelajari contoh penerapan _Multi Linked List_ untuk mengelola daftar kategori makanan beserta menu di dalamnya. Data kategori disimpan di `KategoriMakanan` pada `nodeParent`, sedangkan daftar menu disimpan di `DataMakanan` pada `nodeChild`. Setiap `nodeParent` memiliki pointer `next`, `prev`, serta `listAnak L_Anak` yang menampung deretan `nodeChild`. Di bagian bawah header terdapat kumpulan prototipe fungsi lengkap untuk inisialisasi, alokasi/dealokasi, penambahan, penghapusan, pencarian, pembaruan data, cetak struktur, hingga penghapusan seluruh list induk dan anak.

#### [Implementasi - mll.cpp]

```C++
#include "mll.h"
#include <iostream>
#include <string>

using namespace std;

// isEmpty & create list
bool isEmptyInduk(listInduk LInduk)
{
    if (LInduk.first == NULL)
    {
        return true;
    }
    else
    {
        return false;
    }
}

bool isEmptyAnak(listAnak LAnak)
{
    if (LAnak.first == NULL)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void createListInduk(listInduk &LInduk)
{
    LInduk.first = LInduk.last = NULL;
}

void createListAnak(listAnak &LAnak)
{
    LAnak.first = LAnak.last = NULL;
}

// alokasi & dealokasi
NodeParent alokasiNodeParent(string idKategori, string namaKategori)
{
    NodeParent nodeBaruParent = new nodeParent;
    nodeBaruParent->isidata.idKategori = idKategori;
    nodeBaruParent->isidata.namaKategori = namaKategori;
    nodeBaruParent->next = NULL;
    nodeBaruParent->prev = NULL;
    createListAnak(nodeBaruParent->L_Anak);
    return nodeBaruParent;
}

NodeChild alokasiNodeChild(string idMakanan, string namaMakanan, float harga)
{
    NodeChild nodeBaruChild = new nodeChild;
    nodeBaruChild->isidata.idMakanan = idMakanan;
    nodeBaruChild->isidata.namaMakanan = namaMakanan;
    nodeBaruChild->isidata.harga = harga;
    nodeBaruChild->next = NULL;
    nodeBaruChild->prev = NULL;
    return nodeBaruChild;
}

void dealokasiNodeChild(NodeChild &nodeAnak)
{
    if (nodeAnak != NULL)
    {
        nodeAnak->next = nodeAnak->prev = NULL;
        delete nodeAnak;
        nodeAnak = NULL;
    }
}

void dealokasiNodeParent(NodeParent &nodeInduk)
{
    if (nodeInduk != NULL)
    {
        nodeInduk->next = nodeInduk->prev = NULL;
        delete nodeInduk;
        nodeInduk = NULL;
    }
}

// operasi pada parent
void insertFirstParent(listInduk &LInduk, NodeParent nodeBaruParent)
{
    if (isEmptyInduk(LInduk) == true)
    {
        LInduk.first = LInduk.last = nodeBaruParent;
    }
    else
    {
        nodeBaruParent->next = LInduk.first;
        LInduk.first->prev = nodeBaruParent;
        LInduk.first = nodeBaruParent;
    }
    cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam urutan pertama di list Induk!" << endl;
}

void insertLastParent(listInduk &LInduk, NodeParent nodeBaruParent)
{
    if (isEmptyInduk(LInduk) == true)
    {
        LInduk.first = LInduk.last = nodeBaruParent;
    }
    else
    {
        nodeBaruParent->prev = LInduk.last;
        LInduk.last->next = nodeBaruParent;
        LInduk.last = nodeBaruParent;
    }
    cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam urutan terakhir di list Induk!" << endl;
}

void insertAfterParent(listInduk &LInduk, NodeParent nodeBaruParent, NodeParent nodePrevParent)
{
    if (nodePrevParent == NULL)
    {
        cout << "Node Prev Parent tidak valid!" << endl;
    }
    else
    {
        if (nodePrevParent == LInduk.last)
        {
            insertLastParent(LInduk, nodeBaruParent);
            return;
        }
        else
        {
            nodeBaruParent->next = nodePrevParent->next;
            nodeBaruParent->prev = nodePrevParent;
            (nodePrevParent->next)->prev = nodeBaruParent;
            nodePrevParent->next = nodeBaruParent;
            cout << "Node parent " << nodeBaruParent->isidata.namaKategori << " berhasil ditambahkan kedalam list induk setelah node parent " << nodePrevParent->isidata.namaKategori << endl;
        }
    }
}

void deleteFirstParent(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeHapus = LInduk.first;
        if (LInduk.first == LInduk.last)
        { // KASUS KHUSUS 1 ELEMEN
            LInduk.first = NULL;
            LInduk.last = NULL;
        }
        else
        {
            LInduk.first = LInduk.first->next;
            LInduk.first->prev = NULL;
            nodeHapus->next = NULL;
        }
        if (nodeHapus->L_Anak.first != NULL)
        {
            hapusListAnak(nodeHapus->L_Anak);
        }
        dealokasiNodeParent(nodeHapus);
        cout << "Node pertama list induk berhasil dihapus beserta anak-anaknya!" << endl;
    }
}

void deleteLastParent(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeHapus = LInduk.last;
        if (LInduk.first == LInduk.last)
        {
            LInduk.first = NULL;
            LInduk.last = NULL;
        }
        else
        {
            LInduk.last = LInduk.last->prev;
            nodeHapus->prev = NULL;
            LInduk.last->next = NULL;
        }
        if (nodeHapus->L_Anak.first != NULL)
        {
            hapusListAnak(nodeHapus->L_Anak);
        }
        dealokasiNodeParent(nodeHapus);
        cout << "Node terakhir list induk berhasil dihapus beserta anak-anaknya!" << endl;
    }
}

void deleteAfterParent(listInduk &LInduk, NodeParent nodePrev)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        if (nodePrev != NULL && nodePrev->next != NULL)
        {
            NodeParent nodeHapus = nodePrev->next;
            nodePrev->next = nodeHapus->next;
            if (nodeHapus->next != NULL)
            {
                (nodeHapus->next)->prev = nodePrev;
            }
            else
            {
                LInduk.last = nodePrev;
            }
            nodeHapus->next = NULL;
            if (nodeHapus->L_Anak.first != NULL)
            {
                hapusListAnak(nodeHapus->L_Anak);
            }
            dealokasiNodeParent(nodeHapus);
            cout << "Node parent setelah node " << nodePrev->isidata.namaKategori << " berhasil dihapus beserta anak-anaknya!" << endl;
        }
        else
        {
            cout << "Node prev tidak valid!" << endl;
        }
    }
}

void findParentByID(listInduk &LInduk, string IDCari)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantu = LInduk.first;
        int index = 1;
        int ketemu = false;
        while (nodeBantu != NULL)
        {
            if (nodeBantu->isidata.idKategori == IDCari)
            {
                cout << "Data ID parent ditemukan pada list induk posisi ke-" << index << "!" << endl;
                cout << "ID : " << nodeBantu->isidata.idKategori << endl;
                cout << "Posisi dalam list induk : posisi ke-" << index << endl;
                cout << "Nama Kategori : " << nodeBantu->isidata.namaKategori << endl;
                ketemu = true;
                break;
            }
            else
            {
                nodeBantu = nodeBantu->next;
                index++;
            }
        }
        if (!ketemu)
        {
            cout << "Data ID parent tidak ditemukan didalam list induk!" << endl;
        }
    }
}

void updateDataParentByID(listInduk &LInduk, string IDCari, string newNamaKategori)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantu = LInduk.first;
        bool ketemu = false;
        while (nodeBantu != NULL)
        {
            if (nodeBantu->isidata.idKategori == IDCari)
            {
                // Proses Update
                nodeBantu->isidata.namaKategori = newNamaKategori;
                cout << "Update Parent Berhasil!" << endl;
                cout << "Node parent dengan ID " << IDCari << " berhasil diupdate menjadi : " << endl;
                cout << "Nama Kategori baru  : " << newNamaKategori << endl;
                ketemu = true;
                break;
            }
            else
            {
                nodeBantu = nodeBantu->next;
            }
        }
        if (!ketemu)
        {
            cout << "Parent dengan ID " << IDCari << " tidak ditemukan" << endl;
        }
    }
}

// operasi pada child
void insertFirstChild(listAnak &LAnak, NodeChild nodeBaruChild)
{
    if (isEmptyAnak(LAnak))
    {
        LAnak.first = LAnak.last = nodeBaruChild;
    }
    else
    {
        nodeBaruChild->next = LAnak.first;
        LAnak.first->prev = nodeBaruChild;
        LAnak.first = nodeBaruChild;
    }
    cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam urutan pertama di list Anak!" << endl;
}

void insertLastChild(listAnak &LAnak, NodeChild nodeBaruChild)
{
    if (isEmptyAnak(LAnak))
    {
        LAnak.first = LAnak.last = nodeBaruChild;
    }
    else
    {
        nodeBaruChild->prev = LAnak.last;
        LAnak.last->next = nodeBaruChild;
        LAnak.last = nodeBaruChild;
    }
    cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam urutan terakhir di list Anak!" << endl;
}

void insertAfterChild(listAnak &LAnak, NodeChild nodeBaruChild, NodeChild nodePrevChild)
{
    if (nodePrevChild == NULL)
    {
        cout << "Node Prev Parent tidak valid!" << endl;
    }
    else
    {
        if (nodePrevChild == LAnak.last)
        {
            insertLastChild(LAnak, nodeBaruChild);
            return;
        }
        else
        {
            nodeBaruChild->next = nodePrevChild->next;
            nodeBaruChild->prev = nodePrevChild;
            (nodePrevChild->next)->prev = nodeBaruChild;
            nodePrevChild->next = nodeBaruChild;
            cout << "Node child " << nodeBaruChild->isidata.namaMakanan << " berhasil ditambahkan kedalam list anak setelah node child " << nodePrevChild->isidata.namaMakanan << endl;
        }
    }
}

void deleteFirstChild(listAnak &LAnak)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List anak kosong!" << endl;
    }
    else
    {
        NodeChild nodeHapus = LAnak.first;
        if (LAnak.first == LAnak.last)
        { // KASUS KHUSUS 1 ELEMEN
            LAnak.first = NULL;
            LAnak.last = NULL;
        }
        else
        {
            LAnak.first = LAnak.first->next;
            LAnak.first->prev = NULL;
            nodeHapus->next = NULL;
        }
        dealokasiNodeChild(nodeHapus);
        cout << "Node pertama list anak berhasil dihapus!" << endl;
    }
}

void deleteLastChild(listAnak &LAnak)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List anak kosong!" << endl;
    }
    else
    {
        NodeChild nodeHapus = LAnak.last;
        if (LAnak.first == LAnak.last)
        {
            LAnak.first = NULL;
            LAnak.last = NULL;
        }
        else
        {
            LAnak.last = LAnak.last->prev;
            nodeHapus->prev = NULL;
            LAnak.last->next = NULL;
        }
        dealokasiNodeChild(nodeHapus);
        cout << "Node terakhir list anak berhasil dihapus!" << endl;
    }
}

void deleteAfterChild(listAnak &LAnak, NodeChild nodePrev)
{
    if (isEmptyAnak(LAnak) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        if (nodePrev != NULL && nodePrev->next != NULL)
        {
            NodeChild nodeHapus = nodePrev->next;
            nodePrev->next = nodeHapus->next;
            if (nodeHapus->next != NULL)
            {
                (nodeHapus->next)->prev = nodePrev;
            }
            else
            {
                LAnak.last = nodePrev;
            }
            nodeHapus->next = NULL;
            dealokasiNodeChild(nodeHapus);
            cout << "Node child setelah node " << nodePrev->isidata.namaMakanan << " berhasil dihapus!" << endl;
        }
        else
        {
            cout << "Node prev tidak valid!" << endl;
        }
    }
}

void findChildByID(listInduk &LInduk, string IDCari)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int indexParent = 1;
        int ketemu = false;
        while (nodeBantuParent != NULL)
        {
            NodeChild nodeBantuChild = nodeBantuParent->L_Anak.first;
            int indexChild = 1;
            while (nodeBantuChild != NULL)
            {
                if (nodeBantuChild->isidata.idMakanan == IDCari)
                {
                    cout << "Data ID child ditemukan pada list anak dari node parent " << nodeBantuParent->isidata.namaKategori << " pada posisi ke-" << indexChild << "!" << endl;
                    cout << "--- Data Child ---" << endl;
                    cout << "ID Child : " << nodeBantuChild->isidata.idMakanan << endl;
                    cout << "Posisi dalam list anak : posisi ke-" << indexChild << endl;
                    cout << "Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                    cout << "Harga : " << nodeBantuChild->isidata.harga << endl;
                    cout << "---------------------------" << endl;
                    cout << "--- Data Parent ---" << endl;
                    cout << "ID Parent : " << nodeBantuParent->isidata.idKategori << endl;
                    cout << "Posisi dalam list induk : posisi ke-" << indexParent << endl;
                    cout << "Nama kategori : " << nodeBantuParent->isidata.namaKategori << endl;
                    ketemu = true;
                    break;
                }
                else
                {
                    nodeBantuChild = nodeBantuChild->next;
                    indexChild++;
                }
            }
            if (ketemu)
            {
                break;
            }
            else
            {
                nodeBantuParent = nodeBantuParent->next;
                indexParent++;
            }
        }
        if (!ketemu)
        {
            cout << "Data ID child tidak ditemukan didalam list anak!" << endl;
        }
    }
}

void updateDataChildByID(listInduk &LInduk, string IDCari, string newNamaMakanan, float newHarga)
{
    if (isEmptyInduk(LInduk) == true)
    {
        cout << "List Induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        bool ketemu = false;
        // Loop Parent (karena child ada di dalam parent)
        while (nodeBantuParent != NULL)
        {
            NodeChild nodeBantuChild = nodeBantuParent->L_Anak.first;
            // Loop Child
            while (nodeBantuChild != NULL)
            {
                if (nodeBantuChild->isidata.idMakanan == IDCari)
                {
                    // Proses Update
                    nodeBantuChild->isidata.namaMakanan = newNamaMakanan;
                    nodeBantuChild->isidata.harga = newHarga;
                    cout << "Update Child Berhasil!" << endl;
                    cout << "Lokasi : Ada di dalam Parent " << nodeBantuParent->isidata.namaKategori << endl;
                    cout << "Node child dengan ID " << IDCari << " berhasil diupdate menjadi : " << endl;
                    cout << "Nama Makanan Baru  : " << newNamaMakanan << endl;
                    cout << "Harga Baru : " << newHarga << endl;
                    ketemu = true;
                    break; // Break loop child
                }
                else
                {
                    nodeBantuChild = nodeBantuChild->next;
                }
            }
            if (ketemu)
            {
                break; // Break loop parent jika sudah ketemu di dalam
            }
            else
            {
                nodeBantuParent = nodeBantuParent->next;
            }
        }
        if (!ketemu)
        {
            cout << "Child dengan ID " << IDCari << " tidak ditemukan di parent manapun." << endl;
        }
    }
}

// operasi print
void printStrukturMLL(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk))
    {
        cout << "List induk kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int indexParent = 1;
        while (nodeBantuParent != NULL)
        {
            cout << "=== Parent " << indexParent << " ===" << endl;
            cout << "ID Kategori : " << nodeBantuParent->isidata.idKategori << endl;
            cout << "Nama Kategori : " << nodeBantuParent->isidata.namaKategori << endl;

            // print list anak dari node parentnya
            NodeChild nodeBantuChild = nodeBantuParent->L_Anak.first;
            if (nodeBantuChild == NULL)
            {
                cout << "  (tidak ada child)" << endl;
            }
            else
            {
                int indexChild = 1;
                while (nodeBantuChild != NULL)
                {
                    cout << "  - Child " << indexChild << " :" << endl;
                    cout << "      ID Makanan : " << nodeBantuChild->isidata.idMakanan << endl;
                    cout << "      Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                    cout << "      Harga : " << nodeBantuChild->isidata.harga << endl;
                    nodeBantuChild = nodeBantuChild->next;
                    indexChild++;
                }
            }
            cout << "---------------------------" << endl;
            nodeBantuParent = nodeBantuParent->next;
            indexParent++;
        }
    }
}

void printListInduk(listInduk &LInduk)
{
    if (isEmptyInduk(LInduk))
    {
        cout << "List induk Kosong!" << endl;
    }
    else
    {
        NodeParent nodeBantuParent = LInduk.first;
        int index = 1;
        while (nodeBantuParent != NULL)
        {
            cout << "=== Parent " << index << " ===" << endl;
            cout << "ID Kategori : " << nodeBantuParent->isidata.idKategori << endl;
            cout << "Nama Kategori : " << nodeBantuParent->isidata.namaKategori << endl;
            cout << "---------------------------" << endl;
            nodeBantuParent = nodeBantuParent->next;
            index++;
        }
    }
}

void printListAnak(listInduk &LInduk, NodeParent nodeInduk)
{
    if (isEmptyInduk(LInduk) == true || nodeInduk == NULL)
    {
        cout << "List induk kosong atau node induk tidak valid!" << endl;
    }
    else
    {
        NodeChild nodeBantuChild = nodeInduk->L_Anak.first;
        if (nodeBantuChild == NULL)
        {
            cout << "node parent " << nodeInduk->isidata.namaKategori << " tidak memiliki list anak!" << endl;
        }
        else
        {
            cout << "=== List Anak Node Parent " << nodeInduk->isidata.namaKategori << " ===" << endl;
            int index = 1;
            while (nodeBantuChild != NULL)
            {
                cout << "Child " << index << " :" << endl;
                cout << "ID Makanan : " << nodeBantuChild->isidata.idMakanan << endl;
                cout << "Nama Makanan : " << nodeBantuChild->isidata.namaMakanan << endl;
                cout << "Harga : " << nodeBantuChild->isidata.harga << endl;
                cout << "---------------------------" << endl;
                nodeBantuChild = nodeBantuChild->next;
                index++;
            }
        }
    }
}

// operasi hapus list
void hapusListInduk(listInduk &LInduk)
{
    NodeParent nodeBantu = LInduk.first;
    while (nodeBantu != NULL)
    {
        NodeParent nodeHapus = nodeBantu;
        nodeBantu = nodeBantu->next;
        // panggil prosedur hapusListAnak() untuk menghapus child-child nya
        hapusListAnak(nodeHapus->L_Anak);
        dealokasiNodeParent(nodeHapus);
    }
    LInduk.first = LInduk.last = NULL;
}

void hapusListAnak(listAnak &LAnak)
{
    NodeChild nodeBantu = LAnak.first;
    while (nodeBantu != NULL)
    {
        NodeChild nodeHapus = nodeBantu;
        nodeBantu = nodeBantu->next;
        dealokasiNodeChild(nodeHapus);
    }
    LAnak.first = LAnak.last = NULL;
}
```

File `mll.cpp` menerapkan seluruh mekanisme _Multi Linked List_ dengan gaya penulisan yang mudah diikuti. Saat mengalokasikan `nodeParent`, fungsi `alokasiNodeParent` langsung memanggil `createListAnak(nodeBaruParent->L_Anak)` agar list anak siap dipakai. Pada bagian penghapusan induk (`deleteFirstParent`, `deleteLastParent`, `deleteAfterParent`, dan `hapusListInduk`), prosedur selalu memeriksa apakah induk punya anak lalu memanggil `hapusListAnak` sebelum mendealokasi induknya. Selain itu, operasi pencarian dan pembaruan anak (`findChildByID` dan `updateDataChildByID`) serta cetak menyeluruh (`printStrukturMLL`) bekerja dengan perulangan bersarang, yaitu menelusuri setiap elemen induk lalu memeriksa elemen anak di dalamnya satu per satu.

#### [Program Utama - main.cpp]

```C++
#include "mll.h"
#include <iostream>

using namespace std;

int main()
{
    // 1. Inisialisasi List
    listInduk L;
    createListInduk(L);
    cout << "=== MENU RESTORAN DIBUAT ===" << endl
         << endl;

    // 2. Membuat Data Parent (Kategori Makanan)
    // Kita simpan pointer-nya agar mudah memasukkan anak nanti
    NodeParent Kat1 = alokasiNodeParent("K01", "Makanan Berat");
    insertFirstParent(L, Kat1);

    NodeParent Kat2 = alokasiNodeParent("K02", "Minuman");
    insertAfterParent(L, Kat2, Kat1);

    NodeParent Kat3 = alokasiNodeParent("K03", "Dessert");
    insertLastParent(L, Kat3);

    cout << endl;

    // 3. Memasukkan Data Child (Menu Makanan) ke Kategori Tertentu

    // --> Isi Kategori Makanan Berat (K01)
    NodeChild Mkn1 = alokasiNodeChild("M01", "Nasi Goreng Spesial", 25000);
    insertFirstChild(Kat1->L_Anak, Mkn1);

    NodeChild Mkn2 = alokasiNodeChild("M02", "Ayam Bakar Madu", 30000);
    insertLastChild(Kat1->L_Anak, Mkn2);

    // --> Isi Kategori Minuman (K02)
    NodeChild Min1 = alokasiNodeChild("D01", "Es Teh Manis", 5000);
    insertLastChild(Kat2->L_Anak, Min1);

    NodeChild Min2 = alokasiNodeChild("D02", "Jus Alpukat", 15000);
    insertFirstChild(Kat2->L_Anak, Min2);

    // --> Isi Kategori Dessert (K03)
    NodeChild Des1 = alokasiNodeChild("S01", "Puding Coklat", 10000);
    insertLastChild(Kat3->L_Anak, Des1);
    cout << endl;

    cout << "=== TAMPILAN AWAL MENU ===" << endl;
    printStrukturMLL(L);
    cout << endl;

    // 4. Test Pencarian (Find)
    cout << "=== TEST PENCARIAN ===" << endl;
    findParentByID(L, "K02"); // Cari Kategori Minuman
    cout << "---------------------------" << endl;
    findChildByID(L, "M01"); // Cari Nasi Goreng
    cout << "---------------------------" << endl;
    findChildByID(L, "X99"); // Cari data ngawur (harus not found)
    cout << "---------------------------" << endl;
    cout << endl;

    // 5. Test Update Data
    cout << "=== TEST UPDATE ===" << endl;
    // Update Nama Kategori (Parent)
    // Mengubah "Dessert" menjadi "Makanan Penutup"
    updateDataParentByID(L, "K03", "Makanan Penutup");
    cout << "---------------------------" << endl;

    // Update Data Makanan (Child)
    // Mengubah "Nasi Goreng Spesial" jadi "Nasgor Gila", harga naik jadi 28000
    updateDataChildByID(L, "M01", "Nasgor Gila", 28000);
    cout << "---------------------------" << endl;

    cout << "\n=== SETELAH UPDATE ===" << endl;
    // Kita cek apakah data berubah
    printListInduk(L); // Cek nama kategori saja
    cout << endl;
    printListAnak(L, Kat1); // Cek list anak di kategori 1
    cout << endl;

    // 6. Test Penghapusan (Delete)
    cout << "=== TEST DELETE ===" << endl;

    // Hapus Child: Hapus Jus Alpukat (D02) dari Minuman
    cout << "> Menghapus Child D02..." << endl;
    deleteFirstChild(Kat2->L_Anak);

    // Hapus Parent: Hapus Kategori Dessert/Makanan Penutup (K03)
    // DeleteLastParent akan menghapus elemen terakhir (K03)
    cout << "> Menghapus Parent Terakhir (K03)..." << endl;
    deleteLastParent(L);

    cout << "\n=== TAMPILAN AKHIR MENU ===" << endl;
    printStrukturMLL(L);

    return 0;
}
// ambatron was here
```

Pada `main.cpp` bagian Guided ini, program menguji seluruh fungsi menu restoran secara berurutan tanpa masukan dari pengguna. Dimulai dari membuat list induk, memasukkan tiga kategori (`K01`, `K02`, `K03`), lalu mengisi menu anak ke masing-masing kategori lewat pointer `Kat1->L_Anak`, `Kat2->L_Anak`, dan `Kat3->L_Anak`. Setelah menampilkan struktur awal, program menguji pencarian kategori dan menu, pembaruan nama kategori serta harga makanan, penghapusan anak `D02` dan induk terakhir `K03` beserta anaknya, lalu mencetak hasil akhir menu.

## Unguided

### 1. Perhatikan program 46 multilist.h, buat multilist.cpp untuk implementasi semua fungsi pada multilist.h. Buat main.cpp untuk pemanggilan fungsi-fungsi tersebut.

#### [Header - multilist.h]

```C++
#ifndef MULTILIST_H_INCLUDED
#define MULTILIST_H_INCLUDED

#include <iostream>
using namespace std;

#define Nil NULL

typedef bool boolean;
typedef int infotypeanak;
typedef int infotypeinduk;
typedef struct elemen_list_induk *address;
typedef struct elemen_list_anak *address_anak;

struct elemen_list_anak {
    infotypeanak info;
    address_anak next;
    address_anak prev;
};

struct listanak {
    address_anak first;
    address_anak last;
};

struct elemen_list_induk {
    infotypeanak info;
    listanak lanak;
    address next;
    address prev;
};

struct listinduk {
    address first;
    address last;
};

boolean ListEmpty(listinduk L);
boolean ListEmptyAnak(listanak L);

void CreateList(listinduk &L);
void CreateListAnak(listanak &L);

address alokasi(infotypeinduk P);
address_anak alokasiAnak(infotypeanak P);
void dealokasi(address P);
void dealokasiAnak(address_anak P);

address findElm(listinduk L, infotypeinduk X);
address_anak findElm(listanak Lanak, infotypeanak X);
boolean fFindElm(listinduk L, address P);
boolean fFindElmanak(listanak Lanak, address_anak P);
address findBefore(listinduk L, address P);
address_anak findBeforeAnak(listanak Lanak, infotypeinduk X, address_anak P);

void insertFirst(listinduk &L, address P);
void insertAfter(listinduk &L, address P, address Prec);
void insertLast(listinduk &L, address P);

void insertFirstAnak(listanak &L, address_anak P);
void insertAfterAnak(listanak &L, address_anak P, address_anak Prec);
void insertLastAnak(listanak &L, address_anak P);

void delFirst(listinduk &L, address &P);
void delLast(listinduk &L, address &P);
void delAfter(listinduk &L, address &P, address Prec);
void delP(listinduk &L, infotypeinduk X);

void delFirstAnak(listanak &L, address_anak &P);
void delLastAnak(listanak &L, address_anak &P);
void delAfterAnak(listanak &L, address_anak &P, address_anak Prec);
void delPAnak(listanak &L, infotypeanak X);

void printInfo(listinduk L);
int nbList(listinduk L);
void printInfoAnak(listanak Lanak);
int nbListAnak(listanak Lanak);

void delAll(listinduk &L);

#endif
```

Pada file `multilist.h` untuk Unguided 1, saya menyalin seluruh struktur dan 33 prototipe fungsi dari program 46 pada modul dengan mempertahankan nama fungsi, tipe kembalian, dan urutan parameternya. Saya hanya menambahkan bagian yang memang diperlukan agar kode bisa dikompilasi di C++, yaitu `#include <iostream>`, `using namespace std;`, `typedef bool boolean;`, serta memperbaiki tipe parameter `list` pada `printInfo` dan `nbList` menjadi `listinduk`.

#### [Implementasi - multilist.cpp]

```C++
#include "multilist.h"

boolean ListEmpty(listinduk L) {
    if (L.first == Nil) {
        return true;
    } else {
        return false;
    }
}

boolean ListEmptyAnak(listanak L) {
    if (L.first == Nil) {
        return true;
    } else {
        return false;
    }
}

void CreateList(listinduk &L) {
    L.first = Nil;
    L.last = Nil;
}

void CreateListAnak(listanak &L) {
    L.first = Nil;
    L.last = Nil;
}

address alokasi(infotypeinduk P) {
    address Q = new elemen_list_induk;
    Q->info = P;
    Q->next = Nil;
    Q->prev = Nil;
    CreateListAnak(Q->lanak);
    return Q;
}

address_anak alokasiAnak(infotypeanak P) {
    address_anak Q = new elemen_list_anak;
    Q->info = P;
    Q->next = Nil;
    Q->prev = Nil;
    return Q;
}

void dealokasi(address P) {
    delete P;
}

void dealokasiAnak(address_anak P) {
    delete P;
}

address findElm(listinduk L, infotypeinduk X) {
    address P = L.first;
    while (P != Nil) {
        if (P->info == X) {
            return P;
        }
        P = P->next;
    }
    return Nil;
}

address_anak findElm(listanak Lanak, infotypeanak X) {
    address_anak P = Lanak.first;
    while (P != Nil) {
        if (P->info == X) {
            return P;
        }
        P = P->next;
    }
    return Nil;
}

boolean fFindElm(listinduk L, address P) {
    address Q = L.first;
    while (Q != Nil) {
        if (Q == P) {
            return true;
        }
        Q = Q->next;
    }
    return false;
}

boolean fFindElmanak(listanak Lanak, address_anak P) {
    address_anak Q = Lanak.first;
    while (Q != Nil) {
        if (Q == P) {
            return true;
        }
        Q = Q->next;
    }
    return false;
}

address findBefore(listinduk L, address P) {
    if (ListEmpty(L) || P == Nil || P == L.first) {
        return Nil;
    }
    address Q = L.first;
    while (Q != Nil && Q->next != P) {
        Q = Q->next;
    }
    return Q;
}

address_anak findBeforeAnak(listanak Lanak, infotypeinduk X, address_anak P) {
    if (ListEmptyAnak(Lanak) || P == Nil || P == Lanak.first) {
        return Nil;
    }
    address_anak Q = Lanak.first;
    while (Q != Nil && Q->next != Nil) {
        if (Q->next == P && P->info == X) {
            return Q;
        }
        Q = Q->next;
    }
    return Nil;
}

void insertFirst(listinduk &L, address P) {
    if (P == Nil) {
        return;
    }
    if (ListEmpty(L)) {
        L.first = P;
        L.last = P;
        P->next = Nil;
        P->prev = Nil;
    } else {
        P->next = L.first;
        P->prev = Nil;
        L.first->prev = P;
        L.first = P;
    }
}

void insertAfter(listinduk &L, address P, address Prec) {
    if (P == Nil || Prec == Nil) {
        return;
    }
    if (Prec == L.last) {
        insertLast(L, P);
    } else {
        P->next = Prec->next;
        P->prev = Prec;
        Prec->next->prev = P;
        Prec->next = P;
    }
}

void insertLast(listinduk &L, address P) {
    if (P == Nil) {
        return;
    }
    if (ListEmpty(L)) {
        L.first = P;
        L.last = P;
        P->next = Nil;
        P->prev = Nil;
    } else {
        P->prev = L.last;
        P->next = Nil;
        L.last->next = P;
        L.last = P;
    }
}

void insertFirstAnak(listanak &L, address_anak P) {
    if (P == Nil) {
        return;
    }
    if (ListEmptyAnak(L)) {
        L.first = P;
        L.last = P;
        P->next = Nil;
        P->prev = Nil;
    } else {
        P->next = L.first;
        P->prev = Nil;
        L.first->prev = P;
        L.first = P;
    }
}

void insertAfterAnak(listanak &L, address_anak P, address_anak Prec) {
    if (P == Nil || Prec == Nil) {
        return;
    }
    if (Prec == L.last) {
        insertLastAnak(L, P);
    } else {
        P->next = Prec->next;
        P->prev = Prec;
        Prec->next->prev = P;
        Prec->next = P;
    }
}

void insertLastAnak(listanak &L, address_anak P) {
    if (P == Nil) {
        return;
    }
    if (ListEmptyAnak(L)) {
        L.first = P;
        L.last = P;
        P->next = Nil;
        P->prev = Nil;
    } else {
        address_anak Q = L.first;
        while (Q->next != Nil) {
            Q = Q->next;
        }
        Q->next = P;
        P->prev = Q;
        P->next = Nil;
        L.last = P;
    }
}

void delFirst(listinduk &L, address &P) {
    P = Nil;
    if (!ListEmpty(L)) {
        P = L.first;
        if (L.first == L.last) {
            L.first = Nil;
            L.last = Nil;
        } else {
            L.first = L.first->next;
            L.first->prev = Nil;
            P->next = Nil;
        }
        address_anak anakHapus;
        while (!ListEmptyAnak(P->lanak)) {
            delFirstAnak(P->lanak, anakHapus);
            dealokasiAnak(anakHapus);
        }
    }
}

void delLast(listinduk &L, address &P) {
    P = Nil;
    if (!ListEmpty(L)) {
        P = L.last;
        if (L.first == L.last) {
            L.first = Nil;
            L.last = Nil;
        } else {
            L.last = L.last->prev;
            L.last->next = Nil;
            P->prev = Nil;
        }
        address_anak anakHapus;
        while (!ListEmptyAnak(P->lanak)) {
            delFirstAnak(P->lanak, anakHapus);
            dealokasiAnak(anakHapus);
        }
    }
}

void delAfter(listinduk &L, address &P, address Prec) {
    P = Nil;
    if (!ListEmpty(L) && Prec != Nil && Prec->next != Nil) {
        P = Prec->next;
        if (P == L.last) {
            L.last = Prec;
            Prec->next = Nil;
        } else {
            Prec->next = P->next;
            P->next->prev = Prec;
        }
        P->next = Nil;
        P->prev = Nil;
        address_anak anakHapus;
        while (!ListEmptyAnak(P->lanak)) {
            delFirstAnak(P->lanak, anakHapus);
            dealokasiAnak(anakHapus);
        }
    }
}

void delP(listinduk &L, infotypeinduk X) {
    address P = findElm(L, X);
    if (P != Nil) {
        if (P == L.first) {
            delFirst(L, P);
        } else if (P == L.last) {
            delLast(L, P);
        } else {
            address Prec = findBefore(L, P);
            delAfter(L, P, Prec);
        }
        dealokasi(P);
    }
}

void delFirstAnak(listanak &L, address_anak &P) {
    P = Nil;
    if (!ListEmptyAnak(L)) {
        P = L.first;
        if (L.first == L.last) {
            L.first = Nil;
            L.last = Nil;
        } else {
            L.first = L.first->next;
            L.first->prev = Nil;
            P->next = Nil;
        }
    }
}

void delLastAnak(listanak &L, address_anak &P) {
    P = Nil;
    if (!ListEmptyAnak(L)) {
        P = L.last;
        if (L.first == L.last) {
            L.first = Nil;
            L.last = Nil;
        } else {
            L.last = L.last->prev;
            L.last->next = Nil;
            P->prev = Nil;
        }
    }
}

void delAfterAnak(listanak &L, address_anak &P, address_anak Prec) {
    P = Nil;
    if (!ListEmptyAnak(L) && Prec != Nil && Prec->next != Nil) {
        P = Prec->next;
        if (P == L.last) {
            L.last = Prec;
            Prec->next = Nil;
        } else {
            Prec->next = P->next;
            P->next->prev = Prec;
        }
        P->next = Nil;
        P->prev = Nil;
    }
}

void delPAnak(listanak &L, infotypeanak X) {
    address_anak P = findElm(L, X);
    if (P != Nil) {
        if (P == L.first) {
            delFirstAnak(L, P);
        } else if (P == L.last) {
            delLastAnak(L, P);
        } else {
            address_anak Prec = findBeforeAnak(L, X, P);
            delAfterAnak(L, P, Prec);
        }
        dealokasiAnak(P);
    }
}

void printInfo(listinduk L) {
    if (ListEmpty(L)) {
        cout << "List induk kosong" << endl;
    } else {
        address P = L.first;
        while (P != Nil) {
            cout << "Induk " << P->info << " -> Anak (" << nbListAnak(P->lanak) << "): ";
            printInfoAnak(P->lanak);
            P = P->next;
        }
    }
}

int nbList(listinduk L) {
    int jumlah = 0;
    address P = L.first;
    while (P != Nil) {
        jumlah++;
        P = P->next;
    }
    return jumlah;
}

void printInfoAnak(listanak Lanak) {
    if (ListEmptyAnak(Lanak)) {
        cout << "(tidak ada anak)" << endl;
    } else {
        address_anak P = Lanak.first;
        while (P != Nil) {
            cout << P->info;
            if (P->next != Nil) {
                cout << ", ";
            }
            P = P->next;
        }
        cout << endl;
    }
}

int nbListAnak(listanak Lanak) {
    int jumlah = 0;
    address_anak P = Lanak.first;
    while (P != Nil) {
        jumlah++;
        P = P->next;
    }
    return jumlah;
}

void delAll(listinduk &L) {
    address P;
    while (!ListEmpty(L)) {
        delFirst(L, P);
        dealokasi(P);
    }
}
```

Di dalam `multilist.cpp`, saya mengimplementasikan seluruh 33 fungsi dengan perulangan `while` sederhana dan penanganan kondisi list kosong agar program tidak mengalami error pointer. Saat fungsi `alokasi` membuat elemen induk baru, `CreateListAnak(Q->lanak)` langsung dipanggil supaya list anaknya terinisialisasi kosong. Untuk `findElm` dan `insertLastAnak`, saya menuliskan logika sendiri menggunakan `while` serta tetap memperbarui `L.last` setelah penyisipan. Pada setiap prosedur penghapusan induk (`delFirst`, `delLast`, `delAfter`), saya menyertakan perulangan `delFirstAnak` dan `dealokasiAnak` untuk mengosongkan seluruh anak milik induk tersebut, sehingga `delP` maupun `delAll` otomatis membersihkan induk beserta seluruh anaknya sekaligus.

#### [Program Utama - main.cpp]

```C++
#include <iostream>
#include "multilist.h"

using namespace std;

int main() {
    listinduk L;
    CreateList(L);

    cout << "=== 1. Inisialisasi & Insert Induk/Anak ===" << endl;
    cout << "List induk kosong awal : ";
    if (ListEmpty(L)) {
        cout << "Ya" << endl;
    } else {
        cout << "Tidak" << endl;
    }

    address p1 = alokasi(1);
    address p2 = alokasi(2);
    address p3 = alokasi(3);
    CreateListAnak(p2->lanak);

    insertFirst(L, p1);
    insertLast(L, p3);
    insertAfter(L, p2, p1);

    address cariInduk1 = findElm(L, 1);
    if (cariInduk1 != Nil) {
        address_anak a11 = alokasiAnak(11);
        address_anak a12 = alokasiAnak(12);
        address_anak a13 = alokasiAnak(13);
        insertFirstAnak(cariInduk1->lanak, a11);
        insertLastAnak(cariInduk1->lanak, a13);
        insertAfterAnak(cariInduk1->lanak, a12, a11);
    }

    address cariInduk3 = findElm(L, 3);
    if (cariInduk3 != Nil) {
        insertLastAnak(cariInduk3->lanak, alokasiAnak(31));
        insertLastAnak(cariInduk3->lanak, alokasiAnak(32));
    }

    printInfo(L);
    cout << "Jumlah induk: " << nbList(L)
         << " | Jumlah anak induk 1: " << nbListAnak(cariInduk1->lanak)
         << " | Anak induk 2 kosong: ";
    if (ListEmptyAnak(p2->lanak)) {
        cout << "Ya" << endl;
    } else {
        cout << "Tidak" << endl;
    }

    cout << endl << "=== 2. Pencarian Induk & Anak ===" << endl;
    cout << "Isi anak induk 1 (printInfoAnak): ";
    printInfoAnak(cariInduk1->lanak);

    address cariInduk2 = findElm(L, 2);
    cout << "findElm induk 2 : ";
    if (cariInduk2 != Nil) {
        cout << "Ditemukan";
    } else {
        cout << "Tidak ada";
    }
    cout << " | fFindElm : ";
    if (fFindElm(L, cariInduk2)) {
        cout << "True" << endl;
    } else {
        cout << "False" << endl;
    }

    address sebelum3 = findBefore(L, cariInduk3);
    if (sebelum3 != Nil) {
        cout << "findBefore induk 3 : Induk " << sebelum3->info << endl;
    }

    address_anak cariAnak12 = findElm(cariInduk1->lanak, 12);
    cout << "findElm anak 12 di induk 1 : ";
    if (cariAnak12 != Nil) {
        cout << "Ditemukan";
    } else {
        cout << "Tidak ada";
    }
    cout << " | fFindElmanak : ";
    if (fFindElmanak(cariInduk1->lanak, cariAnak12)) {
        cout << "True" << endl;
    } else {
        cout << "False" << endl;
    }

    address_anak sebelum12 = findBeforeAnak(cariInduk1->lanak, 12, cariAnak12);
    if (sebelum12 != Nil) {
        cout << "findBeforeAnak sebelum 12 di induk 1 : Anak " << sebelum12->info << endl;
    }

    cout << endl << "=== 3. Delete Anak (Lewat Induk) ===" << endl;
    address_anak anakHapus;
    address targetInduk1 = findElm(L, 1);
    if (targetInduk1 != Nil) {
        address_anak precAnak = findElm(targetInduk1->lanak, 11);
        delAfterAnak(targetInduk1->lanak, anakHapus, precAnak);
        cout << "delAfterAnak (induk 1, setelah 11) : " << anakHapus->info << endl;
        dealokasiAnak(anakHapus);

        delFirstAnak(targetInduk1->lanak, anakHapus);
        cout << "delFirstAnak (induk 1) : " << anakHapus->info << endl;
        dealokasiAnak(anakHapus);

        delLastAnak(targetInduk1->lanak, anakHapus);
        cout << "delLastAnak (induk 1) : " << anakHapus->info << endl;
        dealokasiAnak(anakHapus);
    }

    address targetInduk3 = findElm(L, 3);
    if (targetInduk3 != Nil) {
        delPAnak(targetInduk3->lanak, 31);
        cout << "delPAnak (induk 3, nilai 31) selesai" << endl;
    }
    printInfo(L);

    cout << endl << "=== 4. Delete Induk (Beserta Anaknya) ===" << endl;
    insertLast(L, alokasi(4));
    insertLast(L, alokasi(5));
    address cariInduk4 = findElm(L, 4);
    if (cariInduk4 != Nil) {
        insertLastAnak(cariInduk4->lanak, alokasiAnak(41));
    }
    address cariInduk5 = findElm(L, 5);
    if (cariInduk5 != Nil) {
        insertLastAnak(cariInduk5->lanak, alokasiAnak(51));
        insertLastAnak(cariInduk5->lanak, alokasiAnak(52));
    }
    cout << "Tambah induk 4 (anak: 41) dan induk 5 (anak: 51, 52)" << endl;

    address indukHapus;
    delFirst(L, indukHapus);
    cout << "delFirst induk : " << indukHapus->info << endl;
    dealokasi(indukHapus);

    delAfter(L, indukHapus, findElm(L, 2));
    cout << "delAfter induk setelah 2 : " << indukHapus->info << " (beserta anaknya)" << endl;
    dealokasi(indukHapus);

    delLast(L, indukHapus);
    cout << "delLast induk : " << indukHapus->info << " (beserta anaknya)" << endl;
    dealokasi(indukHapus);

    delP(L, 4);
    cout << "delP induk 4 (beserta anaknya) selesai" << endl;
    printInfo(L);

    cout << endl << "=== 5. Delete Semua (delAll) ===" << endl;
    insertLast(L, alokasi(6));
    address cariInduk6 = findElm(L, 6);
    if (cariInduk6 != Nil) {
        insertLastAnak(cariInduk6->lanak, alokasiAnak(61));
    }
    delAll(L);
    printInfo(L);
    cout << "List induk kosong akhir : ";
    if (ListEmpty(L)) {
        cout << "Ya";
    } else {
        cout << "Tidak";
    }
    cout << " | Jumlah induk : " << nbList(L) << endl;

    return 0;
}
```

Pada `main.cpp` ini, saya membagi pengujian ke dalam lima tahap tanpa masukan pengguna agar seluruh 33 fungsi di `multilist.h` terpanggil minimal satu kali dan tampil ringkas. Tahap pertama membentuk struktur data seperti Gambar 13-1 pada modul, yaitu tiga induk (`1`, `2`, `3`) dengan jumlah anak masing-masing `3` (`11, 12, 13`), `0`, dan `2` (`31, 32`). Tahap kedua menguji seluruh fungsi pencarian induk dan anak. Tahap ketiga dan keempat menguji penghapusan anak lewat pencarian induk terlebih dahulu, lalu menghapus elemen induk beserta seluruh anaknya sekaligus. Tahap terakhir menguji `delAll` untuk mengosongkan seluruh list induk dan anak.

### Output Unguided 1 :

![Screenshot Output Unguided 1](https://github.com/Yudwitama-Ahlan/Praktikum-Struktur-Data/blob/main/08-12-2026/Unguided/Unguided-One/Output/Unguided-One.png?raw=true)

Dari hasil menjalankan `Unguided-One.exe`, pada tahap pertama terlihat list induk awalnya kosong (`Ya`), lalu terisi `Induk 1 -> Anak (3): 11, 12, 13`, `Induk 2 -> Anak (0): (tidak ada anak)`, dan `Induk 3 -> Anak (2): 31, 32` dengan `Jumlah induk: 3`, `Jumlah anak induk 1: 3`, dan `Anak induk 2 kosong: Ya`. Pada tahap kedua, seluruh fungsi pencarian menghasilkan nilai yang tepat, termasuk `findBefore induk 3` mengembalikan `Induk 2` dan `findBeforeAnak sebelum 12 di induk 1` mengembalikan `Anak 11`. Pada tahap ketiga, penghapusan anak lewat induk mengosongkan seluruh anak pada `Induk 1` (`12`, `11`, `13`) dan menyisakan anak `32` pada `Induk 3` setelah `delPAnak(31)`. Pada tahap keempat, setelah menambahkan `Induk 4` dan `Induk 5` beserta anaknya lalu menjalankan `delFirst` (`1`), `delAfter` setelah `2` (`3`), `delLast` (`5`), dan `delP` (`4`), hanya tersisa `Induk 2` yang tanpa anak. Terakhir, setelah menambah `Induk 6` beranak `61` dan memanggil `delAll`, program mencetak `List induk kosong` dengan `List induk kosong akhir : Ya` dan `Jumlah induk : 0`.

### 2. Buatlah ADT Multi Linked list sebagai berikut di dalam file "circularlist.h":

```
Type infotype : mahasiswa <
    Nama:string
    Nim:string
    Jenis_kelamin:char
    Ipk:float>
Type address : pointer to ElmList
Type ElmList <
    info : infotype
    next :address>
Type List <
    First : address>
```

Terdapat 11 fungsi/prosedur untuk ADT `circularlist`:

- `procedure CreateList( input/output L : List )`
- `function alokasi( x : infotype ) -> address`
- `procedure dealokasi( input/output P : address )`
- `procedure insertFirst( input/output L : List, input P : address )`
- `procedure insertAfter( input/output L : List, input Prec : address, P : address )`
- `procedure insertLast( input/output L : List, input P : address )`
- `procedure deleteFirst( input/output L : List, input/output P : address )`
- `procedure deleteAfter( input/output L : List, input Prec : address, input/output P : address )`
- `procedure deleteLast( input/output L : List, input/output P : address )`
- `function findElm( L : List, x : infotype ) -> address`
- `procedure printInfo( input L : List )`

Keterangan: fungsi `findElm` mencari elemen di dalam list `L` berdasarkan `nim`, mengembalikan elemen dengan `info.nim == x.nim` jika ditemukan dan mengembalikan `Nil` jika tidak ditemukan. Buatlah implementasi ADT pada file `"circularlist.cpp"`, lalu tambahkan fungsi `createData` dan uji hasil implementasi ADT pada file `"main.cpp"`.

#### [Header - circularlist.h]

```C++
#ifndef CIRCULARLIST_H_INCLUDED
#define CIRCULARLIST_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

#define Nil NULL

struct mahasiswa {
    string nama;
    string nim;
    char jenis_kelamin;
    float ipk;
};

typedef mahasiswa infotype;
typedef struct ElmList *address;

struct ElmList {
    infotype info;
    address next;
};

struct List {
    address First;
};

void createList(List &L);
address alokasi(infotype x);
void dealokasi(address &P);
void insertFirst(List &L, address P);
void insertAfter(List &L, address Prec, address P);
void insertLast(List &L, address P);
void deleteFirst(List &L, address &P);
void deleteAfter(List &L, address Prec, address &P);
void deleteLast(List &L, address &P);
address findElm(List L, infotype x);
void printInfo(List L);

#endif
```

Pada file `circularlist.h` untuk Unguided 2, saya menuliskan tipe `mahasiswa` sebagai `infotype` dengan empat atribut huruf kecil (`nama`, `nim`, `jenis_kelamin`, `ipk`) agar cocok dengan pemanggilan pada `createData` dan `main.cpp` di modul. Karena `ElmList` hanya memiliki `info` dan `next` serta `List` hanya memiliki `First`, struktur ini merupakan _Circular Singly Linked List_ tanpa pointer `prev`. Sebelas fungsi dan prosedur yang diminta soal dideklarasikan seluruhnya, dengan nama `createList` diawali huruf kecil agar sesuai dengan `main.cpp` dari modul.

#### [Implementasi - circularlist.cpp]

```C++
#include "circularlist.h"

void createList(List &L) {
    L.First = Nil;
}

address alokasi(infotype x) {
    address P = new ElmList;
    P->info = x;
    P->next = Nil;
    return P;
}

void dealokasi(address &P) {
    delete P;
    P = Nil;
}

void insertFirst(List &L, address P) {
    if (P == Nil) {
        return;
    }
    if (L.First == Nil) {
        L.First = P;
        P->next = L.First;
    } else {
        address Q = L.First;
        while (Q->next != L.First) {
            Q = Q->next;
        }
        P->next = L.First;
        Q->next = P;
        L.First = P;
    }
}

void insertAfter(List &L, address Prec, address P) {
    if (L.First == Nil || Prec == Nil || P == Nil) {
        return;
    }
    P->next = Prec->next;
    Prec->next = P;
}

void insertLast(List &L, address P) {
    if (P == Nil) {
        return;
    }
    if (L.First == Nil) {
        L.First = P;
        P->next = L.First;
    } else {
        address Q = L.First;
        while (Q->next != L.First) {
            Q = Q->next;
        }
        Q->next = P;
        P->next = L.First;
    }
}

void deleteFirst(List &L, address &P) {
    P = Nil;
    if (L.First != Nil) {
        P = L.First;
        if (L.First->next == L.First) {
            L.First = Nil;
            P->next = Nil;
        } else {
            address Q = L.First;
            while (Q->next != L.First) {
                Q = Q->next;
            }
            L.First = L.First->next;
            Q->next = L.First;
            P->next = Nil;
        }
    }
}

void deleteAfter(List &L, address Prec, address &P) {
    P = Nil;
    if (L.First != Nil && Prec != Nil) {
        P = Prec->next;
        if (P == Prec) {
            L.First = Nil;
            P->next = Nil;
        } else {
            if (P == L.First) {
                L.First = P->next;
            }
            Prec->next = P->next;
            P->next = Nil;
        }
    }
}

void deleteLast(List &L, address &P) {
    P = Nil;
    if (L.First != Nil) {
        if (L.First->next == L.First) {
            P = L.First;
            L.First = Nil;
            P->next = Nil;
        } else {
            address Q = L.First;
            while (Q->next->next != L.First) {
                Q = Q->next;
            }
            P = Q->next;
            Q->next = L.First;
            P->next = Nil;
        }
    }
}

address findElm(List L, infotype x) {
    if (L.First == Nil) {
        return Nil;
    }
    address P = L.First;
    do {
        if (P->info.nim == x.nim) {
            return P;
        }
        P = P->next;
    } while (P != L.First);
    return Nil;
}

void printInfo(List L) {
    if (L.First != Nil) {
        address P = L.First;
        do {
            cout << "Nama : " << P->info.nama << endl;
            cout << "NIM  : " << P->info.nim << endl;
            cout << "L/P  : " << P->info.jenis_kelamin << endl;
            cout << "IPK  : " << P->info.ipk << endl;
            cout << endl;
            P = P->next;
        } while (P != L.First);
    }
}
```

Di dalam `circularlist.cpp`, semua operasi menjaga agar elemen terakhir selalu menunjuk kembali ke `L.First`. Pada `insertFirst` dan `insertLast`, jika list masih kosong maka `P->next` diarahkan ke dirinya sendiri (`L.First`), sedangkan jika sudah berisi maka program mencari elemen terakhir memakai `while (Q->next != L.First)` untuk menyambungkan lingkaran. Pada `insertAfter`, `P` langsung disisipkan sesudah `Prec` sehingga jika `Prec` berada di posisi paling akhir pun `P->next` otomatis menunjuk ke `L.First`. Untuk `deleteFirst`, `deleteAfter`, dan `deleteLast`, saya menangani kondisi list kosong, satu elemen, dan banyak elemen agar pointer `L.First` tidak pernah rusak. Fungsi `findElm` dan `printInfo` menggunakan pengecekan `L.First != Nil` dan perulangan `do-while` hingga `P` kembali ke `L.First`.

#### [Program Utama - main.cpp]

```C++
#include <iostream>
#include "circularlist.h"

using namespace std;

address createData(string nama, string nim, char jenis_kelamin, float ipk)
{
    infotype x;
    address P;
    x.nama = nama;
    x.nim = nim;
    x.jenis_kelamin = jenis_kelamin;
    x.ipk = ipk;
    P = alokasi(x);
    return P;
}

int main()
{
    List L, A, B, L2;
    address P1 = Nil;
    address P2 = Nil;
    infotype x;
    createList(L);

    cout<<"coba insert first, last, dan after"<<endl;
    P1 = createData("Danu", "04", 'l', 4.0);
    insertFirst(L,P1);

    P1 = createData("Fahmi", "06", 'l',3.45);
    insertLast(L,P1);
    P1 = createData("Bobi", "02", 'l',3.71);
    insertFirst(L,P1);

    P1 = createData("Ali", "01", 'l', 3.3);
    insertFirst(L,P1);

    P1 = createData("Gita", "07", 'p', 3.75);
    insertLast(L,P1);

    x.nim = "07";
    P1 = findElm(L,x);
    P2 = createData("Cindi", "03", 'p', 3.5);
    insertAfter(L, P1, P2);

    x.nim = "02";
    P1 = findElm(L,x);
    P2 = createData("Hilmi", "08", 'p', 3.3);
    insertAfter(L, P1, P2);

    x.nim = "04";
    P1 = findElm(L,x);
    P2 = createData("Eli", "05", 'p', 3.4);
    insertAfter(L, P1, P2);
    printInfo(L);
    return 0;
}
```

Pada file `main.cpp` untuk Unguided 2, saya mengetik ulang fungsi `createData` dan `main` persis seperti Gambar 13-9 dan Gambar 13-10 di modul. Program memasukkan delapan data mahasiswa menggunakan kombinasi `insertFirst`, `insertLast`, `findElm`, dan `insertAfter`, lalu mencetak seluruh isi circular list lewat `printInfo(L)`.

### Output Unguided 2 :

![Screenshot Output Unguided 2](https://github.com/Yudwitama-Ahlan/Praktikum-Struktur-Data/blob/main/08-12-2026/Unguided/Unguided-Two/Output/Unguided-Two.png?raw=true)

Dari hasil menjalankan `Unguided-Two.exe`, program mencetak baris `coba insert first, last, dan after` diikuti delapan data mahasiswa dengan urutan `Ali` (NIM `01`, L/P `l`, IPK `3.3`), `Bobi` (NIM `02`, L/P `l`, IPK `3.71`), `Hilmi` (NIM `08`, L/P `p`, IPK `3.3`), `Danu` (NIM `04`, L/P `l`, IPK `4`), `Eli` (NIM `05`, L/P `p`, IPK `3.4`), `Fahmi` (NIM `06`, L/P `l`, IPK `3.45`), `Gita` (NIM `07`, L/P `p`, IPK `3.75`), dan `Cindi` (NIM `03`, L/P `p`, IPK `3.5`). Urutan ini sesuai persis dengan langkah kode di `main.cpp`, di mana setelah lima pemasukan awal membentuk urutan `Ali - Bobi - Danu - Fahmi - Gita`, `Cindi` disisipkan sesudah NIM `"07"` (`Gita`) sehingga berada di posisi paling akhir, `Hilmi` disisipkan sesudah NIM `"02"` (`Bobi`), dan `Eli` disisipkan sesudah NIM `"04"` (`Danu`). Penelusuran `printInfo` berhenti tepat setelah mencetak `Cindi` karena pointer `next` dari `Cindi` kembali menunjuk ke `L.First` (`Ali`).

## Kesimpulan

Dari praktikum Modul 13 ini, saya memahami cara mengelola data yang punya hubungan bertingkat lewat _Multi Linked List_ sekaligus memahami cara kerja lintasan melingkar pada _Circular Linked List_. Pada soal pertama, saya melihat langsung bahwa setiap operasi pada list anak harus selalu melalui pencarian elemen induknya terlebih dahulu, dan setiap penghapusan elemen induk wajib membersihkan seluruh list anaknya agar memori tidak bocor. Pada soal kedua, saya mempraktikkan _Circular Singly Linked List_ untuk menyimpan data mahasiswa, di mana menjaga pointer elemen terakhir agar tetap mengarah ke `First` serta memakai syarat berhenti `P != L.First` sangat menentukan agar proses penyisipan, pencarian, penghapusan, dan cetak data berjalan benar tanpa terjebak perulangan tak berujung.

## Referensi

[1] GeeksforGeeks. (2025). _"Introduction to Multi Linked List"_. Diakses melalui https://www.geeksforgeeks.org/dsa/introduction-to-multi-linked-list/.
<br>[2] Banjarnahor, Jaidup. (2022). _"Pemanfaatan Link List Untuk Mengatasi database Tidak Normal"_. LOFIAN: Jurnal Teknologi Informasi dan Komunikasi, 2(1), 16–23. Diakses melalui https://ejournal.umbp.ac.id/index.php/lofian/article/view/183.
<br>[3] Dharmayanti, Dian. (2011). _Circular Linked List_. Bandung: Universitas Komputer Indonesia. Diakses melalui https://repository.unikom.ac.id/35731/1/Bab%20VII%20-%20Circular%20Linked%20List.pdf.
<br>[4] Telkom University Jakarta. (2026). _"Linked List: Single, Double, dan Circular Linked List"_. Jakarta: Universitas Telkom Jakarta. Diakses melalui https://jakarta.telkomuniversity.ac.id/linked-list-single-double-dan-circular-linked-list/.
<br>[5] Mbejo, Maria Triani., Nopa, Ledi Alde., Putri, Jingga Saftina., & Risky, M. (2025). _"Analisis Struktur Data Linked List Dalam Pengolahan Data Mahasiswa"_. Jurnal Sains Informatika Terapan, 4(2), 441–444. Diakses melalui https://rcf-indonesia.org/jurnal/index.php/jsit/article/view/591.
