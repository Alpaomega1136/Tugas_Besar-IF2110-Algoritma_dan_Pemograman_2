#include <stdio.h>
#include <time.h>
#include <stdlib.h>
#include "badapple.h"

void playBadApple() {
    char path[256];
    FILE *fp;
    char buffer[4096];

    const int FPS = 15;
    long delay_ms = 1000 / FPS;

    for (int frame = 1; ; frame++) {
        sprintf(path, "Data/badapple_frames/%05d.txt", frame);
        fp = fopen(path, "r");
        if (!fp) {
            break; // video finished
        }

        // Clear screen
        printf("\033[2J\033[H");

        // Print frame content
        while (fgets(buffer, sizeof(buffer), fp)) {
            printf("%s", buffer);
        }
        fclose(fp);

        // Delay between frames
        struct timespec ts;
        ts.tv_sec = 0;
        ts.tv_nsec = delay_ms * 1000000;
        nanosleep(&ts, NULL);
    }
}
