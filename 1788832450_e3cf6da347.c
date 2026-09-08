#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define INSTANCE Singleton

typedef struct INSTANCE {
    int data;
    struct INSTANCE *instance;
} INSTANCE;

INSTANCE* getInstance() {
    static INSTANCE *instance = NULL;
    if (instance == NULL) {
        instance = (INSTANCE*)malloc(sizeof(INSTANCE));
        instance->data = 0;
        instance->instance = instance;
    }
    return instance;
}

void setData(INSTANCE* instance, int data) {
    instance->data = data;
}

int getData(INSTANCE* instance) {
    return instance->data;
}

int main() {
    srand(time(NULL));
    INSTANCE* instance = getInstance();
    int randomData = rand() % 100;
    setData(instance, randomData);
    printf("Random Data: %d\n", getData(instance));
    free(instance);
    return 0;
}