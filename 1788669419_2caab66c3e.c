#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int data[SIZE];
} Array;

typedef struct {
    Array *array;
    int size;
} Container;

Container* create_container(int size) {
    Container *container = (Container*)malloc(sizeof(Container));
    container->array = (Array*)malloc(sizeof(Array));
    container->size = size;
    return container;
}

void fill_random_array(Array *array, int size) {
    for(int i = 0; i < size; i++) {
        array->data[i] = rand() % 100;
    }
}

void print_array(Array *array, int size) {
    for(int i = 0; i < size; i++) {
        printf("%d ", array->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(0));
    int size = 10;
    Container *container = create_container(size);
    fill_random_array(container->array, size);
    print_array(container->array, size);
    free(container->array);
    free(container);
    return 0;
}