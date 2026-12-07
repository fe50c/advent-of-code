#include <stdio.h>

#define INFILE "input/4.1"
#define SIZE 32768 // GEQ wc -c INFILE
#define CORPUS 6

int ord(char c) {
    switch (c) {
    case 'r':
        return 1;
    case 'o':
        return 2;
    case 'y':
        return 4;
    case 'g':
        return 8;
    case 'b':
        return 16;
    case 'v':
        return 32;
    case '?':
        return 63;
    default:
        return 0;
    }
}

/*
 * 23980 too high
 */

static char input[SIZE];
static int instructions[SIZE];
static int buf[SIZE];
static int candidate[SIZE];
static int result = 0;
static int bigresult = 0;

static char HELP[SIZE];

void clear() {
    for (int i = 0; i < SIZE; i++) {
        candidate[i] = 63;
    }
}

int fit(int buf[], int length, int candidate[]) {
    int matched;
    for (int pane = 1; pane <= length; pane++) {
        clear();
        for (int i = 0; i < pane; i++) {
            candidate[i] = 63;
        }
        matched = pane;
        // Try fitting with window size <pane>
        for (int i = 0; i < length; i++) {
            if (!(buf[i] & candidate[i % pane]) && buf[i] != 63) {
                goto out;
            }
            candidate[i % pane] &= buf[i];
        }
        break;
    out:
        continue;
    }
    return matched;
}

int main(int argc, char *argv[]) {
    FILE *infile = fopen("../" INFILE, "r");
    if (!infile)
        infile = fopen(INFILE, "r");
    if (argc > 1)
        infile = fopen(argv[1], "r");
    if (!infile) {
        printf("Can't open " INFILE);
        return 1;
    }
    fread(input, sizeof input, 1, infile);
    if (ferror(infile)) {
        printf("Reading input failed");
        return 1;
    } else if (!feof(infile)) {
        printf("Input larger than SIZE (%i)", SIZE);
        return 1;
    }
    fclose(infile);

    int j = 0;
    for (int i = 0; i < SIZE; i++) {
        if (!input[i]) {
            break;
        }
        while (input[i] && input[i] != '\n') {
            buf[i - j] = ord(input[i]);
            i++;
        }
        result += fit(buf, i - j, candidate);
        j = i + 1;
    }

    j = 0;
    for (int i = 0; i < SIZE; i++) {
        if (!input[i]) {
            goto donely;
        }
        if (input[i] == '\n') {
            j--;
        } else {
            buf[i + j] = ord(input[i]);
        }
        continue;
    donely:
        bigresult = fit(buf, i + j, candidate);
        break;
    }

    printf("#4; 1: %i, 2: %i\n", result, bigresult);
}
