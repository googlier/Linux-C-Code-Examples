#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define INSTANCE Singleton*
INSTANCE getInstance() {
    static INSTANCE instance = NULL;
    if (instance == NULL) {
        instance = (INSTANCE)malloc(sizeof(Singleton));
        srand(time(NULL));
        instance->data = rand() % 100;
    }
    return instance;
}

// Class Definition
typedef struct {
    INSTANCE instance;
    int (*getData)(INSTANCE);
} Singleton;

int getData(INSTANCE instance) {
    return instance->data;
}

int main() {
    INSTANCE instance = getInstance();
    printf("Random Data: %d\n", getData(instance));
    return 0;
}