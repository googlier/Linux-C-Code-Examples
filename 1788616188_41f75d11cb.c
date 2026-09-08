#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

typedef struct {
    int *array;
    int size;
} DataContainer;

void initializeContainer(DataContainer *container, int size) {
    container->array = (int *)malloc(size * sizeof(int));
    container->size = size;
    srand(time(NULL));
    for(int i = 0; i < size; i++) {
        container->array[i] = rand() % 100;
    }
}

void destroyContainer(DataContainer *container) {
    free(container->array);
    container->array = NULL;
    container->size = 0;
}

int findMaxElement(DataContainer *container) {
    int max = container->array[0];
    for(int i = 1; i < container->size; i++) {
        if(container->array[i] > max) {
            max = container->array[i];
        }
    }
    return max;
}

int main() {
    DataContainer container;
    initializeContainer(&container, ARRAY_SIZE);
    int max = findMaxElement(&container);
    printf("The maximum element in the array is: %d\n", max);
    destroyContainer(&container);
    return 0;
}