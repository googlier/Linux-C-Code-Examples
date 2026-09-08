#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
} Container;

void fill_array(Container *c) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        c->data[i] = rand() % 100;
    }
}

void print_array(Container *c) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", c->data[i]);
    }
    printf("\n");
}

int find_max(Container *c) {
    int max = c->data[0];
    for (int i = 1; i < ARRAY_SIZE; i++) {
        if (c->data[i] > max) {
            max = c->data[i];
        }
    }
    return max;
}

int main() {
    srand(time(NULL));
    Container c;
    fill_array(&c);
    printf("Original Array: ");
    print_array(&c);
    int max = find_max(&c);
    printf("Max Value: %d\n", max);
    return 0;
}