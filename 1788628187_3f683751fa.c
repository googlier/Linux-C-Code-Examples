#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 100

// Singleton Design Pattern
typedef struct {
    int *data;
    int length;
    int capacity;
} Singleton;

Singleton *getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = (int *)malloc(SIZE * sizeof(int));
        if (instance.data == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(1);
        }
        instance.length = 0;
        instance.capacity = SIZE;
        initialized = 1;
    }
    return &instance;
}

void addElement(int value) {
    Singleton *instance = getInstance();
    if (instance->length == instance->capacity) {
        instance->capacity *= 2;
        instance->data = (int *)realloc(instance->data, instance->capacity * sizeof(int));
        if (instance->data == NULL) {
            fprintf(stderr, "Memory reallocation failed\n");
            exit(1);
        }
    }
    instance->data[instance->length++] = value;
}

void printElements() {
    Singleton *instance = getInstance();
    for (int i = 0; i < instance->length; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    for (int i = 0; i < 150; i++) {
        addElement(rand() % 100);
    }
    printElements();
    return 0;
}