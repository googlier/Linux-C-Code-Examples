#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int numbers[MAX_NUM];
    int size;
} Container;

Container* createContainer(int size) {
    Container* container = (Container*)malloc(sizeof(Container));
    container->size = size;
    for (int i = 0; i < size; i++) {
        container->numbers[i] = rand() % 100;
    }
    return container;
}

void printContainer(Container* container) {
    for (int i = 0; i < container->size; i++) {
        printf("%d ", container->numbers[i]);
    }
    printf("\n");
}

void sortContainer(Container* container) {
    for (int i = 0; i < container->size - 1; i++) {
        for (int j = 0; j < container->size - i - 1; j++) {
            if (container->numbers[j] > container->numbers[j + 1]) {
                int temp = container->numbers[j];
                container->numbers[j] = container->numbers[j + 1];
                container->numbers[j + 1] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    int size = rand() % 10 + 5;
    Container* container = createContainer(size);
    printf("Original Container: ");
    printContainer(container);
    sortContainer(container);
    printf("Sorted Container: ");
    printContainer(container);
    free(container);
    return 0;
}