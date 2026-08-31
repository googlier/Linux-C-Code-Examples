#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Pattern
typedef struct Singleton {
    int* data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = (int*)malloc(ARRAY_SIZE * sizeof(int));
        srand(time(NULL));
        for (int i = 0; i < ARRAY_SIZE; i++) {
            instance->data[i] = rand() % 100;
        }
        instance->instance = instance;
    }
    return instance;
}

void printData() {
    Singleton* singleton = getInstance();
    for (int i = 0; i < ARRAY_SIZE; i++) {
        printf("%d ", singleton->data[i]);
    }
    printf("\n");
}

int main() {
    printData();
    return 0;
}