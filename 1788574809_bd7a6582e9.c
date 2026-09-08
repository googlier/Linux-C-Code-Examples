#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

// Singleton Design Pattern
typedef struct {
    int value;
    int *array;
    int size;
} Singleton;

Singleton* SingletonGetInstance() {
    static Singleton instance;
    if (instance.array == NULL) {
        instance.array = (int *)malloc(MAX_SIZE * sizeof(int));
        srand(time(NULL));
        for (int i = 0; i < MAX_SIZE; i++) {
            instance.array[i] = rand() % 100;
        }
        instance.size = MAX_SIZE;
        instance.value = 0;
    }
    return &instance;
}

// Factory Design Pattern
typedef struct {
    int (*create)(int);
} Factory;

int createInt(int value) {
    return value;
}

Factory factory = {createInt};

int main() {
    Singleton *singleton = SingletonGetInstance();
    int randomValue = factory.create(rand() % 100);
    singleton->value = randomValue;
    printf("Random Value: %d\n", singleton->value);
    printf("Singleton Array Value at index 0: %d\n", singleton->array[0]);
    free(singleton->array);
    return 0;
}