#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

typedef struct {
    int number;
} NumberContainer;

NumberContainer* createNumberContainer(int number) {
    NumberContainer* container = (NumberContainer*)malloc(sizeof(NumberContainer));
    container->number = number;
    return container;
}

void destroyNumberContainer(NumberContainer* container) {
    free(container);
}

NumberContainer* findNumberContainer(int* array, int size, int target) {
    for (int i = 0; i < size; i++) {
        if (array[i] == target) {
            return createNumberContainer(array[i]);
        }
    }
    return NULL;
}

void printNumberContainer(NumberContainer* container) {
    if (container != NULL) {
        printf("Number: %d\n", container->number);
        destroyNumberContainer(container);
    } else {
        printf("Number not found\n");
    }
}

int main() {
    srand(time(NULL));
    int array[MAX_NUM];
    for (int i = 0; i < MAX_NUM; i++) {
        array[i] = rand() % MAX_NUM;
    }

    int target = rand() % MAX_NUM;
    NumberContainer* result = findNumberContainer(array, MAX_NUM, target);
    printNumberContainer(result);

    return 0;
}