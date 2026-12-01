#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

char applyShift(char current, char shift) {
    bool isLower = false;
    if (current >= 'a' && current <= 'z') {
        current = current - 32;
        isLower = true;
    }
    if (current < 'A' || current > 'Z') return current; // non-alphabetic characters are not shifted
    char r = (current - (char)'A' + shift) % 26 + (isLower ? 'a' : 'A');
    return r;
}

char encodeChar(char plainChar, char keyChar) {
    // Normalize keyChar to 0-25 range
    char keyShift = 0;
    if (keyChar >= 'a' && keyChar <= 'z') keyShift = keyChar - 'a';
    else if (keyChar >= 'A' && keyChar <= 'Z') keyShift = keyChar - 'A';
    else return plainChar; // Non-alphabetic key characters are ignored

    return applyShift(plainChar, keyShift);
}

char *encode(char *input, char *key, int keyOff) {
    char *output = (char *)malloc(strlen(input) + 1);
    if (output == NULL) {
        puts("Memory allocation failed");
        return NULL;
    }

    int keySize = strlen(key) - 1;

    char c = 0;
    for (int i = 0; input[i]; i++) {
        c = input[i];
        if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'))) {
            output[i] = c;
            // printf("     %c\n", c);
            continue;
        }
        char shiftedChar = encodeChar(c, key[keyOff]);
        output[i] = shiftedChar;
        // printf("%c -> %c = %c\n", key[keyOff], c, shiftedChar);

        keyOff++;
        if (keyOff > keySize) keyOff = 0;
    }
    output[strlen(input)] = '\0';

    return output;
}

char decodeChar(char cipherChar, char keyChar) {
    // Normalize keyChar to 0-25 range
    char keyShift = 0;
    if (keyChar >= 'a' && keyChar <= 'z') keyShift = keyChar - 'a';
    else if (keyChar >= 'A' && keyChar <= 'Z') keyShift = keyChar - 'A';
    else return cipherChar; // Non-alphabetic key characters are ignored

    // To decode, we shift backwards
    char reverseShift = (26 - keyShift) % 26;
    return applyShift(cipherChar, reverseShift);
}

char *decode(char *input, char *key, int keyOff) {
    char *output = (char *)malloc(strlen(input) + 1);
    if (output == NULL) {
        puts("Memory allocation failed");
        return NULL;
    }

    int keySize = strlen(key) - 1;

    char c = 0;
    for (int i = 0; input[i]; i++) {
        c = input[i];
        if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z'))) {
            output[i] = c;
            // printf("     %c\n", c);
            continue;
        }
        char shiftedChar = decodeChar(c, key[keyOff]);
        output[i] = shiftedChar;
        // printf("%c -> %c = %c\n", key[keyOff], c, shiftedChar);

        keyOff++;
        if (keyOff > keySize) keyOff = 0;
    }
    output[strlen(input)] = '\0';

    return output;
}

int main( int argc, char *argv[] ) {
    if (argc != 3) {
        puts("Usage: vigenere <(-)key> <string>");
        puts("  If key starts with '-', decode instead of encode");
        return 1;
    }

    bool action = argv[1][0] == '-' ? false : true;
    char *key = argv[1] + (action ? 0 : 1);
    char *input = argv[2];

    char *output = action ? encode(input, key, 0) : decode(input, key, 0);
    if (output == NULL) return 1;

    puts(output);

    free(output);
    return 0;
}


