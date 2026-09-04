#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

typedef struct {
    int data[ARRAY_SIZE];
} ArrayContainer;

void* createContainer() {
    ArrayContainer* container = (ArrayContainer*)malloc(sizeof(ArrayContainer));
    srand(time(NULL));
    for(int i = 0; i < ARRAY_SIZE; i++) {
        container->data[i] = rand() % 100;
    }
    return container;
}

int* getPointerToArray(void* container) {
    ArrayContainer* arrayContainer = (ArrayContainer*)container;
    return arrayContainer->data;
}

void freeContainer(void* container) {
    free(container);
}

int main() {
    void* myContainer = createContainer();
    int* myArray = getPointerToArray(myContainer);

    for(int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", myArray[i]);
    }

    freeContainer(myContainer);

    return 0;
}