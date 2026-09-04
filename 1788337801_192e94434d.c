#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
typedef struct Singleton {
    int* data;
    int size;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.data == NULL) {
        instance.data = (int*)malloc(sizeof(int) * ARRAY_SIZE);
        instance.size = ARRAY_SIZE;
        srand(time(NULL));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance.data[i] = rand() % 100;
        }
    }
    return &instance;
}

// Factory Method Design Pattern
typedef void (*FactoryMethod)();

void createRandomArray() {
    Singleton* singleton = getInstance();
    printf("Random Array:\n");
    for (int i = 0; i < singleton->size; i++) {
        printf("%d ", singleton->data[i]);
    }
    printf("\n");
}

int main() {
    FactoryMethod factory = createRandomArray;
    factory();
    return 0;
}