#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance[MAX_INSTANCES] = { NULL };
    if (instance[0] == NULL) {
        instance[0] = (Singleton*)malloc(sizeof(Singleton));
        instance[0]->value = rand() % 100;
    }
    return instance[0];
}

void freeInstance() {
    static Singleton* instance[MAX_INSTANCES] = { NULL };
    if (instance[0] != NULL) {
        free(instance[0]);
        instance[0] = NULL;
    }
}

int main() {
    srand(time(0));
    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);
    freeInstance();
    return 0;
}