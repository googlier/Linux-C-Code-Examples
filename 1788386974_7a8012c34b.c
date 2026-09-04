#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

typedef struct {
    int numbers[MAX];
    int size;
} DataContainer;

void initializeContainer(DataContainer *container, int size) {
    container->size = size;
    for (int i = 0; i < size; i++) {
        container->numbers[i] = rand() % MAX;
    }
}

void printContainer(DataContainer *container) {
    for (int i = 0; i < container->size; i++) {
        printf("%d ", container->numbers[i]);
    }
    printf("\n");
}

void sortContainer(DataContainer *container) {
    int temp;
    for (int i = 0; i < container->size - 1; i++) {
        for (int j = 0; j < container->size - i - 1; j++) {
            if (container->numbers[j] > container->numbers[j + 1]) {
                temp = container->numbers[j];
                container->numbers[j] = container->numbers[j + 1];
                container->numbers[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(0));
    DataContainer container;
    int size = 10;
    initializeContainer(&container, size);
    printf("Original Container:\n");
    printContainer(&container);
    sortContainer(&container);
    printf("Sorted Container:\n");
    printContainer(&container);
    return 0;
}