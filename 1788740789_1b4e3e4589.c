#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton *instance = NULL;

struct Singleton {
    int value;
};

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*) malloc(sizeof(struct Singleton));
        if (instance == NULL) {
            return NULL;
        }
        instance->value = rand() % 100;
    }
    return instance;
}

void freeInstance() {
    free(instance);
    instance = NULL;
}

int main() {
    srand(time(NULL));
    struct Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);
    freeInstance();
    return 0;
}