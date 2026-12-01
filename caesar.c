#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

char applyShift(char current, char shift) {
    bool isLower = false;
    if (current >= 'a' && current <= 'z') {
        // convert to uppercase
        current = current - 32;
        isLower = true;
    }
    if (current < 'A' || current > 'Z') return current; // non-alphabetic characters are not shifted
    return (current - 'A' + shift) % 26 + (isLower ? 'a' : 'A');
}

int main( int argc, char *argv[] ) {
    // usage: cesar <shift> <string>
    if (argc != 3) {
        puts("Usage: cesar <shift> <string>");
        return 1;
    }

    bool isNegative = false; // default to positive shift
    if (argv[1][0] == '-') {
        isNegative = true;
        argv[1]++; // skip the '-' sign
    }
    int shift = atoi(argv[1]) % 26;
    char *input = argv[2];

    if (isNegative) shift = 26 - shift;

    for (int i = 0; input[i] != '\0'; i++) {
        char shiftedChar = applyShift(input[i], shift);
        putchar(shiftedChar);
    }

    putchar('\n');
    return 0;
}
