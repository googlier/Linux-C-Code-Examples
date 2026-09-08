#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define SINGLETON_INSTANCE static
#define GET_INSTANCE static_instance

SINGLETON_INSTANCE struct Singleton {
    int value;
} GET_INSTANCE;

SINGLETON_INSTANCE struct Singleton* getInstance() {
    if (GET_INSTANCE == NULL) {
        GET_INSTANCE = (struct Singleton*)malloc(sizeof(struct Singleton));
        GET_INSTANCE->value = rand() % 100;
    }
    return GET_INSTANCE;
}

int main() {
    srand(time(0));
    struct Singleton* instance = getInstance();
    printf("Singleton value: %d\n", instance->value);
    return 0;
}