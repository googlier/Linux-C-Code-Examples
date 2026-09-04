#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int* (*getData)();  // Function pointer to get data
} Singleton;

Singleton* instance = NULL;

Singleton* getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->getData = getData;
    }
    return instance;
}

int* getData() {
    return &instance->data;
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    int* data = singleton->getData();
    printf("Random data: %d\n", *data);
    free(singleton);
    return 0;
}