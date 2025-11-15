#include <stdio.h>
#include "mesinkarakter.h"

char currentChar;
boolean EOP;

void START() {
    ADV();
}

void ADV() {
    int c = getchar();
    if (c == EOF) {
        currentChar = MARK;
        EOP = true;
    } else {
        currentChar = (char)c;
        EOP = (currentChar == MARK);
    }
}
