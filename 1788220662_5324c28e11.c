#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Design Pattern: Singleton
static struct Singleton {
    int value;
    struct Singleton *instance;
} singleton = {0, NULL};

struct Singleton* getSingleton() {
    if (singleton.instance == NULL) {
        singleton.instance = &singleton;
    }
    return singleton.instance;
}

int main() {
    srand(time(NULL));
    int randomArray[ARRAY_SIZE];
    for (int i = 0; i < ARRAY_SIZE; i++) {
        randomArray[i] = rand() % 100;
    }

    struct Singleton* instance = getSingleton();
    instance->value = 0;

    for (int i = 0; i < ARRAY_SIZE; i++) {
        instance->value += randomArray[i];
    }

    printf("Sum of array elements: %d\n", instance->value);

    return 0;
}