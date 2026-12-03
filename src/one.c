#include <stdio.h>
#include <stdlib.h>

#define SIZE 2048 // Strictly greater than wc -l INFILE
#define INFILE "input/1.1"
#define INSIZE (SIZE * 4) // Strictly greater than wc -c INFILE
#define MIN 100           // I give up on trying to make this work with
#define MAX 999           // numbers arbitrarily large
#define MINRES (MIN * (MIN + 1) * (MIN + 2))

static char input[INSIZE];
static int nums[MAX - MIN + 1];
static int smun[MAX - MIN + 1]; // smuNums
static char *eof;

int main() {
    FILE *infile = fopen("../" INFILE, "rb");
    if (!infile)
        infile = fopen(INFILE, "rb");
    if (!infile) {
        printf("Can't open " INFILE);
        return 1;
    }
    fread(input, sizeof input, 1, infile);
    if (ferror(infile)) {
        printf("Reading input failed");
        return 1;
    } else if (!feof(infile)) {
        printf("Input larger than SIZE (%i)", INSIZE);
        return 1;
    }
    fclose(infile);

    for (int i = 0; i <= MAX - MIN; i++) {
        nums[i] = 0;
        smun[i] = 1;
    }

    int cur = 0;
    while (cur < INSIZE) {
        if (!input[cur + 3])
            break;
        nums[strtol(&input[cur], &eof, 10) - MIN] += 1;
        cur += 4;
    }

    for (int i = 0; i <= MAX - MIN; i++)
        if (nums[i])
            smun[nums[i]] *= (i + MIN);

    int partone = 1;
    int pt = MAX - MIN;
    while (partone < MINRES && pt >= 0) {
        partone *= smun[pt];
        pt--;
    }
	int parttwo = 1;
	pt = 0;
    while (parttwo < MINRES && pt <= MAX - MIN) {
        parttwo *= smun[pt];
        pt++;
    }
    printf("#1; 1: %i; 2: %i\n", partone, parttwo);
}
