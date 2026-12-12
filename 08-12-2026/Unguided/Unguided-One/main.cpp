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
