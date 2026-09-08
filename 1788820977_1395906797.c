#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
struct Singleton {
    int value;
    struct Singleton *instance;
};

struct Singleton* getInstance() {
    static struct Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (struct Singleton*) malloc(sizeof(struct Singleton));
        instance->value = rand() % ARRAY_SIZE;
        instance->instance = instance;
    }
    return instance;
}

int main() {
    srand(time(0));

    int array[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        array[i] = rand() % ARRAY_SIZE;
    }

    struct Singleton *singleton = getInstance();
    int target = singleton->value;

    int found = 0;
    for (int i = 0; i < ARRAY_SIZE; i++) {
        if (array[i] == target) {
            printf("Target %d found at index %d\n", target, i);
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Target %d not found\n", target);
    }

    free(singleton);
    return 0;
}