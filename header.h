#ifndef HEADER_H_INCLUDED
#define HEADER_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

// ==================== STRUKTUR DATA SLL (SHARED INVENTORY) ====================
struct Item {
    int idItem;
    string namaItem;
    string tipe;
    int bonusAT;
    int bonusDF;
    int bonusMagic;
    bool isEquipped;
};

typedef struct ElmSLL* adrItem;

struct ElmSLL {
    Item info;
    adrItem next;
};

struct ListInventory {
    adrItem first;
};

// ==================== STRUKTUR DATA MLL (PARTY & EQUIPPED GEAR) ====================
typedef struct ElmEquip* adrEquip;

struct ElmEquip {
    Item infoEquip;
    adrEquip next;
};

struct Karakter {
    string namaKarakter;
    int baseAT, baseDF, baseMagic;
    int totalAT, totalDF, totalMagic;
    string activeRole;
};

typedef struct ElmKarakter* adrKarakter;

struct ElmKarakter {
    Karakter info;
    adrKarakter next;
    adrEquip firstEquip;
};

struct ListParty {
    adrKarakter first;
};

