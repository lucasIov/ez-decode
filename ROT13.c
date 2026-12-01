#include <stdio.h>
#include <stdlib.h>

char applyShift(char current, char shift) {
    int isLower = 0;
    if (current >= 'a' && current <= 'z') {
        current = current - 32;
        isLower = 1;
    }
    if (current < 'A' || current > 'Z') return current; // non-alphabetic characters are not shifted
    return (current - 'A' + shift) % 26 + (isLower ? 'a' : 'A');
}

int main( int argc, char *argv[] ) {
    if (argc != 2) {
        puts("Usage: rot13 <string>");
        return 1;
    }

    char *input = argv[1];

    for (int i = 0; input[i] != '\0'; i++) {
        char shiftedChar = applyShift(input[i], 13);
        putchar(shiftedChar);
    }

    putchar('\n');
    return 0;
}
