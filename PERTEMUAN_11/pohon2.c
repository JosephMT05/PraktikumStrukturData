/* File : pohon2.c */
/* Deskripsi : ADT bintree berkait dengan representasi fisik pointer */
/* pohon2 melengkapi operator ADT bintree yang ada dalam pohon1 */
/* NIM & Nama : 24060125140145 / Joseph Marco Tanuwidjaja */
/* Tanggal : 25 November 2026*/

#include "pohon2.h"

bintree AlokasiTree(infotype E) {
    //kamus lokal
    bintree P;
    //algoritma
    P = (bintree)malloc(sizeof(node));
    if (P != NIL) {
        info(P) = E;
        left(P) = NIL;
        right(P) = NIL;
    }
    return P;
}

void DealokasiTree (bintree *P) {
    //kamus lokal

    //algoritma
    if (*P != NIL) { // jika P menunjuk ke node yang valid
        left(*P) = NIL;
        right(*P) = NIL;
        free(*P);
        *P = NIL;
    }
}

bintree Tree (infotype akar, bintree left, bintree right) {
    //kamus lokal
    bintree P;
    //algoritma
    P = AlokasiTree(akar);
    if (P != NIL) {
        left(P) = left;
        right(P) = right;
    }
    return P;
}

bintree GetLeft(bintree P) {
    //kamus lokal

    //algoritma
    if (P != NIL) {
        return left(P);
    } else {
        return NIL;
    }
}

bintree GetRight(bintree P) {
    //kamus lokal

    //algoritma
    if (P != NIL) {
        return right(P);
    } else {
        return NIL;
    }
}

boolean IsEmptyTree (bintree P) {
    //kamus lokal

    //algoritma
    return (P == NIL);
}

boolean IsDaun(bintree P) {
    //kamus lokal

    //algoritma
    if (!IsEmptyTree(P)) { // pohon tidak kosong
        return (left(P) == NIL && right(P) == NIL);
    } else {
        return false;
    }
}

boolean IsBiner(bintree P) {
    //kamus lokal

    //algoritma
    if (!IsEmptyTree(P)) { // pohon tidak kosong
        return (left(P) != NIL && right(P) != NIL);
    } else {
        return false;
    }
}

boolean IsUnerLeft(bintree P) {
    //kamus lokal

    //algoritma
    if (!IsEmptyTree(P)) { // pohon tidak kosong
        return (left(P) != NIL && right(P) == NIL);
    } else {
        return false;
    }
}

boolean IsUnerRight(bintree P) {
    //kamus lokal

    //algoritma
    if (!IsEmptyTree(P)) { // pohon tidak kosong
        return (left(P) == NIL && right(P) != NIL);
    } else {
        return false;
    }
}

void PrintPrefix(bintree P) {
    //kamus lokal
    
    //algoritma 
    if (P == NIL) {
        printf("()");
    } else {
        printf("%c(",info(P));
        PrintPrefix(left(P));
        printf(",");
        PrintPrefix(right(P));
        printf(")");
    }
}

int NbElm(bintree P) {
    //kamus lokal

    //algoritma
    if (IsEmptyTree(P)) { // Basis-0: pohon kosong
        return 0;
    } else { // Rekurens: 1 (akar) + jumlah elemen kiri + jumlah elemen kanan
        return 1 + NbElm(left(P)) + NbElm(right(P));
    }
}

int NbDaun(bintree P) {
    //kamus lokal

    //algoritma
    if (IsEmptyTree(P)) { // Basis-0: pohon kosong tidak punya daun
        return 0;
    } else if (IsDaun(P)) { // Basis-1: simpul daun
        return 1;
    } else { // Rekurens: jumlah daun subpohon kiri + subpohon kanan
        return NbDaun(left(P)) + NbDaun(right(P));
    }
}

int max2(int a, int b) {
    //kamus lokal

    //algoritma
    if (a >= b) {
        return a;
    } else {
        return b;
    }
}

int Tinggi(bintree P) {
    //kamus lokal

    //algoritma
    if (IsEmptyTree(P)) { // Basis: pohon kosong
        return -1;
    } else if (IsDaun(P)) { // Basis: pohon 1 elemen (daun) tingginya 0
        return 0;
    } else { // Rekurens: 1 + maksimum tinggi subpohon kiri atau kanan
        return 1 + max2(Tinggi(left(P)), Tinggi(right(P)));
    }
}

boolean SearchX(bintree P, infotype X) {
    //kamus lokal

    //algoritma
    if (IsEmptyTree(P)) { // Basis-0: pohon kosong
        return false;
    } else if (info(P) == X) { // jika ditemukan pada akar
        return true;
    } else { // Rekurens: cari di subpohon kiri atau subpohon kanan
        return (SearchX(left(P), X) || SearchX(right(P), X));
    }
}

void UpdateX(bintree *P, infotype X, infotype Y) {
    //kamus lokal

    //algoritma
    if (!IsEmptyTree(*P)) { // jika pohon tidak kosong
        if (info(*P) == X) { // jika ditemukan pada akar saat ini, ubah nilainya
            info(*P) = Y;
        } else if (SearchX(left(*P), X)) { // jika X ada di subpohon kiri, update di kiri
            UpdateX(&left(*P), X, Y);
        } else { // jika tidak ada di kiri, cari dan update di subpohon kanan
            UpdateX(&right(*P), X, Y);
        }
    }
}

int CountX(bintree P, infotype X) {
    //kamus lokal

    //algoritma
    if (IsEmptyTree(P)) { // Basis-0: pohon kosong
        return 0;
    } else { // Rekurens: cek akar + hitung di kiri + hitung di kanan
        if (info(P) == X) {
            return 1 + CountX(left(P), X) + CountX(right(P), X);
        } else {
            return CountX(left(P), X) + CountX(right(P), X);
        }
    }
}

boolean IsSkewLeft (bintree P) {
    //kamus lokal

    //algoritma
    if (IsEmptyTree(P)) { // Basis-0: pohon kosong
        return true;
    } else if (IsDaun(P)) { // Basis-1: 1 elemen
        return true;
    } else if (IsUnerLeft(P)) { // hanya boleh punya anak kiri
        return IsSkewLeft(left(P));
    } else { // punya anak kanan (IsUnerRight atau IsBiner)
        return false;
    }
}

boolean IsSkewRight (bintree P) {
    //kamus lokal

    //algoritma
    if (IsEmptyTree(P)) { // Basis-0: pohon kosong
        return true;
    } else if (IsDaun(P)) { // Basis-1: 1 elemen
        return true;
    } else if (IsUnerRight(P)) { // hanya boleh punya anak kanan
        return IsSkewRight(right(P));
    } else { // punya anak kiri (IsUnerLeft atau IsBiner)
        return false;
    }
}

void PrintPrefixRingkas(bintree P) {
    //kamus lokal

    //algoritma
    if (IsEmptyTree(P)) { // Basis-0: kosong
        printf("()");
    } else if (IsDaun(P)) { // Basis-1: jika daun, cetak infonya saja tanpa ((),())
        printf("%c", info(P));
    } else { // Rekurens: bukan daun
        printf("%c(", info(P));
        PrintPrefixRingkas(left(P));
        printf(",");
        PrintPrefixRingkas(right(P));
        printf(")");
    }
}

int LevelX(bintree P, infotype X) {
    //kamus lokal

    //algoritma
    if (IsEmptyTree(P)) { // jika kosong / X tidak ditemukan
        return 0;
    } else if (info(P) == X) { // jika X adalah akar saat ini
        return 1;
    } else if (SearchX(left(P), X)) { // jika X berada di subpohon kiri
        return 1 + LevelX(left(P), X);
    } else if (SearchX(right(P), X)) { // jika X berada di subpohon kanan
        return 1 + LevelX(right(P), X);
    } else { // jika X tidak ada di pohon P
        return 0;
    }
}

int CountLevel(bintree P, int T) {
    //kamus lokal

    //algoritma
    if (IsEmptyTree(P) || T < 1) { // Basis: pohon kosong atau level tidak valid
        return 0;
    } else if (T == 1) { // Basis: mencapai tingkat yang dicari
        return 1;
    } else { // Rekurens: turun ke tingkat T-1 pada subpohon kiri dan kanan
        return CountLevel(left(P), T - 1) + CountLevel(right(P), T - 1);
    }
}

void PrintLevel(bintree P, int N) {
    //kamus lokal

    //algoritma
    if (!IsEmptyTree(P) && N >= 1) {
        if (N == 1) { // Basis: cetak elemen pada level N
            printf("%c ", info(P));
        } else { // Rekurens: telusuri level N-1 di subpohon kiri dan kanan
            PrintLevel(left(P), N - 1);
            PrintLevel(right(P), N - 1);
        }
    }
}

infotype GetDaunTerkiri(bintree P) {
    //kamus lokal

    //algoritma
    if (IsEmptyTree(P)) { // Basis-0: pohon kosong
        return '#';
    } else if (IsDaun(P)) { // Basis-1: sudah sampai di simpul daun
        return info(P);
    } else if (left(P) != NIL) { // Rekurens: utamakan turun ke subpohon kiri bila ada
        return GetDaunTerkiri(left(P));
    } else { // jika anak kiri kosong, turun ke subpohon kanan
        return GetDaunTerkiri(right(P));
    }
}

float FrekuensiX(bintree P, infotype X) {
    //kamus lokal
    int total;
    //algoritma
    total = NbElm(P);
    if (total == 0) { // jika pohon kosong
        return 0.0f;
    } else {
        return (float)CountX(P, X) / (float)total;
    }
}

int CountVocal(bintree P) {
    //kamus lokal
    char c;
    int isVoc;
    //algoritma
    if (IsEmptyTree(P)) { // Basis-0: pohon kosong
        return 0;
    } else { // Rekurens
        c = info(P);
        isVoc = (c == 'A' || c == 'I' || c == 'U' || c == 'E' || c == 'O' ||
                 c == 'a' || c == 'i' || c == 'u' || c == 'e' || c == 'o') ? 1 : 0;
        return isVoc + CountVocal(left(P)) + CountVocal(right(P));
    }
}

void PrintVocal(bintree P) {
    //kamus lokal
    char c;
    //algoritma
    if (!IsEmptyTree(P)) {
        c = info(P);
        if (c == 'A' || c == 'I' || c == 'U' || c == 'E' || c == 'O' ||
            c == 'a' || c == 'i' || c == 'u' || c == 'e' || c == 'o') {
            printf("%c ", c);
        }
        PrintVocal(left(P));
        PrintVocal(right(P));
    }
}

int CountConsonant(bintree P) {
    //kamus lokal
    char c;
    int isCons;
    //algoritma
    if (IsEmptyTree(P)) { // Basis-0: pohon kosong
        return 0;
    } else { // Rekurens
        c = info(P);
        isCons = (((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')) &&
                  !(c == 'A' || c == 'I' || c == 'U' || c == 'E' || c == 'O' ||
                    c == 'a' || c == 'i' || c == 'u' || c == 'e' || c == 'o')) ? 1 : 0;
        return isCons + CountConsonant(left(P)) + CountConsonant(right(P));
    }
}

void PrintConsonant(bintree P) {
    //kamus lokal
    char c;
    //algoritma
    if (!IsEmptyTree(P)) {
        c = info(P);
        if (((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z')) &&
            !(c == 'A' || c == 'I' || c == 'U' || c == 'E' || c == 'O' ||
              c == 'a' || c == 'i' || c == 'u' || c == 'e' || c == 'o')) {
            printf("%c ", c);
        }
        PrintConsonant(left(P));
        PrintConsonant(right(P));
    }
}

char Modus(bintree P) {
    //kamus lokal
    char mod, modL, modR;
    int maxCount, countL, countR;
    //algoritma
    if (IsEmptyTree(P)) { // Basis-0: pohon kosong
        return '#';
    } else { // Rekurens: bandingkan frekuensi akar, modus kiri, dan modus kanan pada pohon P
        mod = info(P);
        maxCount = CountX(P, mod);

        if (!IsEmptyTree(left(P))) {
            modL = Modus(left(P));
            countL = CountX(P, modL);
            if (countL > maxCount) {
                maxCount = countL;
                mod = modL;
            }
        }

        if (!IsEmptyTree(right(P))) {
            modR = Modus(right(P));
            countR = CountX(P, modR);
            if (countR > maxCount) {
                maxCount = countR;
                mod = modR;
            }
        }

        return mod;
    }
}

void PrintTreeInden(bintree P, int H) {
    //kamus lokal
    int i;
    //algoritma
    if (!IsEmptyTree(P)) { // jika pohon tidak kosong
        for (i = 0; i < H; i++) {
            printf(" ");
        }
        printf("%c\n", info(P));
        PrintTreeInden(left(P), H + 2);
        PrintTreeInden(right(P), H + 2);
    }
}

void UpdateAllX(bintree *P, infotype X, infotype Y) {
    //kamus lokal

    //algoritma
    if (!IsEmptyTree(*P)) { // jika pohon tidak kosong
        if (info(*P) == X) { // ganti jika akar bernilai X
            info(*P) = Y;
        }
        UpdateAllX(&left(*P), X, Y);
        UpdateAllX(&right(*P), X, Y);
    }
}

void AddDaunTerkiri(bintree P, infotype X) {
    //kamus lokal

    //algoritma
    if (!IsEmptyTree(P)) { // jika pohon tidak kosong
        if (IsDaun(P)) { // Basis: sudah di daun terkiri, tambahkan X sebagai anak kiri
            left(P) = AlokasiTree(X);
        } else if (left(P) != NIL) { // Rekurens: utamakan turun ke kiri
            AddDaunTerkiri(left(P), X);
        } else { // jika anak kiri kosong (uner right), turun ke kanan
            AddDaunTerkiri(right(P), X);
        }
    }
}

void AddDaun(bintree P, infotype X, infotype Y, boolean Kiri) {
    //kamus lokal

    //algoritma
    if (!IsEmptyTree(P)) { // jika pohon tidak kosong
        if (IsDaun(P) && info(P) == X) { // Basis: ditemukan daun bernilai X
            if (Kiri) {
                left(P) = AlokasiTree(Y);
            } else {
                right(P) = AlokasiTree(Y);
            }
        } else { // Rekurens: cari daun X di kiri atau kanan
            if (SearchX(left(P), X)) {
                AddDaun(left(P), X, Y, Kiri);
            } else {
                AddDaun(right(P), X, Y, Kiri);
            }
        }
    }
}

void InsertX(bintree *P, infotype X) {
    //kamus lokal

    //algoritma
    if (IsEmptyTree(*P)) { // Basis: tempat kosong ditemukan
        *P = AlokasiTree(X);
    } else if (!SearchX(*P, X)) { // pastikan X belum ada di pohon P
        if (NbElm(left(*P)) <= NbElm(right(*P))) { // masukkan ke sisi yang jumlah elemennya lebih sedikit agar seimbang
            InsertX(&left(*P), X);
        } else {
            InsertX(&right(*P), X);
        }
    }
}

void DelDaunTerkiri(bintree *P, infotype X) {
    //kamus lokal

    //algoritma
    if (!IsEmptyTree(*P)) { // jika pohon tidak kosong
        if (IsDaun(*P)) { // Basis: simpul adalah daun terkiri
            X = info(*P);
            DealokasiTree(P);
        } else if (left(*P) != NIL) { // Rekurens: utamakan turun ke anak kiri
            DelDaunTerkiri(&left(*P), X);
        } else { // jika anak kiri kosong, turun ke anak kanan
            DelDaunTerkiri(&right(*P), X);
        }
    }
}

void DelDaun(bintree *P, infotype X) {
    //kamus lokal

    //algoritma
    if (!IsEmptyTree(*P)) { // jika pohon tidak kosong
        if (IsDaun(*P) && info(*P) == X) { // Basis: ditemukan daun bernilai X
            DealokasiTree(P);
        } else { // Rekurens: telusuri subpohon kiri dan kanan
            DelDaun(&left(*P), X);
            DelDaun(&right(*P), X);
        }
    }
}

void DeleteX(bintree *P, infotype X) {
    //kamus lokal
    bintree Q;
    infotype pengganti;
    //algoritma
    if (!IsEmptyTree(*P)) { // jika pohon tidak kosong
        if (info(*P) == X) { // simpul yang akan dihapus ditemukan
            Q = *P;
            if (IsDaun(Q)) { // kasus 1: simpul daun
                DealokasiTree(P);
            } else if (IsUnerLeft(Q)) { // kasus 2: hanya punya anak kiri
                *P = left(Q);
                DealokasiTree(&Q);
            } else if (IsUnerRight(Q)) { // kasus 3: hanya punya anak kanan
                *P = right(Q);
                DealokasiTree(&Q);
            } else { // kasus 4: simpul biner, ganti info dengan daun terkiri subpohon kanan lalu hapus daun tsb
                pengganti = GetDaunTerkiri(right(Q));
                info(*P) = pengganti;
                DelDaun(&right(*P), pengganti);
            }
        } else { // Rekurens: cari X di kiri atau kanan
            if (SearchX(left(*P), X)) {
                DeleteX(&left(*P), X);
            } else if (SearchX(right(*P), X)) {
                DeleteX(&right(*P), X);
            }
        }
    }
}

bintree BuildBalanceTree(int n) {
    //kamus lokal
    bintree P, L, R;
    int nL, nR;
    infotype X;
    //algoritma
    if (n <= 0) { // Basis: jumlah node 0 menghasilkan pohon kosong
        return NIL;
    } else { // Rekurens: baca akar lalu partisi sisa node untuk kiri dan kanan
        printf("Masukkan karakter node: ");
        scanf(" %c", &X);
        P = AlokasiTree(X);
        if (P != NIL) {
            nL = n / 2;
            nR = n - nL - 1;
            L = BuildBalanceTree(nL);
            R = BuildBalanceTree(nR);
            left(P) = L;
            right(P) = R;
        }
        return P;
    }
}

boolean IsBalanceTree(bintree P) {
    //kamus lokal
    int diff;
    //algoritma
    if (IsEmptyTree(P)) { // Basis: pohon kosong adalah seimbang
        return true;
    } else { // Rekurens: selisih jumlah simpul kiri dan kanan maks 1, dan kedua subpohon juga seimbang
        diff = NbElm(left(P)) - NbElm(right(P));
        if (diff < 0) {
            diff = -diff;
        }
        return (diff <= 1 && IsBalanceTree(left(P)) && IsBalanceTree(right(P)));
    }
}

int maxTree(bintree P) {
    //kamus lokal
    int maks;
    //algoritma
    if (IsEmptyTree(P)) { // Basis-0: pohon kosong
        return 0;
    } else { // Rekurens: bandingkan nilai akar dengan maks kiri dan maks kanan
        maks = (int)info(P);
        if (!IsEmptyTree(left(P))) {
            maks = max2(maks, maxTree(left(P)));
        }
        if (!IsEmptyTree(right(P))) {
            maks = max2(maks, maxTree(right(P)));
        }
        return maks;
    }
}

int minTree(bintree P) {
    //kamus lokal
    int mins, minL, minR;
    //algoritma
    if (IsEmptyTree(P)) { // Basis-0: pohon kosong
        return 0;
    } else { // Rekurens: bandingkan nilai akar dengan min kiri dan min kanan
        mins = (int)info(P);
        if (!IsEmptyTree(left(P))) {
            minL = minTree(left(P));
            if (minL < mins) {
                mins = minL;
            }
        }
        if (!IsEmptyTree(right(P))) {
            minR = minTree(right(P));
            if (minR < mins) {
                mins = minR;
            }
        }
        return mins;
    }
}

boolean BSearch(bintree P, infotype X) {
    //kamus lokal

    //algoritma
    if (IsEmptyTree(P)) { // Basis: tidak ditemukan
        return false;
    } else if (info(P) == X) { // Basis: ditemukan pada akar
        return true;
    } else if (X < info(P)) { // Rekurens: cari di subpohon kiri
        return BSearch(left(P), X);
    } else { // Rekurens: cari di subpohon kanan
        return BSearch(right(P), X);
    }
}

bintree InsSearch(bintree P, infotype X) {
    //kamus lokal

    //algoritma
    if (IsEmptyTree(P)) { // Basis: buat simpul baru
        return Tree(X, NIL, NIL);
    } else if (X < info(P)) { // Rekurens: sisipkan ke subpohon kiri
        left(P) = InsSearch(left(P), X);
    } else if (X > info(P)) { // Rekurens: sisipkan ke subpohon kanan
        right(P) = InsSearch(right(P), X);
    }
    return P;
}

void DelBtree(bintree *P, infotype X) {
    //kamus lokal
    bintree Q, MaxLeft;
    //algoritma
    if (!IsEmptyTree(*P)) {
        if (X < info(*P)) { // Rekurens: cari di subpohon kiri
            DelBtree(&left(*P), X);
        } else if (X > info(*P)) { // Rekurens: cari di subpohon kanan
            DelBtree(&right(*P), X);
        } else { // simpul dengan nilai X ditemukan
            Q = *P;
            if (IsDaun(Q)) { // kasus 1: daun
                DealokasiTree(P);
            } else if (IsUnerLeft(Q)) { // kasus 2: hanya punya anak kiri
                *P = left(Q);
                DealokasiTree(&Q);
            } else if (IsUnerRight(Q)) { // kasus 3: hanya punya anak kanan
                *P = right(Q);
                DealokasiTree(&Q);
            } else { // kasus 4: biner, cari simpul terkanan pada subpohon kiri (predecessor)
                MaxLeft = left(Q);
                while (right(MaxLeft) != NIL) {
                    MaxLeft = right(MaxLeft);
                }
                info(*P) = info(MaxLeft);
                DelBtree(&left(*P), info(MaxLeft));
            }
        }
    }
}