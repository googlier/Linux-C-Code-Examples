#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
} Container;

void populate(Container *c) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        c->data[i] = rand() % 100;
    }
}

void print(Container *c) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", c->data[i]);
    }
    printf("\n");
}

void swap(Container *c, int i, int j) {
    int temp = c->data[i];
    c->data[i] = c->data[j];
    c->data[j] = temp;
}

void sort(Container *c) {
    for (int i = 0; i < ARRAY_SIZE - 1; i++) {
        for (int j = i + 1; j < ARRAY_SIZE; j++) {
            if (c->data[i] > c->data[j]) {
                swap(c, i, j);
            }
        }
    }
}

int main() {
    srand(time(NULL));
    Container myContainer;
    populate(&myContainer);
    printf("Original Array: ");
    print(&myContainer);
    sort(&myContainer);
    printf("Sorted Array: ");
    print(&myContainer);
    return 0;
}