#include "main.h"
extern const char* CONFIG_BASE_PATH;

int main() {
    slowPrint(COLOR_CYAN STYLE_BOLD"Selamat datang di Groddit!"COLOR_RESET, 100);
    Word command_buffer[20]; 
    int word_count;
    char fullPath[250];

    boolean folderLoaded = false;
    char folderPath[100];
    while(!folderLoaded){ 
        delay(500);
        printf(COLOR_YELLOW "Masukkan folder konfigurasi untuk dimuat: " COLOR_RESET);
        STARTWORD();
        word_count = 0;
        delay(1000);

        if (EndWord){
            printf(COLOR_RED"Folder tidak boleh kosong. Silakan coba lagi.\n"COLOR_RESET);
            continue;
        }

        while (!EndWord) {
            if (word_count < 20) { 
                command_buffer[word_count] = currentWord; 
                word_count++;
            }
            ADVWORD();
        }

        if (word_count > 1) {
            printf(COLOR_RED "Input tidak valid. Harap masukkan HANYA satu nama folder.\n" COLOR_RESET);
        } else {
            wordToCString(command_buffer[0], folderPath);
            conCatPath(fullPath, CONFIG_BASE_PATH, folderPath);
            struct stat info;
            if (stat(fullPath, &info) == 0 && S_ISDIR(info.st_mode)) {
                printf(COLOR_GREEN "File konfigurasi '%s' berhasil dimuat!\n" COLOR_RESET, folderPath);
                folderLoaded = true; 
            } else {
                printf(COLOR_RED "Folder '%s' tidak ditemukan atau tidak valid. Silakan coba lagi.\n" COLOR_RESET, folderPath);
            }
        }
    }
    loadAllConfig(fullPath);
    initSearchTries();
    rebuildSearchTries();
    initLoginState(&loginState);

    // Program Menu Utama
    boolean running = true;
    print_minion_art("Data/ascii-art.txt");
    while(running){
        delay(1000);
        printf("\n"COLOR_YELLOW">> "COLOR_RESET);

        word_count = 0;
        STARTWORD();

        if (EndWord) {
            continue;
        }

        while (!EndWord) {
            if (word_count < 20) {
                command_buffer[word_count] = currentWord;
                word_count++;
            }
            ADVWORD();
        }

        running = processCommand(command_buffer, word_count);
    }

    slowPrint(COLOR_CYAN STYLE_BOLD"Anda telah keluar dari program Groddit. Sampai jumpa lagi!", 100);
    return 0;
}