#include "header.h"

// =========================================================================
// A. OPERASI PRIMITIF SINGLY LINKED LIST (INVENTORY)
// =========================================================================

void createListInventory(ListInventory &L_Inv) {
    L_Inv.first = NULL;
}

adrItem alokasiItem(int id, string nama, string tipe, int at, int df, int mg) {
    adrItem P = new ElmSLL;
    P->info.idItem = id;
    P->info.namaItem = nama;
    P->info.tipe = tipe;
    P->info.bonusAT = at;
    P->info.bonusDF = df;
    P->info.bonusMagic = mg;
    P->info.isEquipped = false;
    P->next = NULL;
    return P;
}

void insertLastItem(ListInventory &L_Inv, adrItem P) {
    if (L_Inv.first == NULL) {
        L_Inv.first = P;
    } else {
        adrItem Q = L_Inv.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

adrItem findItemByID(ListInventory L_Inv, int id) {
    adrItem P = L_Inv.first;
    while (P != NULL) {
        if (P->info.idItem == id) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}

void deleteItemByID(ListInventory &L_Inv, int id) {
    if (L_Inv.first == NULL) return;

    adrItem P = L_Inv.first;
    adrItem prev = NULL;

    while (P != NULL && P->info.idItem != id) {
        prev = P;
        P = P->next;
    }

    if (P != NULL) {
        if (prev == NULL) {
            L_Inv.first = P->next;
        } else {
            prev->next = P->next;
        }
        delete P;
    }
}

<<<<<<< HEAD
// =========================================================================
// B. OPERASI PRIMITIF MULTI LINKED LIST (PARTY & EQUIPPED GEAR)
// =========================================================================

void createListParty(ListParty &L_Party) {
    L_Party.first = NULL;
}

adrKarakter alokasiKarakter(string nama, int at, int df, int mg) {
    adrKarakter P = new ElmKarakter;
    P->info.namaKarakter = nama;
    P->info.baseAT = at;
    P->info.baseDF = df;
    P->info.baseMagic = mg;
    P->info.totalAT = at;
    P->info.totalDF = df;
    P->info.totalMagic = mg;
    P->info.activeRole = "Balanced Adventurer";
    P->next = NULL;
    P->firstEquip = NULL;
    return P;
}

adrEquip alokasiEquip(Item dataItem) {
    adrEquip Q = new ElmEquip;
    Q->infoEquip = dataItem;
    Q->next = NULL;
    return Q;
}

void insertLastKarakter(ListParty &L_Party, adrKarakter P) {
    if (L_Party.first == NULL) {
        L_Party.first = P;
    } else {
        adrKarakter Q = L_Party.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = P;
    }
}

void insertLastEquip(adrKarakter P, adrEquip Q) {
    if (P == NULL) return;
    if (P->firstEquip == NULL) {
        P->firstEquip = Q;
    } else {
        adrEquip R = P->firstEquip;
        while (R->next != NULL) {
            R = R->next;
        }
        R->next = Q;
    }
}

void deleteEquipByID(adrKarakter P, int idItem) {
    if (P == NULL || P->firstEquip == NULL) return;

    adrEquip Q = P->firstEquip;
    adrEquip prev = NULL;

    while (Q != NULL && Q->infoEquip.idItem != idItem) {
        prev = Q;
        Q = Q->next;
    }

    if (Q != NULL) {
        if (prev == NULL) {
            P->firstEquip = Q->next;
        } else {
            prev->next = Q->next;
        }
        delete Q;
    }
}

adrKarakter findKarakter(ListParty L_Party, string nama) {
    adrKarakter P = L_Party.first;
    while (P != NULL) {
        if (P->info.namaKarakter == nama) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}


