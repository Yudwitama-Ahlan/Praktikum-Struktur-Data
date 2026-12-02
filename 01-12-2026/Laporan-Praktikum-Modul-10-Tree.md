<h1 align="center">Laporan Praktikum Modul 10 - Tree (Bagian Pertama)</h1>
<p align="center">Yudwitama Ahlan Putra Hayuning Bawana - 109082530016</p>

## Dasar Teori

Berbeda dengan struktur data linier seperti _linked list_, _stack_, dan _queue_ yang menyusun data secara berurutan satu jalur, _tree_ merupakan struktur data non-linier yang menyusun data secara bertingkat atau bercabang layaknya pohon terbalik [[1]](http://repository.uinsu.ac.id/9717/2/Diktat%20Struktur%20Data.pdf). Pengolahan struktur data _tree_ sangat erat kaitannya dengan konsep fungsi rekursif, karena tiap cabang di dalam pohon sebenarnya juga membentuk sub-pohon yang polanya sama sehingga mudah ditelusuri dengan memanggil fungsi yang sama secara berulang [[3]](https://journal.stiestekom.ac.id/index.php/mifortekh/article/view/742). Dalam bahasa pemrograman C++, penerapan struktur data _tree_ dilakukan dengan memisahkan deklarasi _Abstract Data Type_ (ADT) pada file header (`.h`) dan isi logika fungsi pada file implementasi (`.cpp`) agar program lebih rapi, mudah dibaca, dan gampang diuji [[2]](https://press.umsida.ac.id/index.php/umsidapress/article/view/978-623-6833-67-4).

### A. Konsep Rekursif dan Terminologi Dasar Tree<br/>

Sebelum masuk ke pengelolaan pohon biner, ada beberapa konsep dasar mengenai fungsi rekursif dan istilah dalam _tree_ yang perlu dipahami terlebih dahulu:

#### 1. Konsep Fungsi Rekursif

Fungsi rekursif adalah subprogram yang memanggil dirinya sendiri selama suatu syarat masih terpenuhi [[2]](https://press.umsida.ac.id/index.php/umsidapress/article/view/978-623-6833-67-4). Agar pemanggilan tidak berjalan terus-menerus tanpa henti, setiap fungsi rekursif wajib memiliki dua bagian utama, yaitu kondisi berhenti (_base case_ atau kondisi khusus) dan bagian pemanggilan diri sendiri dengan nilai parameter yang makin mendekati kondisi berhenti tersebut. Kelebihan cara rekursif adalah penulisan kode menjadi jauh lebih singkat dan mudah dipahami untuk masalah yang berpola, seperti menghitung pangkat atau menelusuri cabang _tree_. Namun, kekurangannya adalah penggunaan memori dan waktu proses yang lebih besar dibandingkan perulangan biasa karena sistem harus menyimpan jejak setiap pemanggilan fungsi (_activation record_) di dalam tumpukan memori [[3]](https://journal.stiestekom.ac.id/index.php/mifortekh/article/view/742).

#### 2. Pengertian dan Karakteristik Tree

Secara sederhana, _tree_ dapat dibayangkan sebagai kumpulan simpul (_node_) yang saling terhubung tanpa membentuk jalur melingkar (sirkuit) [[1]](http://repository.uinsu.ac.id/9717/2/Diktat%20Struktur%20Data.pdf). Suatu struktur data _tree_ memiliki tiga ciri utama:

- Jika belum berisi satu simpul pun, maka disebut _empty tree_ (pohon kosong).
- Hanya ada satu simpul paling atas yang tidak memiliki pendahulu, dan simpul ini disebut akar (_root_).
- Setiap simpul lain di bawah akar pasti hanya memiliki tepat satu simpul pendahulu (_parent_).

#### 3. Terminologi pada Struktur Data Tree

Dalam membaca dan mengelola _tree_, terdapat beberapa istilah umum yang sering dipakai [[1]](http://repository.uinsu.ac.id/9717/2/Diktat%20Struktur%20Data.pdf):

- **Parent dan Child:** Simpul yang berada satu tingkat di atas disebut orang tua (_parent_), sedangkan simpul di bawahnya yang terhubung langsung disebut anak (_child_).
- **Sibling:** Simpul-simpul yang memiliki orang tua (_parent_) yang sama.
- **Path (Lintasan):** Urutan simpul yang dilewati dari satu simpul menuju simpul lainnya.
- **Degree (Derajat):** Jumlah anak yang dimiliki oleh sebuah simpul. Derajat terbesar dari seluruh simpul menentukan derajat dari pohon itu sendiri.
- **Leaf (Daun) dan Internal Node:** Simpul yang tidak punya anak (berderajat nol) disebut daun (_leaf_), sedangkan simpul yang masih memiliki anak disebut simpul dalam (_internal node_).
- **Height / Depth (Tinggi atau Kedalaman):** Jumlah maksimum simpul yang dilalui pada cabang terpanjang di dalam sebuah _tree_.

### B. Binary Search Tree (BST) dan Metode Traversal<br/>

Pada praktikum modul ini, pembahasan difokuskan pada salah satu jenis _tree_ yang paling sering dipakai untuk pencarian data, yaitu _Binary Search Tree_ (BST) [[4]](https://ejournal.ust.ac.id/KAKIFIKOM/article/view/1794):

#### 1. Binary Tree dan Aturan Binary Search Tree (BST)

_Binary Tree_ (pohon biner) adalah _tree_ yang setiap simpulnya hanya boleh memiliki paling banyak dua anak, yaitu anak kiri (_left child_) dan anak kanan (_right child_) [[5]](https://socs.binus.ac.id/2017/05/10/implementasi-insert-pada-binary-search-tree-dengan-single-dan-double-pointer/). _Binary Tree_ memiliki beberapa variasi, seperti _Complete Binary Tree_, _Extended Binary Tree_, _AVL Tree_, _Heap Tree_, serta _Binary Search Tree_ (BST). Khusus pada BST, penyimpanan data mengikuti aturan urutan yang jelas, yaitu semua nilai pada anak kiri (_left subtree_) harus lebih kecil daripada nilai _parent_-nya, sedangkan semua nilai pada anak kanan (_right subtree_) harus lebih besar daripada nilai _parent_-nya [[4]](https://ejournal.ust.ac.id/KAKIFIKOM/article/view/1794).

#### 2. Operasi Dasar pada Binary Search Tree

Agar data di dalam BST bisa dikelola dengan baik, terdapat beberapa operasi dasar yang sering digunakan [[5]](https://socs.binus.ac.id/2017/05/10/implementasi-insert-pada-binary-search-tree-dengan-single-dan-double-pointer/):

- **Insert:** Menambahkan simpul baru mulai dari _root_. Jika data lebih kecil maka diarahkan ke cabang kiri, dan jika lebih besar diarahkan ke cabang kanan sampai menemukan posisi kosong.
- **Search:** Mencari nilai tertentu mulai dari _root_ dengan membandingkan nilai yang dicari ke kiri atau ke kanan hingga ketemu atau mencapai `NULL` [[4]](https://ejournal.ust.ac.id/KAKIFIKOM/article/view/1794).
- **Delete:** Menghapus simpul dengan memperhatikan tiga kondisi, yaitu jika simpul berupa _leaf_ (langsung dihapus), memiliki satu anak (anak langsung menggantikan posisi _parent_), atau memiliki dua anak (digantikan oleh nilai pengganti dari cabang kiri atau kanan agar aturan BST tetap terjaga).
- **Most-Left dan Most-Right:** _Most-left_ adalah simpul paling kiri yang menyimpan nilai paling kecil dalam BST, sedangkan _most-right_ adalah simpul paling kanan yang menyimpan nilai paling besar.

#### 3. Traversal pada Binary Tree

_Traversal_ adalah proses mengunjungi seluruh simpul yang ada di dalam _binary tree_ satu per satu secara teratur menggunakan cara rekursif [[3]](https://journal.stiestekom.ac.id/index.php/mifortekh/article/view/742). Ada tiga cara penelusuran utama:

- **Pre-Order (Root, Left, Right):** Mengunjungi simpul saat ini (_root_) terlebih dahulu, lalu menelusuri cabang kiri, kemudian cabang kanan.
- **In-Order (Left, Root, Right):** Menelusuri cabang kiri terlebih dahulu, lalu mengunjungi _root_, kemudian cabang kanan. Khusus pada BST, hasil cetak _in-order_ akan otomatis terurut dari nilai terkecil sampai terbesar.
- **Post-Order (Left, Right, Root):** Menelusuri cabang kiri lebih dulu, dilanjutkan ke cabang kanan, dan mengunjungi _root_ paling terakhir.

## Guided

### 1. Guided Pertama - Implementasi Fungsi Rekursif (Pangkat 2)

#### [Header - rekursif.h]

```C++
#ifndef REKRUSIF_H
#define REKRUSIF_H

int pangkat_2(int x);

#endif
```

Pada file header `rekursif.h` di bagian Guided Pertama ini, saya menuliskan deklarasi satu prototipe fungsi yaitu `int pangkat_2(int x)` yang dibungkus dengan _include guard_ agar file tidak terbaca ganda saat proses kompilasi. Fungsi ini menerima satu parameter bilangan bulat `x` sebagai nilai pangkat dan mengembalikan hasil perhitungan 2 pangkat `x`.

#### [Implementasi - rekursif.cpp]

```C++
#include "rekursif.h"

int pangkat_2(int x)
{
    if (x == 0)
    {
        return 1; // Basis: 2^0 = 1
    }
    else
    {
        return 2 * pangkat_2(x - 1); // Rekurens: 2^x = 2 * 2^(x-1)
    }
}
```

File `rekursif.cpp` berisi penerapan langsung dari contoh fungsi rekursif pada modul. Bagian `if (x == 0)` berperan sebagai kondisi berhenti (_base case_) yang langsung mengembalikan angka `1` karena dua pangkat nol bernilai satu. Selama nilai `x` masih lebih besar dari nol, fungsi akan masuk ke bagian `else` lalu mengalikan angka `2` dengan hasil pemanggilan dirinya sendiri yaitu `pangkat_2(x - 1)` hingga akhirnya menyentuh angka `0`.

#### [Program Utama - main.cpp]

```C++
#include <iostream>
#include "rekursif.h"

using namespace std;

int main()
{
    int x;

    cout << "Menghitung pangkat 2 secara rekursif" << endl;
    cout << "Masukkan nilai x: ";
    cin >> x;

    if (x < 0)
    {
        cout << "Nilai x harus lebih besar atau sama dengan 0" << endl;
    }
    else
    {
        cout << "2^" << x << " = " << pangkat_2(x) << endl;
    }

    return 0;
}
```

Pada file `main.cpp` untuk Guided Pertama, program meminta pengguna memasukkan nilai bilangan bulat `x`. Sebelum memanggil fungsi rekursif, program memeriksa terlebih dahulu apakah `x < 0` agar tidak terjadi pemanggilan rekursif yang terus berjalan tanpa menyentuh kondisi berhenti `x == 0`. Jika nilai `x` bernilai nol atau positif, program memanggil `pangkat_2(x)` dan menampilkan hasilnya ke layar.

### 2. Guided Kedua - Implementasi Binary Search Tree (BST)

#### [Header - bst.h]

```C++
#ifndef BST_H
#define BST_H
#define Nil NULL

#include <iostream>
using namespace std;

typedef struct BST *node;

struct BST {
    int angka;
    node left, right;
};

typedef node BinTree;

bool isEmpty(BinTree tree);
void createTree(BinTree &tree);
node alokasi(int angka);
void dealokasi(node nodeHapus);

void insertNode(BinTree &tree, node nodeBaru);
void searchByData(BinTree tree, int angka);
void preOrder(BinTree tree);
void inOrder(BinTree tree);
void postOrder(BinTree tree);

bool deleteNode(BinTree &tree, int angka);
node mostRight(BinTree tree);
node mostLeft(BinTree tree);
void deleteTree(BinTree &tree);
int size(BinTree tree);
int height(BinTree tree);

#endif
```

Pada file header `bst.h` bagian Guided Kedua ini, dibentuk struktur ADT untuk _Binary Search Tree_ menggunakan pointer. Konstanta `Nil` didefinisikan sebagai `NULL`, tipe `node` adalah pointer ke struct `BST`, dan `BinTree` merupakan alias dari `node` untuk merepresentasikan akar pohon. Di dalam struct `BST` terdapat variabel `angka` sebagai data serta dua pointer yaitu `left` dan `right` untuk menunjuk anak kiri dan anak kanan. Bagian bawahnya berisi prototipe seluruh operasi dasar BST mulai dari inisialisasi, manajemen memori, tambah data, cari data, penelusuran, hapus simpul, pencarian nilai paling kiri dan paling kanan, hingga menghitung jumlah simpul dan tinggi pohon.

#### [Implementasi - bst.cpp]

```C++
#include "bst.h"
#include <iostream>

using namespace std;
// NOTE : parameter tree disini maksudnya merujuk ke node; baik itu node root atau node lain dari tree

bool isEmpty(BinTree tree)
{
    if (tree == Nil)
    {
        return true;
    }
    else
    {
        return false;
    }
}

void createTree(BinTree &tree)
{
    tree = Nil;
}

node alokasi(int angkaInput)
{
    node nodeBaru = new BST;
    nodeBaru->angka = angkaInput;
    nodeBaru->left = Nil;
    nodeBaru->right = Nil;
    return nodeBaru;
}

void dealokasi(node nodeHapus)
{
    delete nodeHapus;
}

void insertNode(BinTree &tree, node nodeBaru)
{
    if (tree == Nil)
    {
        tree = nodeBaru;
        cout << "Node " << nodeBaru->angka << " berhasil ditambahkan ke dalam tree!" << endl;
        return;
    }
    else if (nodeBaru->angka < tree->angka)
    {
        insertNode(tree->left, nodeBaru);
    }
    else if (nodeBaru->angka > tree->angka)
    {
        insertNode(tree->right, nodeBaru);
    }
}

void searchByData(BinTree tree, int angkaCari)
{
    if (isEmpty(tree) == true)
    {
        cout << "Tree kosong!" << endl;
    }
    else
    {
        node nodeBantu = tree;
        node parent = Nil;
        bool ketemu = false;
        while (nodeBantu != Nil)
        {
            if (angkaCari < nodeBantu->angka)
            {
                parent = nodeBantu;
                nodeBantu = nodeBantu->left;
            }
            else if (angkaCari > nodeBantu->angka)
            {
                parent = nodeBantu;
                nodeBantu = nodeBantu->right;
            }
            else if (angkaCari == nodeBantu->angka)
            {
                ketemu = true;
                break;
            }
        }
        if (ketemu == false)
        {
            cout << "Data tidak ditemukan" << endl;
        }
        else if (ketemu == true)
        {
            cout << "Data ditemukan didalam tree!" << endl;
            cout << "Data Angka : " << nodeBantu->angka << endl;

            // menampilkan parentnya & pengecekan sibling
            node sibling = Nil;
            if (parent != Nil)
            {
                cout << "Parent : " << parent->angka << endl;
                if (parent->left == nodeBantu)
                {
                    sibling = parent->right;
                }
                else if (parent->right == nodeBantu)
                {
                    sibling = parent->left;
                }
            }
            else
            {
                cout << "Parent : - (node root)" << endl;
            }

            // menampilkan siblingnya
            if (sibling != Nil)
            {
                cout << "Sibling : " << sibling->angka << endl;
            }
            else
            {
                cout << "Sibling : - " << endl;
            }

            // menampilkan childnya
            if (nodeBantu->left != Nil)
            {
                cout << "Child kiri : " << nodeBantu->left->angka << endl;
            }
            else if (nodeBantu->left == Nil)
            {
                cout << "Child kiri : -" << endl;
            }
            if (nodeBantu->right != Nil)
            {
                cout << "Child kanan : " << nodeBantu->right->angka << endl;
            }
            else if (nodeBantu->right == Nil)
            {
                cout << "Child kanan : -" << endl;
            }
        }
    }
}

void preOrder(BinTree tree)
{ // tengah - kiri - kanan atau root - child kiri - child kanan
    if (tree == Nil)
    {
        return;
    }
    cout << tree->angka << " - ";
    preOrder(tree->left);
    preOrder(tree->right);
}

void inOrder(BinTree tree)
{ // kiri - tengah - kanan atau child kiri - root - child kanan
    if (tree == Nil)
    {
        return;
    }
    inOrder(tree->left);
    cout << tree->angka << " - ";
    inOrder(tree->right);
}

void postOrder(BinTree tree)
{ // kiri - kanan - tengah atau child kiri - child kanan - root
    if (tree == Nil)
    {
        return;
    }
    postOrder(tree->left);
    postOrder(tree->right);
    cout << tree->angka << " - ";
}

bool deleteNode(BinTree &tree, int angka)
{
    if (tree == Nil)
    {
        return false; // data tidak ditemukan di subtree ini
    }
    else
    {
        if (angka < tree->angka)
        {
            return deleteNode(tree->left, angka);
        }
        else if (angka > tree->angka)
        {
            return deleteNode(tree->right, angka);
        }
        else
        {
            // jika node yang mau dihapus ditemukan
            // Case 1 : node yang mau dihapus adalah leaf
            if (tree->left == Nil && tree->right == Nil)
            {
                node tmp = tree;
                tree = Nil;
                dealokasi(tmp);
            }
            // Case 2 : node yang mau dihapus hanya punya right child
            else if (tree->left == Nil)
            {
                node tmp = tree;
                tree = tree->right;
                dealokasi(tmp);
            }
            // Case 3 : node yang mau dihapus hanya punya left child
            else if (tree->right == Nil)
            {
                node tmp = tree;
                tree = tree->left;
                dealokasi(tmp);
            }
            // Case 4 : jika node yang mau dihapus punya dua child, maka ambil mostleft dari subtree kanan untuk menggantikan node yang mau dihapus
            else
            {
                // mostleft dari subtree kanan = node successor (node penerus)
                node successor = mostLeft(tree->right);
                // salin data successor ke node saat ini
                tree->angka = successor->angka;
                // hapus successor pada subtree kanan
                return deleteNode(tree->right, successor->angka);
            }
            return true; // berhasil dihapus
        }
    }
}

node mostRight(BinTree tree)
{
    while (tree->right != Nil)
    {
        tree = tree->right;
    }
    return tree;
}

node mostLeft(BinTree tree)
{
    while (tree->left != Nil)
    {
        tree = tree->left;
    }
    return tree;
}

void deleteTree(BinTree &tree)
{
    if (tree == Nil)
    {
        return;
    }
    else
    {
        deleteTree(tree->left);
        deleteTree(tree->right);
        dealokasi(tree);
        tree = Nil;
    }
}

int size(BinTree tree)
{ // mengembalikan jumlah semua node
    if (isEmpty(tree) == true)
    {
        return 0;
    }
    else
    {
        return 1 + size(tree->left) + size(tree->right);
    }
    cout << endl;
}

int height(BinTree tree)
{ // mengembalikan jumlah level tree
    if (isEmpty(tree) == true)
    {
        return -1; // tree kosong jika height = -1
    }
    else
    {
        int hl = height(tree->left);
        int hr = height(tree->right);
        int maxHeight;
        if (hl > hr)
        {
            maxHeight = hl;
        }
        else
        {
            maxHeight = hr;
        }
        return 1 + maxHeight;
    }
    cout << endl;
}
```

File `bst.cpp` mengimplementasikan seluruh mekanisme kerja _Binary Search Tree_. Fungsi `insertNode` bekerja secara rekursif dengan membandingkan nilai simpul baru terhadap simpul saat ini, lalu menempatkannya ke `tree->left` jika lebih kecil atau `tree->right` jika lebih besar. Fungsi `searchByData` menggunakan perulangan `while` sambil menyimpan pointer `parent` agar saat data ketemu, program dapat menampilkan informasi lengkap berupa _parent_, _sibling_, _child_ kiri, dan _child_ kanan. Untuk penghapusan data pada `deleteNode`, penanganan dibagi menjadi empat kondisi termasuk kondisi dua anak yang mengambil nilai paling kiri dari cabang kanan (_successor_) memakai fungsi `mostLeft`. Sementara itu, fungsi `preOrder`, `inOrder`, `postOrder`, `deleteTree`, `size`, dan `height` semuanya memanfaatkan rekursi untuk menelusuri seluruh cabang pohon.

#### [Program Utama - main.cpp]

```C++
#include <iostream>
#include "bst.h"

using namespace std;

int main()
{
    BinTree tree;
    createTree(tree);

    int pilih, angka;

    do
    {
        cout << "========= MENU BST =========" << endl;
        cout << "1. Insert Node" << endl;
        cout << "2. Delete Node" << endl;
        cout << "3. Search Data" << endl;
        cout << "4. Tampilkan PreOrder" << endl;
        cout << "5. Tampilkan InOrder" << endl;
        cout << "6. Tampilkan PostOrder" << endl;
        cout << "7. Size Tree (jumlah node)" << endl;
        cout << "8. Height Tree (tinggi level)" << endl;
        cout << "9. Tampilkan mostright" << endl;
        cout << "10. Tampilkan mostleft" << endl;
        cout << "11. Delete Seluruh Tree" << endl;
        cout << "0. Keluar" << endl;
        cout << "pilihan anda : ";
        cin >> pilih;
        cout << endl;

        switch (pilih)
        {
        case 1:
            cout << "Masukkan angka: ";
            cin >> angka;
            insertNode(tree, alokasi(angka));
            cout << endl;
            break;

        case 2:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "Masukkan angka yang ingin dihapus: ";
                cin >> angka;
                if (deleteNode(tree, angka))
                {
                    cout << "Data " << angka << " berhasil dihapus!" << endl;
                }
                else
                {
                    cout << "Data " << angka << " tidak ditemukan!" << endl;
                }
            }
            cout << endl;
            break;

        case 3:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "Masukkan angka yang ingin dicari: ";
                cin >> angka;
                searchByData(tree, angka);
            }
            cout << endl;
            break;

        case 4:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "PreOrder : ";
                preOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 5:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "InOrder : ";
                inOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 6:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                cout << "PostOrder : ";
                postOrder(tree);
                cout << endl;
            }
            cout << endl;
            break;

        case 7:
            cout << "Size Tree = " << size(tree) << endl;
            cout << endl;
            break;

        case 8:
            cout << "Height Tree = " << height(tree) << endl;
            cout << endl;
            break;

        case 9:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
                cout << endl;
            }
            else
            {
                cout << "Mostright : " << mostRight(tree)->angka << endl;
                cout << endl;
            }
            break;

        case 10:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
                cout << endl;
            }
            else
            {
                cout << "Mostleft : " << mostLeft(tree)->angka << endl;
                cout << endl;
            }
            break;

        case 11:
            if (isEmpty(tree) == true)
            {
                cout << "Tree kosong!" << endl;
            }
            else
            {
                deleteTree(tree);
                cout << "Seluruh tree berhasil dihapus!" << endl;
            }
            cout << endl;
            break;

        case 0:
            cout << "Keluar dari program..." << endl;
            break;

        default:
            cout << "Pilihan tidak valid!" << endl;
            break;
        }

    } while (pilih != 0);

    return 0;
}
```

Pada `main.cpp` bagian Guided Kedua, seluruh operasi BST dijalankan lewat menu interaktif berbasis perulangan `do-while` dan `switch-case`. Pengguna dapat memilih sendiri operasi mana yang ingin dicoba mulai dari menambah angka, menghapus angka tertentu, mencari data, mencetak urutan _pre-order_, _in-order_, dan _post-order_, melihat ukuran dan tinggi pohon, hingga menghapus seluruh isi pohon. Program akan terus menampilkan menu sampai pengguna memasukkan angka `0`.

## Unguided

### 1. Buatlah ADT Binary Search Tree menggunakan Linked list sebagai berikut di dalam file "bstree.h":

```
Type infotype: integer
Type address : pointer to Node
Type Node: <
    info : infotype
    left, right : address
>
function alokasi( x : infotype ) -> address
procedure insertNode( input/output root : address, input x : infotype )
function findNode( x : infotype, root : address ) -> address
procedure printInorder( input root : address )
```

Buatlah implementasi ADT Binary Search Tree pada file "bstree.cpp" dan cobalah hasil implementasi ADT pada file "main.cpp".

#### [Header - bstree.h]

```C++
#ifndef BSTREE_H
#define BSTREE_H

#include <iostream>
using namespace std;

#define Nil NULL

typedef int infotype;
typedef struct Node *address;

struct Node {
    infotype info;
    address left;
    address right;
};

address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printInorder(address root);

#endif
```

Pada file header `bstree.h` untuk Unguided 1, saya mendefinisikan tipe data `infotype` sebagai `int`, `address` sebagai pointer ke struct `Node`, serta `#define Nil NULL` agar sama persis dengan aturan ADT pada modul. Struct `Node` menyimpan tiga bagian yaitu `info`, `left`, dan `right`. Di bawahnya saya menuliskan empat prototipe fungsi sesuai soal, yaitu `alokasi`, `insertNode`, `findNode`, dan `printInorder`.

#### [Implementasi - bstree.cpp]

```C++
#include "bstree.h"

address alokasi(infotype x) {
    address p = new Node;
    p->info = x;
    p->left = Nil;
    p->right = Nil;
    return p;
}

void insertNode(address &root, infotype x) {
    if (root == Nil) {
        root = alokasi(x);
    } else if (x < root->info) {
        insertNode(root->left, x);
    } else if (x > root->info) {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root) {
    if (root == Nil) {
        return Nil;
    } else if (x == root->info) {
        return root;
    } else if (x < root->info) {
        return findNode(x, root->left);
    } else {
        return findNode(x, root->right);
    }
}

void printInorder(address root) {
    if (root != Nil) {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}
```

Di dalam file `bstree.cpp`, fungsi `alokasi` membuat simpul baru memakai `new Node`, mengisi `info` dengan `x`, lalu mengosongkan `left` dan `right` menjadi `Nil`. Prosedur `insertNode` memakai parameter referensi `address &root` agar perubahan pada pointer langsung tersimpan ke pohon utama; jika `x` lebih kecil akan masuk ke cabang kiri, jika lebih besar masuk ke cabang kanan, dan jika nilainya sama (duplikat) tidak akan dimasukkan lagi. Fungsi `findNode` mencari nilai `x` secara rekursif sesuai aturan BST dan mengembalikan alamat simpulnya jika ditemukan atau `Nil` jika tidak ada. Terakhir, prosedur `printInorder` mencetak cabang kiri terlebih dahulu, lalu mencetak `root->info`, dan dilanjutkan ke cabang kanan.

#### [Program Utama - main.cpp]

```C++
#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    cout << "Hello World" << endl;
    address root = Nil;
    insertNode(root, 1);
    insertNode(root, 2);
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 5);
    insertNode(root, 3);
    insertNode(root, 6);
    insertNode(root, 7);
    printInorder(root);
    cout << endl;
    return 0;
}
```

Pada file `main.cpp` ini, saya mengikuti urutan data yang diberikan pada Gambar 10-14 di modul dengan menyisipkan angka `1, 2, 6, 4, 5, 3, 6, 7` ke dalam `root` yang awalnya bernilai `Nil`. Untuk menampilkan isi pohon, saya memanggil `printInorder(root)` agar nama fungsinya konsisten dengan spesifikasi ADT pada soal nomor 1.

### Output Unguided 1 :

![Screenshot Output Unguided 1](https://github.com/Yudwitama-Ahlan/Praktikum-Struktur-Data/blob/main/01-12-2026/Unguided/Unguided-One/Output/Unguided-One.png?raw=true)

Dari pengujian Unguided 1, program menampilkan baris `Hello World` diikuti deretan angka `1 - 2 - 3 - 4 - 5 - 6 - 7 -`. Meskipun angka `6` dimasukkan dua kali di `main.cpp`, fungsi `insertNode` tidak memasukkan data yang sudah ada di dalam pohon sehingga angka `6` hanya muncul satu kali. Selain itu, meskipun urutan masuk datanya acak, hasil cetak menggunakan `printInorder` otomatis tampil berurutan dari angka paling kecil sampai paling besar sesuai sifat dasar _Binary Search Tree_.

### 2. Buatlah fungsi untuk menghitung jumlah node dengan fungsi berikut:

- `fungsi hitungJumlahNode( root:address ) : integer` (mengembalikan banyak node yang ada di dalam BST)
- `fungsi hitungTotalInfo( root:address, start:integer ) : integer` (mengembalikan jumlah/total info dari node-node yang ada di dalam BST)
- `fungsi hitungKedalaman( root:address, start:integer ) : integer` (fungsi rekursif mengembalikan kedalaman maksimal dari binary tree)

#### [Header - bstree.h]

```C++
#ifndef BSTREE_H
#define BSTREE_H

#include <iostream>
using namespace std;

#define Nil NULL

typedef int infotype;
typedef struct Node *address;

struct Node {
    infotype info;
    address left;
    address right;
};

address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printInorder(address root);
int hitungJumlahNode(address root);
int hitungTotalInfo(address root, int start);
int hitungKedalaman(address root, int start);

#endif
```

Pada file `bstree.h` untuk Unguided 2, saya mempertahankan seluruh struktur dan fungsi dari Unguided 1 lalu menambahkan tiga prototipe fungsi baru sesuai permintaan soal, yaitu `hitungJumlahNode`, `hitungTotalInfo`, dan `hitungKedalaman`.

#### [Implementasi - bstree.cpp]

```C++
#include "bstree.h"

address alokasi(infotype x) {
    address p = new Node;
    p->info = x;
    p->left = Nil;
    p->right = Nil;
    return p;
}

void insertNode(address &root, infotype x) {
    if (root == Nil) {
        root = alokasi(x);
    } else if (x < root->info) {
        insertNode(root->left, x);
    } else if (x > root->info) {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root) {
    if (root == Nil) {
        return Nil;
    } else if (x == root->info) {
        return root;
    } else if (x < root->info) {
        return findNode(x, root->left);
    } else {
        return findNode(x, root->right);
    }
}

void printInorder(address root) {
    if (root != Nil) {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}

int hitungJumlahNode(address root) {
    if (root == Nil) {
        return 0;
    } else {
        return 1 + hitungJumlahNode(root->left) + hitungJumlahNode(root->right);
    }
}

int hitungTotalInfo(address root, int start) {
    if (root == Nil) {
        return start;
    } else {
        return start + root->info + hitungTotalInfo(root->left, 0) + hitungTotalInfo(root->right, 0);
    }
}

int hitungKedalaman(address root, int start) {
    if (root == Nil) {
        return start;
    } else {
        int kiri = hitungKedalaman(root->left, start + 1);
        int kanan = hitungKedalaman(root->right, start + 1);
        if (kiri > kanan) {
            return kiri;
        } else {
            return kanan;
        }
    }
}
```

Pada `bstree.cpp` di Unguided 2, ketiga fungsi tambahan dikerjakan menggunakan cara rekursif. Fungsi `hitungJumlahNode` mengembalikan `0` saat mencapai simpul kosong (`Nil`), sedangkan jika ada isinya maka akan mengembalikan `1` ditambah jumlah simpul di cabang kiri dan cabang kanan. Fungsi `hitungTotalInfo` menjumlahkan nilai awal `start` dengan `root->info` serta hasil penjumlahan rekursif dari cabang kiri dan kanan. Sementara itu, fungsi `hitungKedalaman` menaikkan nilai `start + 1` setiap kali turun satu tingkat ke cabang kiri maupun kanan, lalu membandingkan hasil kedalaman cabang kiri dan kanan untuk mengembalikan nilai yang paling besar.

#### [Program Utama - main.cpp]

```C++
#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    cout << "Hello World" << endl;
    address root = Nil;
    insertNode(root, 1);
    insertNode(root, 2);
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 5);
    insertNode(root, 3);
    insertNode(root, 6);
    insertNode(root, 7);
    printInorder(root);
    cout << "\n";
    cout << "kedalaman : " << hitungKedalaman(root, 0) << endl;
    cout << "jumlah Node : " << hitungJumlahNode(root) << endl;
    cout << "total : " << hitungTotalInfo(root, 0) << endl;
    return 0;
}
```

Pada `main.cpp`, saya menyisipkan data yang sama seperti Unguided 1 mengikuti skenario Gambar 10-16 pada modul, kemudian mencetak isi pohon secara _in-order_ serta memanggil `hitungKedalaman(root, 0)`, `hitungJumlahNode(root)`, dan `hitungTotalInfo(root, 0)` secara berurutan agar sesuai dengan nama fungsi pada ketentuan soal.

### Output Unguided 2 :

![Screenshot Output Unguided 2](https://github.com/Yudwitama-Ahlan/Praktikum-Struktur-Data/blob/main/01-12-2026/Unguided/Unguided-Two/Output/Unguided-Two.png?raw=true)

Hasil program Unguided 2 menunjukkan urutan _in-order_ `1 - 2 - 3 - 4 - 5 - 6 - 7 -`, dengan nilai `kedalaman : 5`, `jumlah Node : 7`, dan `total : 28`. Nilai kedalaman `5` diperoleh karena jalur terpanjang dari akar ke daun melewati lima simpul (`1 -> 2 -> 6 -> 4 -> 3` atau `1 -> 2 -> 6 -> 4 -> 5`). Jumlah simpul bernilai `7` karena duplikat angka `6` tidak dimasukkan ulang, dan nilai total `28` berasal dari hasil penjumlahan `1 + 2 + 3 + 4 + 5 + 6 + 7`. Hasil ini cocok persis dengan contoh keluaran pada Gambar 10-17 di modul.

### 3. Print tree secara pre-order dan post-order.

```
        6
       / \
      4   7
     / \
    2   5
   / \
  1   3
```

#### [Header - bstree.h]

```C++
#ifndef BSTREE_H
#define BSTREE_H

#include <iostream>
using namespace std;

#define Nil NULL

typedef int infotype;
typedef struct Node *address;

struct Node {
    infotype info;
    address left;
    address right;
};

address alokasi(infotype x);
void insertNode(address &root, infotype x);
address findNode(infotype x, address root);
void printInorder(address root);
void printPreorder(address root);
void printPostorder(address root);

#endif
```

Pada file `bstree.h` untuk Unguided 3, saya menggunakan kembali dasar ADT BST yang sama lalu menambahkan dua prosedur traversal baru yaitu `printPreorder(address root)` dan `printPostorder(address root)`.

#### [Implementasi - bstree.cpp]

```C++
#include "bstree.h"

address alokasi(infotype x) {
    address p = new Node;
    p->info = x;
    p->left = Nil;
    p->right = Nil;
    return p;
}

void insertNode(address &root, infotype x) {
    if (root == Nil) {
        root = alokasi(x);
    } else if (x < root->info) {
        insertNode(root->left, x);
    } else if (x > root->info) {
        insertNode(root->right, x);
    }
}

address findNode(infotype x, address root) {
    if (root == Nil) {
        return Nil;
    } else if (x == root->info) {
        return root;
    } else if (x < root->info) {
        return findNode(x, root->left);
    } else {
        return findNode(x, root->right);
    }
}

void printInorder(address root) {
    if (root != Nil) {
        printInorder(root->left);
        cout << root->info << " - ";
        printInorder(root->right);
    }
}

void printPreorder(address root) {
    if (root != Nil) {
        cout << root->info << " - ";
        printPreorder(root->left);
        printPreorder(root->right);
    }
}

void printPostorder(address root) {
    if (root != Nil) {
        printPostorder(root->left);
        printPostorder(root->right);
        cout << root->info << " - ";
    }
}
```

Pada `bstree.cpp` di Unguided 3, perbedaan antara `printPreorder` dan `printPostorder` hanya terletak pada urutan baris cetak `cout << root->info << " - ";`. Pada `printPreorder`, nilai simpul saat ini langsung dicetak di awal sebelum masuk secara rekursif ke `root->left` lalu `root->right`. Sebaliknya, pada `printPostorder`, program menelusuri `root->left` dan `root->right` terlebih dahulu sampai habis, baru mencetak `root->info` paling akhir.

#### [Program Utama - main.cpp]

```C++
#include <iostream>
#include "bstree.h"

using namespace std;

int main() {
    address root = Nil;
    insertNode(root, 6);
    insertNode(root, 4);
    insertNode(root, 7);
    insertNode(root, 2);
    insertNode(root, 5);
    insertNode(root, 1);
    insertNode(root, 3);

    cout << "Pre-Order  : ";
    printPreorder(root);
    cout << endl;

    cout << "Post-Order : ";
    printPostorder(root);
    cout << endl;

    return 0;
}
```

Pada file `main.cpp`, agar bentuk pohon yang terbentuk sesuai persis dengan Gambar 10-18 di modul, saya memasukkan nilai secara berurutan dari tingkat teratas yaitu `6` sebagai akar, lalu `4` dan `7`, dilanjutkan `2` dan `5`, dan terakhir `1` serta `3`. Setelah seluruh simpul tersusun, program memanggil `printPreorder(root)` dan `printPostorder(root)`.

### Output Unguided 3 :

![Screenshot Output Unguided 3](https://github.com/Yudwitama-Ahlan/Praktikum-Struktur-Data/blob/main/01-12-2026/Unguided/Unguided-Three/Output/Unguided-Three.png?raw=true)

Dari keluaran Unguided 3, hasil penelusuran _Pre-Order_ menghasilkan `6 - 4 - 2 - 1 - 3 - 5 - 7 -`, karena kunjungan dimulai dari akar `6`, turun terus ke cabang kiri (`4`, `2`, `1`), lalu ke anak kanan terdekat (`3`, `5`), dan diakhiri cabang kanan akar (`7`). Sementara itu, hasil _Post-Order_ menghasilkan `1 - 3 - 2 - 5 - 4 - 7 - 6 -`, karena program selalu menyelesaikan cetak seluruh anak kiri dan anak kanan terlebih dahulu sebelum mencetak orang tuanya, sehingga simpul akar `6` tampil paling terakhir.

## Kesimpulan

Dari praktikum Modul 10 tentang _Tree_ (Bagian Pertama) yang telah saya kerjakan, saya menyimpulkan bahwa fungsi rekursif sangat membantu dalam mengolah struktur data non-linier seperti _tree_ karena pola setiap sub-pohonnya sama sehingga penulisan kode untuk penyisipan, pencarian, perhitungan simpul, hingga penelusuran cabang menjadi lebih singkat dan rapi. Pada _Binary Search Tree_ (BST), aturan penempatan nilai yang lebih kecil di cabang kiri dan nilai yang lebih besar di cabang kanan membuat pencarian data lebih terarah serta membuat hasil cetak _in-order_ langsung terurut dari nilai terkecil ke terbesar. Selain itu, melalui tiga soal _unguided_, saya juga melihat perbedaan urutan kunjungan pada _pre-order_ (root terlebih dahulu) dan _post-order_ (root paling akhir), serta memahami bagaimana urutan pemasukan data menentukan bentuk dan kedalaman maksimal dari sebuah BST.

## Referensi

[1] Triase. (2020). _Diktat Edisi Revisi : STRUKTUR DATA_. Medan: Universitas Islam Negeri Sumatera Utara Medan. Diakses melalui http://repository.uinsu.ac.id/9717/2/Diktat%20Struktur%20Data.pdf.
<br>[2] Indahyanti, Uce., & Rahmawati, Yunianita. (2020). _"Buku Ajar Algoritma dan Pemrograman dalam Bahasa C++"_. Sidoarjo: Umsida Press. Diakses melalui https://press.umsida.ac.id/index.php/umsidapress/article/view/978-623-6833-67-4.
<br>[3] Febriansyah, Muhamad Faqih., Gunawan., Rhamadani, Muhammad., & Sutabri, Tata. (2025). _"Perbandingan Pemanfaatan Algoritma Rekursif dan Iteratif dalam Penyelesaian Struktur Data Pohon"_. MIFORTEKH (Jurnal Manajemen Informatika & Teknologi), 5(1), 46–56. Diakses melalui https://journal.stiestekom.ac.id/index.php/mifortekh/article/view/742.
<br>[4] Malau, Emerson P., & Sirait, Hendra P. (2021). _"Implementasi Teknik Binary Search Tree Pada Pencarian Data Penduduk"_. KAKIFIKOM (Kumpulan Artikel Karya Ilmiah Fakultas Ilmu Komputer), 3(2), 87–94. Diakses melalui https://ejournal.ust.ac.id/KAKIFIKOM/article/view/1794.
<br>[5] School of Computer Science BINUS University. (2017). _"Implementasi Insert Pada Binary Search Tree dengan Single dan Double Pointer"_. Jakarta: BINUS University. Diakses melalui https://socs.binus.ac.id/2017/05/10/implementasi-insert-pada-binary-search-tree-dengan-single-dan-double-pointer/.
