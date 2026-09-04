#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
#define GET_SINGLETON(obj) \
    ((obj) ? (obj) : ((obj) = (typeof(obj))malloc(sizeof(*obj))))

typedef struct {
    int data[SIZE];
    int count;
} Singleton;

Singleton* singletonInstance = NULL;

Singleton* getInstance() {
    return GET_SINGLETON(singletonInstance);
}

void initialize() {
    Singleton* instance = getInstance();
    for (int i = 0; i < SIZE; i++) {
        instance->data[i] = rand() % 100;
    }
    instance->count = SIZE;
}

void printData() {
    Singleton* instance = getInstance();
    for (int i = 0; i < instance->count; i++) {
        printf("%d ", instance->data[i]);
    }
    printf("\n");
}

int main() {
    srand(time(NULL));
    initialize();
    printData();
    return 0;
}