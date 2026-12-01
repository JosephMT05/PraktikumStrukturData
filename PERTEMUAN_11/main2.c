/* File : main2.c */
/* Deskripsi : aplikasi driver ADT bintree berkait dengan representasi fisik pointer */
/* pohon2 melengkapi operator ADT bintree yang ada dalam pohon1 */
/* NIM & Nama : 24060125140145 / Joseph Marco Tanuwidjaja */
/* Tanggal : 25 November 2026*/

#include "pohon2.h"

int main() {
    //kamus
    bintree B, BalTree, BST;
    infotype X;
    int n;

    //algoritma
    B = Tree('T',
             Tree('I',
                  Tree('N', NIL, NIL),
                  Tree('F',
                       Tree('O', NIL, NIL),
                       NIL)),
             Tree('R',
                  Tree('M',
                       Tree('A', NIL, NIL),
                       Tree('T', NIL, NIL)),
                  Tree('I',
                       NIL,
                       Tree('K',
                            NIL,
                            Tree('A', NIL, NIL))))
            );

    printf("=== 1. Uji PrintTreeInden & PrintLevel ===\n");
    PrintTreeInden(B, 0);
    printf("Elemen pada Level 3 : ");
    PrintLevel(B, 3);
    printf("\n");

    printf("\n=== 2. Uji UpdateAllX ===\n");
    printf("Sebelum UpdateAllX('A', 'E') : ");
    PrintPrefixRingkas(B);
    UpdateAllX(&B, 'A', 'E');
    printf("\nSesudah UpdateAllX('A', 'E') : ");
    PrintPrefixRingkas(B);
    printf("\n");

    printf("\n=== 3. Uji AddDaunTerkiri, AddDaun, & InsertX ===\n");
    AddDaunTerkiri(B, 'Z');
    printf("Setelah AddDaunTerkiri('Z')         : ");
    PrintPrefixRingkas(B);

    AddDaun(B, 'O', 'P', true);
    printf("\nSetelah AddDaun('O', 'P', true)     : ");
    PrintPrefixRingkas(B);

    InsertX(&B, 'Q');
    printf("\nSetelah InsertX('Q')                : ");
    PrintPrefixRingkas(B);
    printf("\n");

    printf("\n=== 4. Uji maxTree, minTree, & IsBalanceTree ===\n");
    printf("maxTree(B)       : %c\n", maxTree(B));
    printf("minTree(B)       : %c\n", minTree(B));
    printf("IsBalanceTree(B) : %d\n", IsBalanceTree(B));

    printf("\n=== 5. Uji DelDaunTerkiri, DelDaun, & DeleteX ===\n");
    X = '#';
    DelDaunTerkiri(&B, X);
    printf("Setelah DelDaunTerkiri : ");
    PrintPrefixRingkas(B);

    DelDaun(&B, 'P');
    printf("\nSetelah DelDaun('P')   : ");
    PrintPrefixRingkas(B);

    DeleteX(&B, 'R');
    printf("\nSetelah DeleteX('R')   : ");
    PrintPrefixRingkas(B);
    printf("\n");

    printf("\n=== 6. Uji BuildBalanceTree & IsBalanceTree ===\n");
    printf("Masukkan jumlah node untuk Balanced Tree (misal 5): ");
    scanf("%d", &n);
    BalTree = BuildBalanceTree(n);
    printf("Hasil PrintTreeInden(BalTree):\n");
    PrintTreeInden(BalTree, 0);
    printf("IsBalanceTree(BalTree) : %d\n", IsBalanceTree(BalTree));

    printf("\n=== 7. Uji Binary Search Tree (InsSearch, BSearch, DelBtree) ===\n");
    BST = NIL;
    BST = InsSearch(BST, 'M');
    BST = InsSearch(BST, 'E');
    BST = InsSearch(BST, 'T');
    BST = InsSearch(BST, 'B');
    BST = InsSearch(BST, 'G');
    BST = InsSearch(BST, 'P');
    BST = InsSearch(BST, 'Z');

    printf("BST Awal:\n");
    PrintTreeInden(BST, 0);
    printf("BSearch(BST, 'G') : %d\n", BSearch(BST, 'G'));
    printf("BSearch(BST, 'X') : %d\n", BSearch(BST, 'X'));

    printf("\nSetelah DelBtree(BST, 'E') (simpul biner):\n");
    DelBtree(&BST, 'E');
    PrintTreeInden(BST, 0);

    printf("\nSetelah DelBtree(BST, 'M') (akar biner):\n");
    DelBtree(&BST, 'M');
    PrintTreeInden(BST, 0);

    return 0;
}