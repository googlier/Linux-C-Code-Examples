#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Singleton Pattern
typedef struct {
    int *data;
    int size;
} Singleton;

Singleton* getInstance(int size) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = (int*)malloc(size * sizeof(int));
        instance->size = size;
        srand(time(NULL));
        for (int i = 0; i < size; i++) {
            instance->data[i] = rand() % MAX_NUM;
        }
    }
    return instance;
}

void printData(Singleton* instance) {
    for (int i = 0; i < instance->size; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
}

int main() {
    int size = 10;
    Singleton* instance = getInstance(size);
    printData(instance);
    return 0;
}