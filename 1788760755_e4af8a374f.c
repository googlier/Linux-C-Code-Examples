#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
typedef struct {
    int id;
    int value;
    int* (*increment)(int*);
} Singleton;

Singleton* getInstance(int id) {
    static Singleton instances[MAX_INSTANCES] = {0};
    static int count = 0;

    if (id >= MAX_INSTANCES || count == MAX_INSTANCES) {
        return NULL;
    }

    if (instances[id].id == 0) {
        instances[id].id = id;
        instances[id].value = 0;
        instances[id].increment = &increment;
        count++;
    }

    return &instances[id];
}

int* increment(int* value) {
    (*value)++;
    return value;
}

int main() {
    srand(time(NULL));
    int* value = malloc(sizeof(int));
    *value = 0;

    Singleton* singleton1 = getInstance(0);
    Singleton* singleton2 = getInstance(0);

    if (singleton1 == singleton2) {
        printf("Singletons are the same instance\n");
    } else {
        printf("Singletons are different instances\n");
    }

    printf("Initial value: %d\n", *value);
    singleton1->increment(value);
    printf("Incremented value: %d\n", *value);

    free(value);
    return 0;
}