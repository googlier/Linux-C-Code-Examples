#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance[MAX_INSTANCE];
    int i;

    for (i = 0; i < MAX_INSTANCE; i++) {
        if (instance[i] == NULL) {
            instance[i] = (Singleton*)malloc(sizeof(Singleton));
            instance[i]->value = rand() % 100;
            break;
        }
    }

    return instance[i];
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