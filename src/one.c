#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct counter {
    int data;
    int count;
};
typedef struct counter counter;
size_t SIZE = 8192;

bool incr(counter *ls, int a, int len) {
    for (int i = 0; i < len; i++) {
        if (ls[i].data == a) {
            ls[i].count += 1;
            return true;
        }
    }
    return false;
}

void sw(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

int main() {
    FILE *infile = fopen("../input/1.1", "r");
    if (infile == NULL) {
        infile = fopen("input/1.1", "r");
    }
    char buf[128];
    char *end;
    int input[SIZE];

    if (infile == NULL) {
        printf("Can't open 1.1 input, is it missing?");
        return 1;
    }
    int inputs = 0;
    while (fgets(buf, sizeof(buf), infile)) {
        buf[strlen(buf) - 1] = 0; // '\n' -> ''
        input[inputs] = (int)strtol(buf, &end, 10);
        inputs++;
    }
    if (ferror(infile)) {
        printf("Reading input failed");
        return 1;
    }
    fclose(infile);

    counter counts[SIZE];
    int countend = 0;
    for (int i = 0; i < inputs; i++) {
        if (!incr(counts, input[i], countend)) {
            counts[countend] = (counter){input[i], 1};
            countend += 1;
        }
    }

    int a, b, c;
    int d, e, f;
    for (int i = 0; i <= countend; i++) {
        int ta, tb;
        ta = counts[i].data;
        tb = counts[i].count;
        if (tb > d) {
            sw(&ta, &a);
            sw(&tb, &d);
        }
        if (tb > e) {
            sw(&ta, &b);
            sw(&tb, &e);
        }
        if (tb > f) {
            sw(&ta, &c);
            sw(&tb, &f);
        }
    }
	printf("%i\n", a*b*c);
}
