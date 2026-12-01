/* File : list3.c */
/* Deskripsi : realisasi body ADT list berkait ganda representasi fisik pointer */
/* NIM/Nama  : 24060125140145 / Joseph Marco Tanuwidjaja*/
/* Tanggal   : 11 November 2026*/
#include <stdio.h>
#include <stdlib.h>
#include "list3.h"

/* Function Alokasi(E:infotype)->address
{mengembalikan alamat elemen E bila berhasil, Nil bila gagal} */
address Alokasi(infotype E) //representasi fisik fungsi
{	//kamus lokal
	address P;
	//algoritma
	P = (address) malloc(sizeof(Elm)); 
	if (P != NIL) { // jika alokasi memori berhasil, inisialisasi info, prev, dan next
		info(P) = E;
		prev(P) = NIL;
		next(P) = NIL;
	}
	return P;
}

/* procedure Dealokasi (input/output P:address) */
void Dealokasi (address *P)
{	//kamus lokal

	//algoritma
	if (*P != NIL) { // jika pointer P menunjuk ke alamat yang valid
		prev(*P) = NIL;
		next(*P) = NIL;
		free(*P);
	}
	*P = NIL;
}

/********** PEMBUATAN LIST KOSONG ***********/
/* Procedure CreateList(output L:List3) */
void CreateList (List3 *L)
{	//kamus lokal

	//algoritma
	First(*L) = NIL;
}

/****************** TEST LIST KOSONG ******************/
/* function IsEmptyList(L:List3) --> boolean */
boolean IsEmptyList (List3 L)
{	//kamus lokal

    //algoritma
    if (First(L) == NIL) { // jika First tidak menunjuk ke elemen manapun (kosong)
        return true;
    } else { // jika list memiliki minimal satu elemen
        return false;
    }
}

/*PENELUSURAN*/
/*procedure PrintList(input L:List3) */
void PrintList(List3 L)
{	//kamus lokal
    address P;
    //algoritma
    P = First(L);
    if (P != NIL) { // jika list tidak kosong
        printf("\nElemen = ");
        do { // telusuri dan cetak setiap elemen sampai kembali ke First(L)
            printf("\t%c", info(P));
            P = next(P);
        } while (P != First(L) && P != NIL);
    } else { // jika list kosong
        printf("\nList Kosong");
    }
}

/*function NbElm(L:List3) --> integer */
int NbElm(List3 L)
{	//kamus lokal
	address P;
	int n;
	//algoritma
	n = 0;
	P = First(L);
	while (P != NIL) { // telusuri seluruh elemen sampai akhir list (NIL)
		n = n + 1;
		P = next(P);
	}
	return n;
}

/******* PENAMBAHAN ELEMEN LIST ********/
/* Procedure InsertVFirst(input/output L:List3, input V:infotype ) */
void InsertVFirst(List3 *L, infotype V )
{	//kamus lokal
	address P;
	//algoritma
	P = Alokasi(V);
	if (P != NIL) { // jika alokasi elemen baru berhasil
		if (IsEmptyList(*L)) { // kasus list kosong: P langsung menjadi elemen pertama
			First(*L) = P;
		} else { // kasus list tidak kosong: kaitkan P di depan First(*L)
			next(P) = First(*L);
			prev(First(*L)) = P;
			First(*L) = P;
		}
	}
}

/*Procedure InsertVLast(input/output L:List3, input V:infotype ) */
void InsertVLast(List3 *L, infotype V )
{	//kamus lokal
	address P, Last;
	//algoritma
	P = Alokasi(V);
	if (P != NIL) { // jika alokasi elemen baru berhasil
		if (IsEmptyList(*L)) { // kasus list kosong: P menjadi elemen pertama
			First(*L) = P;
		} else { // kasus list tidak kosong: cari elemen terakhir (Last)
			Last = First(*L);
			while (next(Last) != NIL) { // telusuri hingga elemen terakhir
				Last = next(Last);
			}
			next(Last) = P;
			prev(P) = Last;
		}
	}
}

/******* PENGHAPUSAN ELEMEN ********/
/*Procedure DeleteVFirst(input/output L:List3, output V:infotype ) */
void DeleteVFirst(List3 *L, infotype *V)
{	//kamus lokal
	address P;
	//algoritma
	if (!IsEmptyList(*L)) { // jika list tidak kosong
		P = First(*L);
		*V = info(P);
		if (next(P) == NIL) { // jika hanya ada 1 elemen, list menjadi kosong
			First(*L) = NIL;
		} else { // jika lebih dari 1 elemen, majukan First dan putus prev dari First baru
			First(*L) = next(P);
			prev(First(*L)) = NIL;
		}
		Dealokasi(&P);
	} else { // jika list kosong, beri nilai default '#'
		*V = '#';
	}
}

/*Procedure DeleteVLast(input/output L:List3, output V:infotype ) */
void DeleteVLast(List3 *L, infotype *V)
{	//kamus lokal
	address Last;
	//algoritma
	if (!IsEmptyList(*L)) { // jika list tidak kosong
		Last = First(*L);
		while (next(Last) != NIL) { // cari elemen terakhir
			Last = next(Last);
		}
		*V = info(Last);
		if (prev(Last) == NIL) { // jika Last adalah satu-satunya elemen (First)
			First(*L) = NIL;
		} else { // jika lebih dari 1 elemen, putus kaitan next dari elemen sebelum Last
			next(prev(Last)) = NIL;
		}
		Dealokasi(&Last);
	} else { // jika list kosong, beri nilai default '#'
		*V = '#';
	}
}

/*Procedure DeleteX(input/output L:List3, input X:infotype) */
void DeleteX(List3 *L, infotype X)
{	//kamus lokal
	address P;
	infotype temp;
	//algoritma
	if (!IsEmptyList(*L)) { // jika list tidak kosong
		SearchX(*L, X, &P);
		if (P != NIL) { // jika elemen bernilai X ditemukan
			if (P == First(*L)) { // jika X berada di elemen pertama
				DeleteVFirst(L, &temp);
			} else if (next(P) == NIL) { // jika X berada di elemen terakhir
				DeleteVLast(L, &temp);
			} else { // jika X berada di tengah list, hubungkan prev(P) dengan next(P)
				next(prev(P)) = next(P);
				prev(next(P)) = prev(P);
				Dealokasi(&P);
			}
		}
	}
}

/*** PENCARIAN ***/
/*Procedure SearchX(input L:List3, input X:infotype, output A:address ) */
void SearchX(List3 L, infotype X, address *A)
{	//kamus lokal
	address P;
	//algoritma
	*A = NIL;
	P = First(L);
	while (P != NIL && *A == NIL) { // telusuri list selama belum mencapai akhir dan X belum ketemu
		if (info(P) == X) { // jika elemen bernilai X ditemukan
			*A = P;
		} else { // jika belum cocok, lanjut ke elemen berikutnya
			P = next(P);
		}
	}
}

/*** MANIPULASI ELEMEN LIST ***/
/*Procedure UpdateX(input/output L:List3, input X:infotype, input Y:infotype) */
void UpdateX(List3 *L, infotype X, infotype Y)
{	//kamus lokal
	address Q;
	//algoritma
	SearchX(*L, X, &Q);
	if (Q != NIL) { // jika elemen X ditemukan, ubah infonya menjadi Y
		info(Q) = Y;
	}
}

/*Procedure Invers(input/output L:List3) */
void Invers(List3 *L)
{	//kamus lokal
	address Curr, Temp;
	//algoritma
	if (!IsEmptyList(*L) && next(First(*L)) != NIL) { // jika list memiliki lebih dari 1 elemen
		Curr = First(*L);
		Temp = NIL;
		while (Curr != NIL) { // tukar pointer prev dan next pada setiap elemen
			Temp = prev(Curr);
			prev(Curr) = next(Curr);
			next(Curr) = Temp;
			Curr = prev(Curr); // maju ke elemen berikutnya (yang sekarang berada di prev(Curr))
		}
		if (Temp != NIL) { // perbarui First(*L) ke elemen terakhir yang lama
			First(*L) = prev(Temp);
		}
	}
}

/*********** SOAL TAMBAHAN, DIKERJAKAN BILA LUANG *****************/
/*Procedure InsertVAfterX(input/output L:List3, input X:infotype, input V:infotype ) */
void InsertVAfterX(List3 *L, infotype X, infotype V)
{	//kamus lokal
	address Prec, P;
	//algoritma
	if (!IsEmptyList(*L)) { // jika list tidak kosong
		SearchX(*L, X, &Prec);
		if (Prec != NIL) { // jika elemen bernilai X ditemukan
			P = Alokasi(V);
			if (P != NIL) { // jika alokasi berhasil, sisipkan P sesudah Prec
				next(P) = next(Prec);
				prev(P) = Prec;
				if (next(Prec) != NIL) { // jika Prec bukan elemen terakhir, kaitkan prev dari suksesornya ke P
					prev(next(Prec)) = P;
				}
				next(Prec) = P;
			}
		}
	}
}

/*Procedure InsertVBeforeX(input/output L:List3, input X:infotype, input V:infotype ) */
void InsertVBeforeX(List3 *L, infotype X, infotype V)
{	//kamus lokal
	address Target, P;
	//algoritma
	if (!IsEmptyList(*L)) { // jika list tidak kosong
		SearchX(*L, X, &Target);
		if (Target != NIL) { // jika elemen bernilai X ditemukan
			if (Target == First(*L)) { // jika X berada di elemen pertama, gunakan InsertVFirst
				InsertVFirst(L, V);
			} else { // jika X bukan elemen pertama, sisipkan P di antara prev(Target) dan Target
				P = Alokasi(V);
				if (P != NIL) {
					next(P) = Target;
					prev(P) = prev(Target);
					next(prev(Target)) = P;
					prev(Target) = P;
				}
			}
		}
	}
}

/*Procedure DeleteVAfterX(input/output L:List3, input X:infotype, output V:infotype ) */
void DeleteVAfterX(List3 *L, infotype X, infotype *V)
{	//kamus lokal
	address Prec, PDel;
	//algoritma
	*V = '#';
	if (!IsEmptyList(*L)) { // jika list tidak kosong
		SearchX(*L, X, &Prec);
		if (Prec != NIL && next(Prec) != NIL) { // jika X ditemukan dan memiliki elemen sesudahnya
			PDel = next(Prec);
			*V = info(PDel);
			next(Prec) = next(PDel);
			if (next(PDel) != NIL) { // jika PDel bukan elemen terakhir, sambungkan prev suksesornya ke Prec
				prev(next(PDel)) = Prec;
			}
			Dealokasi(&PDel);
		}
	}
}

/*Procedure DeleteVBeforeX(input/output L:List3, input X:infotype, output V:infotype ) */
void DeleteVBeforeX(List3 *L, infotype X, infotype *V)
{	//kamus lokal
	address Target, PDel;
	//algoritma
	*V = '#';
	if (!IsEmptyList(*L)) { // jika list tidak kosong
		SearchX(*L, X, &Target);
		if (Target != NIL && prev(Target) != NIL) { // jika X ditemukan dan memiliki elemen sebelumnya
			PDel = prev(Target);
			if (PDel == First(*L)) { // jika elemen sebelum X adalah First, hapus dengan DeleteVFirst
				DeleteVFirst(L, V);
			} else { // jika bukan First, lepaskan PDel menggunakan kaitan prev dan next
				*V = info(PDel);
				next(prev(PDel)) = Target;
				prev(Target) = prev(PDel);
				Dealokasi(&PDel);
			}
		}
	}
}

/*function CountX(L:List3, X:infotype) -> integer */
int CountX(List3 L, infotype X)
{	//kamus lokal
	address P;
	int n;
	//algoritma
	n = 0;
	P = First(L);
	while (P != NIL) { // telusuri list sampai akhir
		if (info(P) == X) { // jika nilai elemen sama dengan X
			n = n + 1;
		}
		P = next(P);
	}
	return n;
}

/*function FrekuensiX(L:List3, X:infotype) -> real */
float FrekuensiX(List3 L, infotype X)
{	//kamus lokal

	//algoritma
	if (IsEmptyList(L)) { // jika list kosong, frekuensi adalah 0
		return 0;
	} else { // hitung rasio kemunculan X terhadap total elemen
		return (float) CountX(L, X) / NbElm(L);
	}
}

/*function MaxMember(L:List3) -> integer */
int MaxMember(List3 L)
{	//kamus lokal

	//algoritma
	if (IsEmptyList(L)) { // jika list kosong, kembalikan 0
		return 0;
	} else { // hitung kemunculan dari karakter Modus
		return CountX(L, Modus(L));
	}
}

/*function Modus(L:List3) -> character */
char Modus(List3 L)
{	//kamus lokal
	address P;
	char hasil;
	int maks, n;
	//algoritma
	hasil = '#';
	maks = 0;
	P = First(L);
	while (P != NIL) { // telusuri seluruh elemen list
		n = CountX(L, info(P));
		if (n > maks) { // bila sama banyak, yang muncul lebih dulu yang diambil
			maks = n;
			hasil = info(P);
		}
		P = next(P);
	}
	return hasil;
}

/*function CountVocal(L:List3) -> integer */
int CountVocal(List3 L)
{	//kamus lokal
	address P;
	int n;
	char c;
	//algoritma
	n = 0;
	P = First(L);
	while (P != NIL) { // telusuri seluruh elemen list
		c = info(P);
		if (c >= 'a' && c <= 'z') {
			c = c - 32; // ubah ke huruf kapital
		}
		if (c == 'A' || c == 'I' || c == 'U' || c == 'E' || c == 'O') { // jika huruf vokal
			n = n + 1;
		}
		P = next(P);
	}
	return n;
}

/*function CountNG(L:List3) -> integer */
int CountNG(List3 L)
{	//kamus lokal
	address P;
	int n;
	//algoritma
	n = 0;
	P = First(L);
	while (P != NIL) { // telusuri elemen list hingga akhir
		if (next(P) != NIL) { // pastikan masih ada elemen sesudah P
			if ((info(P) == 'N' || info(P) == 'n') && 
			    (info(next(P)) == 'G' || info(next(P)) == 'g')) { // jika pasangan berurutan adalah N dan G
				n = n + 1;
			}
		}
		P = next(P);
	}
	return n;
}

/*Procedure SearchAllX(input L:List3, input X:infotype) */
void SearchAllX(List3 L, infotype X)
{	//kamus lokal
	address P;
	int pos;
	boolean found;
	//algoritma
	pos = 1;
	found = false;
	P = First(L);
	while (P != NIL) { // periksa posisi setiap elemen dari awal hingga akhir
		if (info(P) == X) { // jika elemen bernilai X ditemukan
			if (found) {
				printf(",");
			}
			printf("%d", pos);
			found = true;
		}
		pos = pos + 1;
		P = next(P);
	}
	if (!found) { // jika tidak ditemukan sama sekali, tampilkan 0
		printf("0");
	}
	printf("\n");
}

/*Procedure DeleteAllX(input/output L:List3, input X:infotype) */
void DeleteAllX(List3 *L, infotype X)
{	//kamus lokal
	address P;
	//algoritma
	SearchX(*L, X, &P);
	while (P != NIL) { // ulangi penghapusan selama elemen bernilai X masih ada di dalam list
		DeleteX(L, X);
		SearchX(*L, X, &P);
	}
}

/*OPERASI BANYAK LIST*/
/*Procedure ConcatList(input L1:List3, input L2:List3, output L:List3) */
void ConcatList(List3 L1, List3 L2, List3 *L)
{	//kamus lokal
	address P;
	//algoritma
	CreateList(L);
	P = First(L1);
	while (P != NIL) { // salin seluruh elemen L1 ke L
		InsertVLast(L, info(P));
		P = next(P);
	}
	P = First(L2);
	while (P != NIL) { // sambungkan seluruh elemen L2 ke akhir L
		InsertVLast(L, info(P));
		P = next(P);
	}
}

/*Procedure SplitList(input L:List3, output L1:List3, output L2:List3) */
void SplitList(List3 L, List3 *L1, List3 *L2)
{	//kamus lokal
	address P;
	int n, mid, i;
	//algoritma
	CreateList(L1);
	CreateList(L2);
	n = NbElm(L);
	mid = (n + 1) / 2; // jika ganjil, kelebihan 1 elemen masuk ke L1
	P = First(L);
	i = 1;
	while (P != NIL) { // bagi elemen L ke L1 dan L2
		if (i <= mid) { // separuh pertama dimasukkan ke L1
			InsertVLast(L1, info(P));
		} else { // separuh sisanya dimasukkan ke L2
			InsertVLast(L2, info(P));
		}
		i = i + 1;
		P = next(P);
	}
}

/*Procedure CopyList(input L1:List3, output L2:List3) */
void CopyList(List3 L1, List3 *L2)
{	//kamus lokal
	address P;
	//algoritma
	CreateList(L2);
	P = First(L1);
	while (P != NIL) { // salin setiap elemen L1 ke L2
		InsertVLast(L2, info(P));
		P = next(P);
	}
}