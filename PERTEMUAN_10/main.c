/* File : pohon1.c */
/* Deskripsi : ADT bintree berkait dengan representasi fisik pointer */
/* NIM/Nama  : 24060125140145 / Joseph Marco Tanuwidjaja*/
/* Tanggal   : 18 November 2026*/

#include "pohon1.h"

int main()
{//kamus
    bintree B, SkewL, SkewR, Kosong;
    int i, t;

 //algoirtma
    B = Tree('T',
             Tree('I',
                  Tree('N',NIL,NIL),
                  Tree('F',
                       Tree('O',NIL,NIL),
                       NIL)),
             Tree('R',
                  Tree('M',
                       Tree('A',NIL,NIL),
                       Tree('T',NIL,NIL)),
                  Tree('I',
                       NIL,
                       Tree('K',
                            NIL,
                            Tree('A',NIL,NIL))))
            );
    printf("\n");
    printf("Pohon B: \n");
    PrintPrefix(B);
    printf("\n");
    printf("\n=== 1. Uji PrintPrefix & PrintPrefixRingkas ===\n");
    printf("PrintPrefix        : ");
    PrintPrefix(B);
    printf("\nPrintPrefixRingkas : ");
    PrintPrefixRingkas(B);
    printf("\n");

    printf("\n=== 2. Uji Selektor & Predikat ===");
    printf("\nAkar(B)               : %c", akar(B));
    printf("\nInfo GetLeft(B)       : %c", info(GetLeft(B)));
    printf("\nInfo GetRight(B)      : %c", info(GetRight(B)));
    printf("\nIsEmptyTree(Kosong)?  : %d", IsEmptyTree(Kosong));
    printf("\nIsEmptyTree(B)?       : %d", IsEmptyTree(B));
    printf("\nIsDaun(B)?            : %d", IsDaun(B));
    printf("\nIsDaun(left(left(B)))?: %d", IsDaun(left(left(B)))); // Node 'N'
    printf("\nIsBiner(B)?           : %d", IsBiner(B));
    printf("\nIsUnerLeft(F)?        : %d", IsUnerLeft(right(left(B)))); // Node 'F'
    printf("\nIsUnerRight(I kanan)? : %d\n", IsUnerRight(right(right(B)))); // Node 'I' kanan

    printf("\n=== 3. Uji NbElm, NbDaun, Tinggi, & GetDaunTerkiri ===");
    printf("\nNbElm(B)          : %d", NbElm(B));
    printf("\nNbDaun(B)         : %d", NbDaun(B));
    printf("\nTinggi(B)         : %d", Tinggi(B));
    printf("\nGetDaunTerkiri(B) : %c\n", GetDaunTerkiri(B));

    printf("\n=== 4. Uji SearchX, CountX, LevelX, & FrekuensiX ===");
    printf("\nSearchX(B, 'O')    : %d", SearchX(B, 'O'));
    printf("\nSearchX(B, 'Z')    : %d", SearchX(B, 'Z'));
    printf("\nCountX(B, 'I')     : %d", CountX(B, 'I'));
    printf("\nCountX(B, 'A')     : %d", CountX(B, 'A'));
    printf("\nLevelX(B, 'T')     : %d", LevelX(B, 'T'));
    printf("\nLevelX(B, 'O')     : %d", LevelX(B, 'O'));
    printf("\nLevelX(B, 'K')     : %d", LevelX(B, 'K'));
    printf("\nFrekuensiX(B, 'I') : %.2f\n", FrekuensiX(B, 'I'));

    printf("\n=== 5. Uji CountLevel & PrintLevel per Generasi ===");
    t = Tinggi(B) + 1; // jumlah level maksimal = Tinggi + 1
    for (i = 1; i <= t; i++) {
        printf("\nLevel %d (Count = %d) : ", i, CountLevel(B, i));
        PrintLevel(B, i);
    }
    printf("\n");

    printf("\n=== 6. Uji Vokal, Konsonan, & Modus ===");
    printf("\nCountVocal(B)     : %d -> ", CountVocal(B));
    PrintVocal(B);
    printf("\nCountConsonant(B) : %d -> ", CountConsonant(B));
    PrintConsonant(B);
    printf("\nModus(B)          : %c (muncul %d kali)\n", Modus(B), CountX(B, Modus(B)));

    printf("\n=== 7. Uji UpdateX ===");
    printf("\nSebelum UpdateX('N', 'S') : ");
    PrintPrefixRingkas(B);
    UpdateX(&B, 'N', 'S');
    printf("\nSesudah UpdateX('N', 'S') : ");
    PrintPrefixRingkas(B);
    printf("\n");

    printf("\n=== 8. Uji IsSkewLeft & IsSkewRight ===");
    SkewL = Tree('A', Tree('B', Tree('C', NIL, NIL), NIL), NIL);
    SkewR = Tree('A', NIL, Tree('B', NIL, Tree('C', NIL, NIL)));
    printf("\nPohon SkewL       : ");
    PrintPrefixRingkas(SkewL);
    printf("\nIsSkewLeft(SkewL) : %d, IsSkewRight(SkewL) : %d, IsSkewLeft(B) : %d", 
           IsSkewLeft(SkewL), IsSkewRight(SkewL), IsSkewLeft(B));
    
    printf("\nPohon SkewR       : ");
    PrintPrefixRingkas(SkewR);
    printf("\nIsSkewRight(SkewR): %d, IsSkewLeft(SkewR)  : %d, IsSkewRight(B): %d\n", 
           IsSkewRight(SkewR), IsSkewLeft(SkewR), IsSkewRight(B));

    // Dealokasi node uji sederhana
    DealokasiTree(&left(left(SkewL)));
    DealokasiTree(&left(SkewL));
    DealokasiTree(&SkewL);

    DealokasiTree(&right(right(SkewR)));
    DealokasiTree(&right(SkewR));
    DealokasiTree(&SkewR);
    return 0;
}
