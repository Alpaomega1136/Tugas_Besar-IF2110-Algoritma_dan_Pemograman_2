/* File: subgroddit.h */
/* Definisi ADT ListSubgroddit */
/* ADT ini menyimpan data subgroddit (komunitas) */
/* Implementasi menggunakan List Dinamis */

#ifndef __SUBGRODDIT_H__
#define __SUBGRODDIT_H__

#include "adt/boolean.h"
#include "adt/data/post.h" 
#include <stdlib.h> 
#include <stdio.h>


/* Tipe Data Subgroddit menyimpan informasi satu subgroddit, sesuai 'subgroddit.csv'
 */
typedef struct {
    char subgroddit_id[4]; /* ID unik subgroddit (cth: "S001") */
    char name[255];         /* Nama subgroddit (cth: "r/algorithms") */
    ListPost posts;         /* List dinamis yang berisi semua post di dalam subgroddit ini */
} Subgroddit;

/* ADT ListSubgroddit (List Dinamis) tipe ini digunakan untuk menyimpan semua data subgroddit di memori */
/* ADT ListPost (List Berkait) tipe ini digunakan untuk menyimpan semua post. */
typedef struct SubgrodditNode *SubgrodditAddress;
typedef struct SubgrodditNode {
    Subgroddit info;
    SubgrodditAddress next;
} SubgrodditNode;

typedef SubgrodditAddress ListSubgroddit;

/* *** Manajemen Memori *** */
/* Mengirimkan address hasil alokasi sebuah elemen */
/* Jika alokasi berhasil, maka address tidak NIL, dan misalnya menghasilkan p,
   maka INFO(p)=x, NEXT(p)=NIL */
/* Jika alokasi gagal, mengirimkan NIL */
SubgrodditAddress newSubgrodditNode(Subgroddit x);

/* I.S. : list sembarang, capacity > 0 
   F.S. : Terbentuk ListSubgroddit L kosong dengan kapasitas 'capacity'.
          list->buffer teralokasi, list->length = 0, list->capacity = capacity
*/
void CreateListSubgroddit(ListSubgroddit* list);

/* I.S. : list terdefinisi, mungkin penuh
   F.S. : newSub ditambahkan ke elemen terakhir list. list->length bertambah 1.
          ListPost di dalam newSub juga diinisialisasi (oleh implementasi .c).
          (Asumsi list tidak penuh, atau implementasi resize jika diperlukan)
*/
void InsertSubgroddit(ListSubgroddit* list, Subgroddit newSub);

/* I.S. : list terdefinisi, id terdefinisi
   F.S. : Mengembalikan pointer ke Subgroddit jika ditemukan,
          mengembalikan NULL jika tidak ditemukan.
          Sangat penting untuk proses LOAD post.csv.
*/
Subgroddit* getSubgrodditByID(ListSubgroddit* list, char* id);

Subgroddit* getSubgrodditByName(ListSubgroddit* list, char* name);

void addNewSubgroddit(ListSubgroddit* list, char*name);

void displaySubgrodditIDs(ListSubgroddit* list);

void displaySubgrodditNames(ListSubgroddit* list);

#endif