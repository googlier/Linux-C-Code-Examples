#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SingletonClass(name) \
    static name *instance = NULL; \
    static name *getInstance() { \
        if (instance == NULL) { \
            instance = (name *)malloc(sizeof(name)); \
            if (instance == NULL) { \
                fprintf(stderr, "Memory allocation failed\n"); \
                exit(1); \
            } \
        } \
        return instance; \
    } \
    static void freeInstance() { \
        if (instance != NULL) { \
            free(instance); \
            instance = NULL; \
        } \
    }

typedef struct {
    int value;
} Singleton;

SingletonClass(Singleton)

void setValue(Singleton *s, int v) {
    s->value = v;
}

int getValue(Singleton *s) {
    return s->value;
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;

    Singleton *singleton = getInstance();
    setValue(singleton, randomValue);

    printf("Random value stored in Singleton: %d\n", getValue(singleton));

    freeInstance();

    return 0;
}