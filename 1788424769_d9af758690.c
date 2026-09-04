#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_SIZE 100

typedef struct {
    int *data;
    int size;
} Singleton;

Singleton *getInstance() {
    static Singleton instance = {0};
    if (instance.data == 0) {
        instance.data = (int *)malloc(MAX_SIZE * sizeof(int));
        instance.size = 0;
    }
    return &instance;
}

void addElement(int value) {
    Singleton *instance = getInstance();
    if (instance->size < MAX_SIZE) {
        instance->data[instance->size++] = value;
    } else {
        printf("Singleton size limit reached\n");
    }
}

int getElement(int index) {
    Singleton *instance = getInstance();
    if (index >= 0 && index < instance->size) {
        return instance->data[index];
    } else {
        printf("Index out of bounds\n");
        return -1;
    }
}

void freeSingleton() {
    Singleton *instance = getInstance();
    free(instance->data);
    instance->data = 0;
    instance->size = 0;
}

int main() {
    srand(time(0));

    for (int i = 0; i < 15; i++) {
        addElement(rand() % 100);
    }

    for (int i = 0; i < 10; i++) {
        printf("Element at index %d: %d\n", i, getElement(i));
    }

    freeSingleton();

    return 0;
}