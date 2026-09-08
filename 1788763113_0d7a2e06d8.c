#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
static int* instance = NULL;

int* getInstance() {
    if (instance == NULL) {
        instance = (int*)malloc(ARRAY_SIZE * sizeof(int));
        if (instance == NULL) {
            exit(1);
        }
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance[i] = rand() % 100;
        }
    }
    return instance;
}

// Factory Design Pattern
typedef int (*FactoryMethod)(int, int);

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

FactoryMethod getFactoryMethod(int operation) {
    if (operation == 1) {
        return add;
    } else if (operation == 2) {
        return subtract;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    int* array = getInstance();
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    FactoryMethod factoryMethod = getFactoryMethod(rand() % 2 + 1);
    if (factoryMethod != NULL) {
        int a = rand() % 100;
        int b = rand() % 100;
        int result = factoryMethod(a, b);
        printf("Operation Result: %d\n", result);
    }

    free(array);
    return 0;
}