#include "commandhandler.h"

// Contoh fungsi
static void handle_test_angka(Word* buffer, int word_count) {
    printf(COLOR_CYAN "Mulai tes angka:\n" COLOR_RESET);
    for (int i = 1; i < word_count; i++) {
        printf("  Kata ke-%d: ", i);
        if(IsInteger(buffer[i])){
            printf(COLOR_GREEN "nilai integer -> %d\n" COLOR_RESET, WordToInteger(buffer[i], 0));
        } else {
            char tempStr[100];
            WordToCString(buffer[i], tempStr);
            printf(COLOR_YELLOW "string -> %s\n" COLOR_RESET, tempStr);
        }
    }
}

static CommandMapping command_map[] = {
    {"TEST_ANGKA", handle_test_angka} // fungsi contoh
    // {"REGISTER", handle_register},
    // {"LOGIN", handle_login},
    // {"POST", handle_post},
    // ... 
};


static const int num_commands = sizeof(command_map) / sizeof(CommandMapping);

boolean process_command(Word* buffer, int word_count) {
    if (word_count == 0) {
        return true; // Input kosong, lanjut
    }

    Word command = buffer[0]; // Perintah selalu kata pertama

    if (StrCompare(command, "QUIT")) {
        return false; // Sinyal untuk berhenti
    }

    if(StrCompare(command, "HELP")) {
        printf(COLOR_YELLOW STYLE_BOLD "Perintah yang tersedia:\n" COLOR_RESET);
        for (int i = 0; i < num_commands; i++) {
            printf("  - " COLOR_YELLOW "%s\n" COLOR_RESET, command_map[i].command_name);
        }
        printf("  - " COLOR_YELLOW "HELP\n" COLOR_RESET);
        printf("  - " COLOR_YELLOW "QUIT\n" COLOR_RESET);
        
        return true;
    }

    // Cari perintah di dalam "map"
    for (int i = 0; i < num_commands; i++) {
        if (StrCompare(command, command_map[i].command_name)) {
            command_map[i].function(buffer, word_count);
            return true; 
        }
    }

    // Jika loop selesai tanpa menemukan perintah
    char temp[100];
    WordToCString(command, temp);
    printf(COLOR_RED STYLE_BOLD "Perintah '" COLOR_YELLOW "%s" COLOR_RED "' tidak dikenal.\n" COLOR_RESET, temp);
    printf("Ketik " COLOR_YELLOW "'HELP'" COLOR_RESET " untuk daftar perintah yang tersedia.\n");
    return true; 
}