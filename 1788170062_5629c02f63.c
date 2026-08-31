#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory Method Design Pattern
typedef struct {
    void (*create)(int*);
} Factory;

void createArray(int* array) {
    srand(time(NULL));
    for(int i = 0; i < SIZE; i++) {
        array[i] = rand() % 100;
    }
}

Factory factory = {createArray};

int main() {
    // Using Singleton to ensure only one instance of configuration is used
    Singleton* config = getInstance();
    config->value = 42;

    int array[SIZE];
    factory.create(array);

    printf("Array: ");
    for(int i = 0; i < SIZE; i++) {
        printf("%d ", array[i]);
    }
    printf("\n");

    return 0;
}