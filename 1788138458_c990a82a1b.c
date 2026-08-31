```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE(type, name) \
    static type *name = NULL

#define GET_SINGLETON(type, name) \
    if (name == NULL) { \
        name = (type *)malloc(sizeof(type)); \
        if (name == NULL) { \
            fprintf(stderr, "Memory allocation failed\n"); \
            exit(1); \
        } \
    } \
    return name

// Singleton Class
typedef struct {
    int data;
} Singleton;

SINGLETON_INSTANCE(Singleton, singletonInstance);

Singleton* GetSingletonInstance() {
    GET_SINGLETON(Singleton, singletonInstance);
}

// Random Programming Problem: Generate a random number between min and max
int GenerateRandomNumber(int min, int max) {
    return min + rand() % (max - min + 1);
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    Singleton* singleton = GetSingletonInstance();
    singleton->data = GenerateRandomNumber(1, 100);

    printf("Generated Random Number: %d\n", singleton->data);

    return 0;
}
```