#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX 100

typedef struct {
    int *data;
    int count;
    int capacity;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = (int*)malloc(MAX * sizeof(int));
        instance->count = 0;
        instance->capacity = MAX;
    }
    return instance;
}

void addElement(int element) {
    Singleton *instance = getInstance();
    if (instance->count < instance->capacity) {
        instance->data[instance->count++] = element;
    }
}

void printElements() {
    Singleton *instance = getInstance();
    for (int i = 0; i < instance->count; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 20; i++) {
        addElement(rand() % 100);
    }
    printElements();
    return 0;
}