#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define SINGLETON_INSTANCE(Type) \
static Type* instance = NULL; \
static Type* getInstance() { \
    if (instance == NULL) { \
        instance = (Type*)malloc(sizeof(Type)); \
        if (instance == NULL) { \
            exit(1); \
        } \
    } \
    return instance; \
}

typedef struct {
    int value;
} Singleton;

SINGLETON_INSTANCE(Singleton)

void setValue(Singleton* s, int v) {
    s->value = v;
}

int getValue(Singleton* s) {
    return s->value;
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    setValue(singleton, rand() % 100);
    printf("Random Value: %d\n", getValue(singleton));

    return 0;
}