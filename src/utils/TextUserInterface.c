#include "TextUserInterface.h"

void slow_print(char* text, long delay_ms) {
    struct timespec ts;
    long nanoseconds = delay_ms * 1000000; // Konversi milidetik ke nanodetik
    ts.tv_sec = nanoseconds / 1000000000;
    ts.tv_nsec = nanoseconds % 1000000000;

    int i = 0;
    while (text[i] != '\0') {
        putchar(text[i]);
        fflush(stdout);
        nanosleep(&ts, NULL);
        i++;
    }
    putchar('\n');
}