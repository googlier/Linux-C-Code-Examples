#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int value;
} Number;

Number* create_number(int val) {
    Number* n = (Number*)malloc(sizeof(Number));
    n->value = val;
    return n;
}

void print_number(Number* n) {
    printf("Number: %d\n", n->value);
}

void free_number(Number* n) {
    free(n);
}

int compare_numbers(const Number* a, const Number* b) {
    return a->value - b->value;
}

int main() {
    srand(time(NULL));
    int random_num = rand() % MAX_NUM;
    Number* num = create_number(random_num);
    print_number(num);
    free_number(num);
    return 0;
}