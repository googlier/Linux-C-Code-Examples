#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance[MAX_INSTANCES] = {NULL};
    int i;

    for (i = 0; i < MAX_INSTANCES; i++) {
        if (instance[i] == NULL) {
            instance[i] = (Singleton*)malloc(sizeof(Singleton));
            if (instance[i] != NULL) {
                instance[i]->value = rand() % 100;
                break;
            }
        }
    }

    return instance[i];
}

void freeInstance(Singleton* instance) {
    int i;
    for (i = 0; i < MAX_INSTANCES; i++) {
        if (instance == instance[i]) {
            free(instance[i]);
            instance[i] = NULL;
            break;
        }
    }
}

int main() {
    srand(time(NULL));

    Singleton* instance = getInstance();
    printf("Singleton value: %d\n", instance->value);

    freeInstance(instance);

    return 0;
}