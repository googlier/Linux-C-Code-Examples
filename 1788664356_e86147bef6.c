#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Number;

typedef struct {
    Number **numbers;
    int size;
} Container;

Container* createContainer(int size) {
    Container *container = (Container*)malloc(sizeof(Container));
    container->numbers = (Number**)malloc(size * sizeof(Number*));
    container->size = size;
    return container;
}

void addNumber(Container *container, int value) {
    Number *number = (Number*)malloc(sizeof(Number));
    number->value = value;
    container->numbers[container->size - 1] = number;
    container->size--;
}

void shuffle(Container *container) {
    srand(time(NULL));
    for (int i = container->size - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Number* temp = container->numbers[i];
        container->numbers[i] = container->numbers[j];
        container->numbers[j] = temp;
    }
}

void printContainer(Container *container) {
    for (int i = 0; i < container->size; i++) {
        printf("%d ", container->numbers[i]->value);
    }
    printf("\n");
}

int main() {
    Container *container = createContainer(5);
    addNumber(container, 10);
    addNumber(container, 20);
    addNumber(container, 30);
    addNumber(container, 40);
    addNumber(container, 50);

    shuffle(container);
    printContainer(container);

    for (int i = 0; i < container->size; i++) {
        free(container->numbers[i]);
    }
    free(container->numbers);
    free(container);

    return 0;
}