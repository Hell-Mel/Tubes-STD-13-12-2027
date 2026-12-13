# Deltarune: Equipment Loadout & Dynamic Role

## Deskripsi Proyek
Pengguna mengelola satu inventory bersama berisi senjata dan armor, lalu memasangkannya pada tiga anggota party (**Kris**, **Susie**, **Ralsei**). Setiap equipment yang dipasang mengubah statistik **AT (Attack)**, **DF (Defense)**, dan **Magic** karakter. Seluruh linked list dibuat sendiri menggunakan `struct` dan pointer, tanpa container atau fungsi pustaka pengganti struktur data. Data hanya disimpan selama program berjalan.

### Mekanik pada Game Sumber
Pada Deltarune, setiap anggota party dapat memakai satu senjata dan dua armor, dan equipment menaikkan AT, DF, dan/atau Magic.

### Adaptasi pada Replikasi
| Aspek | Game sumber | Replikasi |
|---|---|---|
| Slot | 1 senjata, 2 armor | Sama. Jika slot penuh, item bertipe sama yang pertama dilepas otomatis |
| Statistik | AT, DF, Magic | Sama. Total = statistik dasar + bonus semua equipment |
| Jenis senjata | Dibatasi per karakter | Disederhanakan: semua karakter dapat memakai semua senjata |
| Melepas senjata | Harus diganti | Disederhanakan: senjata dapat dilepas |
| Role dinamis | Tidak ada | **Tambahan kelompok**, ditentukan dari statistik tertinggi |

## Fitur
| Menu | Fitur | Struktur data |
|---|---|---|
| 1 | Lihat status party dan role | MLL |
| 2 | Lihat inventory | SLL |
| 3 | Tambah item baru | SLL |
| 4 | Pasang atau ganti equipment (otomatis melepas item lama jika slot penuh) | SLL + MLL |
| 5 | Lepas equipment | SLL + MLL |
| 6 | Upgrade stat item (salinan pada karakter ikut diperbarui) | SLL + MLL |
| 7 | Buang item (ditolak jika sedang dipakai) | SLL |
| 0 | Keluar | - |

**Role dinamis:** dihitung ulang setiap pasang, lepas, atau upgrade. Statistik tertinggi menentukan role. Jika seri, urutan prioritas Magic, AT, lalu DF.
| Statistik tertinggi | Role |
|---|---|
| Magic | Master Healer / Arcane Caster |
| AT | Vanguard Striker |
| DF | Iron Defender |
| Semua 0 | Balanced Adventurer |

**Validasi:** masukan non-angka diminta ulang, pilihan menu tidak valid ditolak, ID item harus > 0 dan unik, tipe hanya `Weapon` atau `Armor`, bonus stat tidak boleh negatif, item yang sedang dipakai tidak dapat dibuang atau dipasang lagi.

## Struktur Data
- **Singly Linked List (SLL)**: inventory bersama. Dipilih karena jumlah item berubah (tambah dan buang), penghapusan hanya mengubah pointer, dan penelusuran cukup satu arah.
- **Multi Linked List (MLL)**: parent berisi karakter, child berisi equipment yang dipakai. Dipilih karena hubungan karakter ke equipment bersifat satu ke banyak dan jumlahnya berubah.
- Child pada MLL menyimpan **salinan** item dari SLL. Status `isEquipped` dan salinan tersebut disinkronkan saat equip, unequip, dan upgrade.

## Struktur Berkas
| Berkas | Isi |
|---|---|
| `header.h` | Tipe data bentukan dan prototipe subprogram |
| `cpp.cpp` | Operasi primitif SLL dan MLL serta subprogram mekanik |
| `main.cpp` | Data awal, menu, dan validasi masukan |
| `gelo.cbp` | Berkas proyek Code::Blocks |

## Cara Menjalankan
**Code::Blocks**
1. Unduh atau clone repository ini.
2. Buka `gelo.cbp` dengan Code::Blocks.
3. Pilih target **Debug**, lalu tekan **F9** (Build and run).

**Terminal (g++)**
```
g++ cpp.cpp main.cpp -o gelo
./gelo        # Linux / macOS
gelo.exe      # Windows
```

## Data Awal
| Karakter | AT | DF | Magic |
|---|---|---|---|
| Kris | 10 | 4 | 2 |
| Susie | 14 | 3 | 1 |
| Ralsei | 8 | 2 | 10 |

| ID | Nama | Tipe | AT | DF | Magic |
|---|---|---|---|---|---|
| 101 | Spookysword | Weapon | 11 | 0 | 0 |
| 102 | Mane Ax | Weapon | 12 | 0 | 0 |
| 103 | Ragger | Weapon | 3 | 0 | 6 |
| 104 | Amber Card | Armor | 0 | 6 | 0 |
| 105 | Jevilstail | Armor | 2 | 2 | 6 |
| 106 | Iron Shackle | Armor | 2 | 7 | 0 |

## Contoh Penggunaan
1. Pilih menu `4`, ketik `Ralsei`, lalu ID `102`.
   Mane Ax terpasang dan role Ralsei berubah dari *Balanced Adventurer* menjadi *Vanguard Striker* (total AT = 8 + 12 = 20).
2. Pilih menu `6`, ID `102`, tambahan AT `2`, DF `0`, Magic `0`.
   Daftar inventory tampil lagi dengan bonus Mane Ax `+14` AT, dan total AT Ralsei menjadi 22 (cek lewat menu `1`).
3. Pilih menu `5`, ketik `Ralsei`, lalu ID `102`.
   Mane Ax dilepas dan role Ralsei berubah menjadi *Master Healer / Arcane Caster* (Magic 10 menjadi stat tertinggi).

Nama karakter (`Kris`, `Susie`, `Ralsei`) dan tipe item (`Weapon`, `Armor`) bersifat peka huruf besar-kecil.

## Anggota Kelompok
| Nama | NIM |
|---|---|
| Abdullah Yusuf Azzam | 103052500062 |
| Amira Nur Amany Haris | 103052500012 |

## Referensi
- Deltarune Wiki, "Equipment": https://deltarune.wiki/w/Equipment
