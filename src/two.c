#include <stdio.h>

#define INFILE "input/2.1"
#define SIZE 2048 // Strictly greater than wc -c INFILE
#define START 'r'
#define CORPUS 6

int ord(char c) {
    switch (c) {
    case 'r':
        return 0;
    case 'o':
        return 1;
    case 'y':
        return 2;
    case 'g':
        return 3;
    case 'b':
        return 4;
    case 'v':
        return 5;
    default:
        return -1;
    }
}

static char input[SIZE];
static int pattern[SIZE];
static int offsets[SIZE];
static int total;
static int two[CORPUS];
static int twototal;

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

    pattern[0] = ord(input[0]);
	two[ord(input[0])] += 1;
    for (int i = 1; i < SIZE; i++) {
        if (!input[i] || ord(input[i]) < 0)
            break;
        two[ord(input[i])] += 1;
        pattern[i] = ord(input[i]);
        offsets[i] = (pattern[i] - pattern[i - 1]) % CORPUS;
        offsets[i] += offsets[i] < 1 ? CORPUS : 0;
        total += offsets[i];
    }

    offsets[0] = (pattern[0] - ord(START)) % CORPUS;
    offsets[0] += offsets[0] < 1 ? CORPUS : 0;
    total += offsets[0];

    int cur = CORPUS;
    for (int i = CORPUS; i > 0; i--) {
        twototal += two[i % CORPUS] * CORPUS;
        if (two[i % CORPUS]) {
			twototal -= cur - i;
			cur = i;
        }
    }

    printf("#2; 1: %i, 2: %i\n", total, twototal);
}
