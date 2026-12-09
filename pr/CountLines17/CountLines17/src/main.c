#include <stdio.h>

int main(void) {
    FILE* file;
    int ch;
    int last = -1;
    int lines = 0;

    file = fopen("input.txt", "r");

    if (file == NULL) {
        printf("Ne vdalosya vidkryty fayl input.txt.\n");
        return 1;
    }

    while ((ch = fgetc(file)) != EOF) {
        if (ch == '\n') {
            lines++;
        }
        last = ch;
    }

    if (last != -1 && last != '\n') {
        lines++;
    }

    fclose(file);

    printf("Kilkist ryadkiv u fayli: %d\n", lines);

    return 0;
}
