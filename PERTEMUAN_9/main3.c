/* File : main3.c */
/* Deskripsi : aplikasi driver ADT list berkait, representasi fisik pointer */
/* NIM/Nama  : 24060125140145 / Joseph Marco Tanuwidjaja*/
/* Tanggal   : 11 November 2026*/

#include <stdio.h>
#include <stdlib.h>
#include "list3.h"

int main() {
    // Kamus
	address A, B, P;
	List3 Senarai;
	List3 L, L1, L2, LConcat, LCopy;
	infotype V;

	// Algoritma
	
	// 1. Uji Tipe Address & List Kait Ganda Manual
	printf("=== 1. Uji Tipe Address List Kait Ganda Manual ===\n");
	A = Alokasi('G');
	B = Alokasi('N');
	
	next(B) = A;
	prev(A) = B;
	printf("info(B)=%c, next(B)->info=%c, prev(A)->info=%c\n", info(B), info(next(B)), info(prev(A)));
	
	First(Senarai) = B;
	PrintList(Senarai);
	printf("\n");

	// 2. Uji CreateList, IsEmptyList, & NbElm
	printf("\n=== 2. Uji CreateList, IsEmptyList, & NbElm ===");
	CreateList(&L);
	printf("\nIsEmptyList(L)? %d", IsEmptyList(L));
	printf("\nNbElm(L)      = %d\n", NbElm(L));

	// 3. Uji InsertVFirst & InsertVLast
	printf("\n=== 3. Uji InsertVFirst & InsertVLast ===");
	InsertVFirst(&L, 'A');
	InsertVFirst(&L, 'M');
	InsertVLast(&L, 'N');
	InsertVLast(&L, 'G');
	InsertVLast(&L, 'A');
	InsertVLast(&L, 'N');
	InsertVLast(&L, 'G');
	PrintList(L); 
	printf("\nIsEmptyList(L)? %d", IsEmptyList(L));
	printf("\nNbElm(L)      = %d\n", NbElm(L));

	// 4. Uji InsertVAfterX & InsertVBeforeX
	printf("\n=== 4. Uji InsertVAfterX & InsertVBeforeX ===");
	printf("\nInsertVAfterX 'M' dengan 'A':");
	InsertVAfterX(&L, 'M', 'A');
	PrintList(L); 

	printf("\nInsertVBeforeX 'M' (First) dengan 'S':");
	InsertVBeforeX(&L, 'M', 'S');
	PrintList(L); 
	printf("\n");

	// 5. Uji SearchX & SearchAllX
	printf("\n=== 5. Uji SearchX & SearchAllX ===");
	SearchX(L, 'N', &P);
	if (P != NIL) {
		printf("\nSearchX 'N' ditemukan info = %c (prev = %c, next = %c)", 
		       info(P), info(prev(P)), info(next(P)));
	}
	printf("\nSearchAllX 'A' : ");
	SearchAllX(L, 'A'); 
	printf("SearchAllX 'Z' : ");
	SearchAllX(L, 'Z'); 

	// 6. Uji UpdateX & Statistik List (CountX, FrekuensiX, CountVocal, CountNG, Modus, MaxMember)
	printf("\n=== 6. Uji UpdateX & Statistik List ===");
	printf("\nUpdateX 'S' menjadi 'K':");
	UpdateX(&L, 'S', 'K');
	PrintList(L); 

	printf("\nCountX('A')     = %d", CountX(L, 'A'));
	printf("\nFrekuensiX('A') = %.2f", FrekuensiX(L, 'A'));
	printf("\nCountVocal(L)   = %d", CountVocal(L));
	printf("\nCountNG(L)      = %d", CountNG(L));
	printf("\nModus(L)        = %c", Modus(L));
	printf("\nMaxMember(L)    = %d\n", MaxMember(L));

	// 7. Uji Invers
	printf("\n=== 7. Uji Invers List ===");
	printf("\nSebelum Invers:");
	PrintList(L);
	Invers(&L);
	printf("\nSesudah Invers:");
	PrintList(L);
	Invers(&L); // kembalikan ke urutan semula
	printf("\nInvers kembali:");
	PrintList(L);
	printf("\n");

	// 8. Uji DeleteVFirst, DeleteVLast, DeleteVAfterX, DeleteVBeforeX, DeleteX, DeleteAllX
	printf("\n=== 8. Uji Operasi Penghapusan ===");
	DeleteVFirst(&L, &V);
	printf("\nDeleteVFirst menghapus : %c", V);
	PrintList(L); 

	DeleteVLast(&L, &V);
	printf("\nDeleteVLast menghapus  : %c", V);
	PrintList(L); (&L, 'M', &V);
	printf("\nDeleteVAfterX setelah 'M' menghapus : %c", V);
	PrintList(L); 

	DeleteVBeforeX(&L, 'G', &V);
	printf("\nDeleteVBeforeX sebelum 'G' menghapus : %c", V);
	PrintList(L); 

	printf("\nDeleteX 'G':");
	DeleteX(&L, 'G');
	PrintList(L); 

	printf("\nDeleteAllX 'A':");
	DeleteAllX(&L, 'A');
	PrintList(L); 
	printf("\n");

	// 9. Uji CopyList, SplitList, & ConcatList
	printf("\n=== 9. Uji CopyList, SplitList, & ConcatList ===");
	InsertVLast(&L, 'D');
	InsertVLast(&L, 'I');
	InsertVLast(&L, 'P');
	printf("\nList L saat ini:");
	PrintList(L); 

	CopyList(L, &LCopy);
	printf("\nHasil CopyList L ke LCopy:");
	PrintList(LCopy);

	SplitList(L, &L1, &L2);
	printf("\nHasil SplitList L -> L1:");
	PrintList(L1); 
	printf("\nHasil SplitList L -> L2:");
	PrintList(L2); 

	ConcatList(L1, L2, &LConcat);
	printf("\nHasil ConcatList L1 dan L2 -> LConcat:");
	PrintList(LConcat); 
	printf("\n");

    return 0;
}