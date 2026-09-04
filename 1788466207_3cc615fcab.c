#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Number;

Number* createNumber(int val) {
    Number* n = (Number*)malloc(sizeof(Number));
    n->value = val;
    return n;
}

void deleteNumber(Number* n) {
    free(n);
}

void displayNumber(Number* n) {
    printf("Number: %d\n", n->value);
}

int main() {
    srand(time(NULL));
    Number* num = createNumber(rand() % 100);
    displayNumber(num);
    deleteNumber(num);
    return 0;
}