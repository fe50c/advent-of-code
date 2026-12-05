#include <stdbool.h>
#include <stdio.h>

#define INFILE "input/3.1"
#define SIZE 20480 // Greater than wc -c INFILE
/* BIT MANIP */
#define min(a, b)                                                              \
    ({                                                                         \
        __typeof__(a) _a = (a);                                                \
        __typeof__(b) _b = (b);                                                \
        _a < _b ? _a : _b;                                                     \
    }) // Not my macro

/*
 * I'm just gonna assume that the grid is square and go from there. This
 * question is without a doubt solveable efficiently regardless, but this
 * narrowing of scope will help me at least frame the problem in a better way
 * mentally.
 *
 * 95275 too high.
 */

static char input[SIZE];
static int bits[SIZE / 32 / 8];

bool bCkc(int bits[], int index) {
    return bits[index / 32] & (1 << (index % 32));
}

void bSet(int bits[], int index) { bits[index / 32] |= (1 << (index % 32)); }

void bRem(int bits[], int index) { bits[index / 32] &= ~(1 << (index % 32)); }

int squares(int index, int width) {
    const int LEN = width * width;
    const int x = index % width;
    const int y = index / width;
    if ((x + 1) == width || (y + 1) == width) {
        return 0;
    }
    int res = 0;
    for (int i = 1; i < min(width - x, width - y); i++) {
        if (bCkc(bits, x + i + (y + i) * width) &&
            bCkc(bits, x + (y + i) * width) && bCkc(bits, x + i + y * width))
            res++;
    }
    return res;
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

    int offset = 0;
    for (int i = 0; i < SIZE; i++) {
        if (!input[i]) {
            break;
        }
        if (input[i] == '#') {
            bSet(bits, i + offset);
        }
        if (input[i] == '\n') {
            offset--;
        }
    }
    offset *= -1;
    const int LEN = offset * offset;
    // for (int i = 0; i < offset; i++) {
    //     for (int j = 0; j < offset; j++) {
    //         printf("%b", bCkc(bits, i * offset + j));
    //     }
    //     printf("\n");
    // }

    int res = 0;
    for (int i = 0; i < LEN; i++) {
        if (bCkc(bits, i))
            res += squares(i, offset);
    }

    printf("#3; 1: %i, 2: \n", res);
}
