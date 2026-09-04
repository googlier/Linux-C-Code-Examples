#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = value;
        instance->instance = NULL;
    }
    return instance;
}

void printData() {
    Singleton* singleton = getInstance(42);
    printf("Data: %d\n", singleton->data);
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % ARRAY_SIZE;
    Singleton* singleton = getInstance(randomValue);
    printData();
    return 0;
}