#ifndef __TEXTUSERINTERFACE_H__
#define __TEXTUSERINTERFACE_H__
#include <stdio.h>
#include <time.h>
#include <string.h>

// Warna Teks
#define COLOR_RESET   "\x1b[0m"
#define COLOR_BLACK   "\x1b[30m"
#define COLOR_RED     "\x1b[31m"
#define COLOR_GREEN   "\x1b[32m"
#define COLOR_YELLOW  "\x1b[33m" 
#define COLOR_BLUE    "\x1b[34m" 
#define COLOR_MAGENTA "\x1b[35m"
#define COLOR_CYAN    "\x1b[36m"
#define COLOR_WHITE   "\x1b[37m"
#define COLOR_GRAY    "\x1b[90m" 
#define COLOR_LIGHT_BLUE "\x1b[94m"

// Warna Background (jika dibutuhkan)
#define BG_BLACK      "\x1b[40m"
#define BG_RED        "\x1b[41m"
#define BG_GREEN      "\x1b[42m"
#define BG_YELLOW     "\x1b[43m"
#define BG_BLUE       "\x1b[44m"
#define BG_MAGENTA    "\x1b[45m"
#define BG_CYAN       "\x1b[46m"
#define BG_WHITE      "\x1b[47m"

// Gaya Teks
#define STYLE_BOLD    "\x1b[1m"
#define STYLE_UNDERLINE "\x1b[4m"
#define STYLE_RESET_BOLD "\x1b[22m" 
#define STYLE_RESET_UNDERLINE "\x1b[24m" 

/*
 * Mencetak string ke layar secara perlahan,
 * satu karakter per satu, dengan jeda antar karakter.
 * delay_ms: jeda dalam milidetik
 */
void slowPrint(char* text, long delay_ms);

/*
 * Menjeda eksekusi program selama beberapa milidetik.
 * Fungsi universal yang bisa dipanggil dari mana saja.
 */
void delay(long milliseconds);

int is_braille(unsigned char c);

/*
 * Mencetak ASCII art minion dari file dengan pewarnaan.
 * filename: nama file yang berisi ASCII art
 */
void print_minion_art(char* filename);

#endif