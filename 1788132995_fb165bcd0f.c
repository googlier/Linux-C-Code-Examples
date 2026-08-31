```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

typedef struct {
    int arr[SIZE];
} ArrayContainer;

typedef struct {
    ArrayContainer *container;
} ArrayProcessor;

void initializeContainer(ArrayContainer *container) {
    srand(time(NULL));
    for(int i = 0; i < SIZE; i++) {
        container->arr[i] = rand() % 100;
    }
}

void printArray(ArrayContainer *container) {
    for(int i = 0; i < SIZE; i++) {
        printf("%d ", container->arr[i]);
    }
    printf("\n");
}

void processArray(ArrayProcessor *processor) {
    for(int i = 0; i < SIZE; i++) {
        processor->container->arr[i] *= 2;
    }
}

int main() {
    ArrayContainer container;
    ArrayProcessor processor = {&container};

    initializeContainer(&container);
    printf("Original Array: ");
    printArray(&container);

    processArray(&processor);
    printf("Processed Array: ");
    printArray(&container);

    return 0;
}
```