#include "TextUserInterface.h"

void slowPrint(char* text, long delay_ms) {
    struct timespec ts;
    long nanoseconds = delay_ms * 1000000;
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

void delay(long milliseconds) {
    if (milliseconds <= 0) return;
    
    struct timespec ts;
    long total_nanoseconds = milliseconds * 1000000L;
    ts.tv_sec = total_nanoseconds / 1000000000L;
    ts.tv_nsec = total_nanoseconds % 1000000000L;
    
    nanosleep(&ts, NULL);
}

int is_braille(unsigned char c) {
    return (c >= 0xE2 && c <= 0xEF); 
}

void print_minion_art(char* filename) {
    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf(COLOR_RED "Error: Gagal membuka file ASCII art '%s'\n" COLOR_RESET, filename);
        return;
    }

    char line[1024];
    
    // Baca file baris per baris
    while (fgets(line, sizeof(line), file)) {
        
        // Deteksi sederhana: Apakah baris ini bagian dari Minion atau Teks?
        // Jika baris mengandung karakter '%' atau '#', itu pasti tulisan GRODDIT.
        int is_text_art = 0;
        for (int i = 0; line[i] != '\0'; i++) {
            if (line[i] == '%' || line[i] == '#') {
                is_text_art = 1;
                break;
            }
        }

        if (is_text_art) {
            // --- LOGIKA WARNA UNTUK TULISAN GRODDIT ---
            for (int i = 0; line[i] != '\0'; i++) {
                char c = line[i];
                if (c == '%') {
                    printf(COLOR_YELLOW "%c", c);
                } else if (c == '#') {
                    printf(COLOR_BLUE "%c", c);
                } else {
                    printf(COLOR_RESET "%c", c);
                }
            }
        } else {
            // --- LOGIKA WARNA UNTUK MINION (UNICODE) ---
            // Kita warnai seluruh baris Minion dengan KUNING
            // kecuali kita mau lebih detail (susah dengan Unicode Braille)
            
            printf(COLOR_YELLOW); // Set warna kuning untuk Minion
            printf("%s", line);   // Cetak seluruh baris
            printf(COLOR_RESET);  // Reset warna
        }
    }
    
    fclose(file);
    printf(COLOR_RESET "\n");
}