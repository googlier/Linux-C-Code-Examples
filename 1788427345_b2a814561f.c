#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int *array;
    int size;
} Container;

Container* create_container(int size) {
    Container *container = (Container*)malloc(sizeof(Container));
    container->array = (int*)malloc(size * sizeof(int));
    container->size = size;
    for (int i = 0; i < size; i++) {
        container->array[i] = rand() % 100;
    }
    return container;
}

void display_container(Container *container) {
    for (int i = 0; i < container->size; i++) {
        printf("%d ", container->array[i]);
    }
    printf("\n");
}

void sort_container(Container *container) {
    for (int i = 0; i < container->size - 1; i++) {
        for (int j = i + 1; j < container->size; j++) {
            if (container->array[i] > container->array[j]) {
                int temp = container->array[i];
                container->array[i] = container->array[j];
                container->array[j] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    Container *container = create_container(ARRAY_SIZE);
    printf("Original Container:\n");
    display_container(container);
    sort_container(container);
    printf("Sorted Container:\n");
    display_container(container);
    free(container->array);
    free(container);
    return 0;
}