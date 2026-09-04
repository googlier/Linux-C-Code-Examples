#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Design Pattern
typedef struct {
    int *data;
    int size;
    int index;
} Singleton;

Singleton *singletonInstance = NULL;

Singleton* getInstance() {
    if (singletonInstance == NULL) {
        singletonInstance = (Singleton*)malloc(sizeof(Singleton));
        singletonInstance->data = (int*)malloc(MAX * sizeof(int));
        singletonInstance->size = MAX;
        singletonInstance->index = 0;
        srand(time(NULL));
        for (int i = 0; i < MAX; i++) {
            singletonInstance->data[i] = rand() % 100;
        }
    }
    return singletonInstance;
}

void printData() {
    Singleton* instance = getInstance();
    for (int i = 0; i < instance->index; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
}

void insertData(int value) {
    Singleton* instance = getInstance();
    if (instance->index < instance->size) {
        instance->data[instance->index++] = value;
    }
}

int main() {
    insertData(42);
    insertData(17);
    printData();
    return 0;
}