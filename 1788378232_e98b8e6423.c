#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    static int created = 0;

    if (!created) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        created = 1;
    }

    return instance;
}

int main() {
    srand(time(NULL));
    Singleton* instance = getInstance();
    printf("Singleton Value: %d\n", instance->value);

    return 0;
}