#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1
#define CLASS_NAME Singleton
#define METHOD_NAME getInstance
#define TYPE_NAME void*

typedef struct {
    TYPE_NAME instance;
} Singleton;

Singleton* CLASS_NAME = NULL;

TYPE_NAME CLASS_NAME::METHOD_NAME() {
    if (CLASS_NAME == NULL) {
        CLASS_NAME = malloc(sizeof(Singleton));
        CLASS_NAME->instance = malloc(sizeof(int));
        *(int*)CLASS_NAME->instance = rand() % 100;
    }
    return CLASS_NAME->instance;
}

void CLASS_NAME::destroy() {
    free(CLASS_NAME->instance);
    free(CLASS_NAME);
    CLASS_NAME = NULL;
}

int main() {
    srand(time(0));
    int* instance = (int*)CLASS_NAME::getInstance();
    printf("Random Number: %d\n", *instance);
    CLASS_NAME::destroy();
    return 0;
}