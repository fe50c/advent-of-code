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
int dro(int c) {
    switch (c) {
    case 1:
        return 'r';
    case 2:
        return 'o';
    case 4:
        return 'y';
    case 8:
        return 'g';
    case 16:
        return 'b';
    case 32:
        return 'v';
    case 63:
        return '?';
    default:
        return '\0';
    }
}

/*
 * 9130 is too high :/
 */

static char input[SIZE];
static int instructions[SIZE];
static int buf[SIZE]; // Only needs to be GEQ longest line, but idgaf
static int candidate[SIZE];
static int result = 0;

static char HELP[SIZE];

int fit(int buf[], int length, int candidate[]) {
    int matched = -1;
    int assumption = -1;
    for (int i = 0; i < length; i++) {
        if (matched < 0) {
            printf(">");
            candidate[i] = buf[i];
            matched++;
            continue;
        }
        if (buf[i] & candidate[i % (matched + 1)]) {
            printf(".");
            candidate[i % (matched + 1)] &= buf[i];
            assumption = i;
            continue;
        } else {
            printf("!");
            if (assumption >= 0) {
                for (int j = 0; j <= assumption; j++) {
                    candidate[j] = buf[j];
                }
                for (int j = assumption + 1; j <= i; j++) {
                    candidate[j] = 0;
                }
                if (buf[i] != 63) {
                    i = assumption;
                    matched = assumption;
                } else {
                    i = assumption - 1;
                    matched = assumption - 1;
                }
                assumption = -1;
            } else {
                for (int j = 0; j <= i; j++) {
                    candidate[j] = buf[j];
                }
                matched = i;
            }
        }
    }
    for (int i = 0; i < length; i++) {
        HELP[i] = dro(candidate[i]);
        HELP[i + 1] = '\0';
    }
    printf(" - %s", HELP);
    return matched + 1;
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
        if (!input[i])
            break;
        while (input[i] && input[i] != '\n') {
            buf[i - j] = ord(input[i]);
            i++;
        }
        input[i] = '\0';
        printf("starting match on %s: ", &input[j]);
        result += fit(buf, i - j, candidate);
        printf("\n");
        j = i + 1;
    }

    printf("#4; 1: %i, 2: \n", result);
}
