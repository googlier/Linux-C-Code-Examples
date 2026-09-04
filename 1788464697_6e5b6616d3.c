#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
} ArrayContainer;

void initializeContainer(ArrayContainer *container) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        container->data[i] = rand() % 100;
    }
}

void printContainer(const ArrayContainer *container) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", container->data[i]);
    }
    printf("\n");
}

int linearSearch(const ArrayContainer *container, int target) {
    for (int i = 0; i < ARRAY_SIZE; i++) {
        if (container->data[i] == target) {
            return i;
        }
    }
    return -1;
}

int main() {
    srand(time(NULL));
    ArrayContainer myArray;
    initializeContainer(&myArray);
    printContainer(&myArray);

    int target = rand() % 100;
    int result = linearSearch(&myArray, target);

    if (result != -1) {
        printf("Target %d found at index %d\n", target, result);
    } else {
        printf("Target %d not found\n", target);
    }

    return 0;
}