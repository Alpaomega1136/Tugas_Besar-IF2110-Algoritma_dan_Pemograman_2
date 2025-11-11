#include "main.h"
int main() {
    slow_print("================================================================",10);
    slow_print(" Welcome to Algorithm and Programming 2 Course!",10);
    slow_print(" We hope you enjoy the journey of completing this final project.",10);
    slow_print(" Good Luck!",10);
    slow_print("================================================================",10);
    slow_print("⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣀⠀⠤⠤⠤⠀⣀⠀⠀⠀⠀⠀⠀⠀",0);
    slow_print("⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⡠⠐⢉⠴⣚⠉⣙⠢⢄⡤⢞⡂⢀⣐⢄⠀⠀",0);
    slow_print("⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⡔⡤⣞⢁⠊⢀⣀⠐⢿⡄⠰⢁⡀⠈⠺⣦⢡⠀",0);
    slow_print("⠀⠀⠀⠀⠀⠀⠀⠀⠀⢰⣿⣗⣟⡸⠀⠻⡿⠃⢸⣇⢃⠿⠿⠀⠀⣽⢸⠀",0);
    slow_print("⠀⠀⠀⠀⠀⠀⠀⠀⠀⠁⠀⠈⠙⢷⣴⡀⠀⠠⣪⣾⣷⡄⡀⠠⣐⢕⠁⠀",0);
    slow_print("⠀⢰⡦⠀⠀⠀⠀⠀⠀⡇⠀⠀⠀⠀⠙⠲⡖⠓⠉⠁⠈⠉⠒⠀⠈⢸⠀⠀",0);
    slow_print("⢶⣿⣷⣤⢀⣀⡀⠀⠀⣏⡑⠢⢄⠀⠀⠀⠈⠐⠀⠐⠀⠀⠀⠀⠀⡸⡀⠀",0);
    slow_print("⠛⠛⠛⠟⠀⠤⠤⠌⢉⠀⠈⠓⢬⣿⣦⡤⣤⣤⠤⠤⣤⣤⣤⣤⣚⣔⣄⠀",0);
    slow_print("⠀⠀⠀⠀⠀⠀⠀⠀⠀⡇⠀⠀⡤⠂⠀⠀⢀⠤⠤⢄⡨⠔⠒⢍⠉⢁⣯⡆⠀",0);
    slow_print("⠀⠀⠀⠀⠀⠀⠀⠀⠀⡗⢤⡤⣬⠀⠀⠀⢇⠀⠀⠀⠁⠀⠀⡸⢰⣿⣿⡿⠀",0);
    slow_print("⠀⠀⠀⠀⠀⠀⠀⠀⠀⠘⢌⡿⣽⡀⠀⠀⠈⠒⢄⡀⠀⢀⠔⠁⠈⠙⡋⠀⠀",0);
    slow_print("⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠑⠳⢧⣠⣤⣄⣠⣀⣈⣱⡥⠤⠴⠦⠴⠃⠀⠀",0);
    slow_print("⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⢹⣿⣿⠀⣿⣿⣿⣄⠀⠀⠀⠀⠀⠀⠀",0);
    slow_print("⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠙⠉⠉⠀⠈⠉⠉⠉⠀⠀⠀⠀⠀⠀⠀",0);
    slow_print("          \\(^_^)/  You got this!",0);
    slow_print(COLOR_CYAN STYLE_BOLD"Selamat datang di Groddit!"COLOR_RESET, 100);
    Word command_buffer[20]; // Buffer untuk menampung kata (maks 20 kata per perintah)
    int word_count;

    // Program memninta folder konfigurasi sampai valid
    boolean folderLoaded = false;
    char folderPath[100];
    while(!folderLoaded){ 
        printf(COLOR_YELLOW "Masukkan folder konfigurasi untuk dimuat: " COLOR_RESET);
        STARTWORD();
        word_count = 0;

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
            WordToCString(command_buffer[0], folderPath);
            struct stat info;
            if (stat(folderPath, &info) == 0 && S_ISDIR(info.st_mode)) {
                printf(COLOR_GREEN "File konfigurasi '%s' berhasil dimuat!\n" COLOR_RESET, folderPath);
                folderLoaded = true; 
            } else {
                printf(COLOR_RED "Folder '%s' tidak ditemukan atau tidak valid. Silakan coba lagi.\n" COLOR_RESET, folderPath);
            }
        }
    }

    // Program Menu Utama
    boolean running = true;
    while(running){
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

        running = process_command(command_buffer, word_count);
    }

    slow_print(COLOR_CYAN STYLE_BOLD"Anda telah keluar dari program Groddit. Sampai jumpa lagi!", 100);
    return 0;
}