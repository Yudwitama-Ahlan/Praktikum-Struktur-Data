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
