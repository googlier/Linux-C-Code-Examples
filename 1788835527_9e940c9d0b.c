#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int *data;
    size_t size;
    size_t capacity;
} Singleton;

Singleton *instance = NULL;

Singleton* getInstance() {
    if (instance == NULL) {
        instance = (Singleton *)malloc(sizeof(Singleton));
        instance->data = (int *)malloc(10 * sizeof(int));
        instance->size = 0;
        instance->capacity = 10;
    }
    return instance;
}

void addData(int value) {
    if (instance->size == instance->capacity) {
        instance->capacity *= 2;
        instance->data = (int *)realloc(instance->data, instance->capacity * sizeof(int));
    }
    instance->data[instance->size++] = value;
}

int getData(int index) {
    if (index < 0 || index >= instance->size) {
        return -1;
    }
    return instance->data[index];
}

// Problem: Generate a random number and add it to a singleton list, then return the nth number in the list
int main() {
    srand(time(NULL));
    int n = rand() % 20;
    getInstance();
    addData(n);
    printf("The %dth number in the list is: %d\n", n, getData(n));
    return 0;
}