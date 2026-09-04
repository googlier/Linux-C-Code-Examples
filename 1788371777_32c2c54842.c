#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct Singleton {
    int value;
} Singleton;

static Singleton *instance = NULL;

Singleton* getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance == NULL) {
            return NULL;
        }
        instance->value = rand() % 100;
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

int main() {
    srand(time(NULL));

    Singleton *s1 = getInstance();
    Singleton *s2 = getInstance();

    printf("Singleton values: %d, %d\n", s1->value, s2->value);
    printf("Are they the same instance? %s\n", s1 == s2 ? "Yes" : "No");

    freeInstance();

    return 0;
}