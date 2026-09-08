#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int data[ARRAY_SIZE];
    int size;
} Array;

typedef struct {
    Array array;
} ArrayContainer;

void ArrayContainer_init(ArrayContainer *container) {
    container->array.size = 0;
}

void ArrayContainer_add(ArrayContainer *container, int value) {
    if (container->array.size < ARRAY_SIZE) {
        container->array.data[container->array.size++] = value;
    }
}

int ArrayContainer_get(ArrayContainer *container, int index) {
    if (index >= 0 && index < container->array.size) {
        return container->array.data[index];
    }
    return -1; // Error value
}

void ArrayContainer_print(ArrayContainer *container) {
    for (int i = 0; i < container->array.size; i++) {
        printf("%d ", container->array.data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    ArrayContainer container;
    ArrayContainer_init(&container);

    for (int i = 0; i < 15; i++) {
        ArrayContainer_add(&container, rand() % 100);
    }

    printf("Random Array: ");
    ArrayContainer_print(&container);

    int sum = 0;
    for (int i = 0; i < container.array.size; i++) {
        sum += ArrayContainer_get(&container, i);
    }

    printf("Sum of Array Elements: %d\n", sum);

    return 0;
}