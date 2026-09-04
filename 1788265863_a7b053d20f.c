#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton {
    int value;
} *instance = NULL;

struct Singleton* getInstance(int value) {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->value = value;
    }
    return instance;
}

void setValue(int value) {
    if (instance != NULL) {
        instance->value = value;
    }
}

int getValue() {
    if (instance != NULL) {
        return instance->value;
    }
    return -1;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

int main() {
    srand(time(NULL));
    int value = rand() % 100;
    struct Singleton* mySingleton = getInstance(value);
    printf("Initial value: %d\n", getValue());
    setValue(rand() % 100);
    printf("Updated value: %d\n", getValue());
    freeInstance();
    return 0;
}