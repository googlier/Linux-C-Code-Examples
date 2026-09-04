#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

void freeInstance(Singleton* instance) {
    free(instance);
}

int main() {
    srand(time(NULL));

    Singleton* instance = getInstance();
    printf("Singleton value: %d\n", instance->value);

    freeInstance(instance);

    return 0;
}