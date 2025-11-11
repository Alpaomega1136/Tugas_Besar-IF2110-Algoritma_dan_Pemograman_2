#ifndef __TEXTUSERINTERFACE_H__
#define __TEXTUSERINTERFACE_H__
#include <stdio.h>
#include <time.h>

// ANSI color codes
#define COLOR_YELLOW "\x1b[93m" 
#define COLOR_RED    "\x1b[91m" 
#define COLOR_RESET  "\x1b[0m"
#define COLOR_GREEN  "\x1b[92m" 
#define COLOR_CYAN   "\x1b[96m"
// ANSI style codes
#define STYLE_BOLD   "\x1b[1m"
/*
 * Mencetak string ke layar secara perlahan,
 * satu karakter per satu, dengan jeda antar karakter.
 * delay_ms: jeda dalam milidetik
 */
void slow_print(char* text, long delay_ms);

#endif