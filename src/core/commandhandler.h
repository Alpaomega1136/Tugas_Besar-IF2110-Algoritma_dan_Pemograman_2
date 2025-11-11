#ifndef __COMMANDHANDLER_H__
#define __COMMANDHANDLER_H__

#include "adt/mesinkata.h"
#include "adt/boolean.h"
#include "utils/string.h"
#include "utils/TextUserInterface.h"

/*
 * Ini adalah "Tipe Data" untuk semua fungsi yang menangani perintah.
 * Setiap fungsi akan menerima buffer perintah dan jumlah katanya.
 */
typedef void (*CommandHandlerFunc)(Word* buffer, int word_count);

typedef struct {
    char* command_name;
    CommandHandlerFunc function;
} CommandMapping;

/*
 * Fungsi utama untuk memproses perintah.
 * Ia akan mencari perintah di 'buffer[0]' dan memanggil
 * fungsi yang sesuai.
 * Mengembalikan 'true' jika program harus terus berjalan,
 * 'false' jika perintahnya adalah "exit".
 */
boolean process_command(Word* buffer, int word_count);

#endif