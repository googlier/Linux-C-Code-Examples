#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int number;
} Number;

Number* create_number() {
    Number* num = (Number*)malloc(sizeof(Number));
    num->number = rand() % MAX_NUM + 1;
    return num;
}

void destroy_number(Number* num) {
    free(num);
}

void print_number(Number* num) {
    printf("Number: %d\n", num->number);
}

int main() {
    srand(time(0));
    Number* num = create_number();
    print_number(num);
    destroy_number(num);
    return 0;
}