#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
} Container;

void populate(Container *c) {
    for(int i = 0; i < SIZE; i++) {
        c->data[i] = rand() % 100;
    }
}

void display(Container *c) {
    for(int i = 0; i < SIZE; i++) {
        printf("%d ", c->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    Container c;
    populate(&c);
    display(&c);
    return 0;
}