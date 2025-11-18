#ifndef __MESINFILE_H__
#define __MESINFILE_H__

#include "adt/boolean.h"
#include "adt/mesin/mesinkata.h" // Menggunakan 'Word' dari mesinkata
#include <stdio.h>    // Menggunakan 'FILE'

/* State Mesin Kata File */
extern boolean EOP_FILE;        /* Penanda akhir file */
extern Word currentWordFile;   /* Kata yang sedang dibaca */

void START_FILE(FILE* stream);
/* Memulai pembacaan kata dari file yang sudah dibuka (stream)
   I.S. : 'stream' adalah file .csv yang valid dan sudah dibuka (fopen).
          currentWordFile sembarang, EOP_FILE sembarang.
   F.S. : EOP_FILE = true jika file kosong atau hanya berisi newline,
          atau EOP_FILE = false, currentWordFile adalah kata pertama dari file.
*/

void ADVWORD_FILE();
/* Memajukan ke kata berikutnya dalam file .csv
   I.S. : currentWordFile adalah kata yang baru saja dibaca.
   F.S. : currentWordFile adalah kata berikutnya dari file,
          Mungkin EOP_FILE = true jika sudah di akhir file.
   Proses : Akuisisi kata menggunakan procedure internal CopyWordFile,
            yang berhenti di delimiter ',' atau '\n'.
*/

void ADVWORD_UNTIL_NEWLINE();
/* Mengakuisisi sisa baris sebagai satu kata (mengabaikan koma)
   Berguna untuk kolom terakhir di .csv (misal: 'created_at' atau 'content')
   I.S. : currentWordFile adalah kata yang baru saja dibaca.
   F.S. : currentWordFile berisi semua karakter sampai bertemu '\n',
          Mungkin EOP_FILE = true jika sudah di akhir file.
*/

#endif