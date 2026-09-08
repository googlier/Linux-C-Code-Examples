#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE Singleton* getInstance()

typedef struct {
    int value;
} Singleton;

static Singleton* instance = NULL;

Singleton* getInstance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

int main() {
    srand(time(NULL));

    // Create singleton instance
    SINGLETON_INSTANCE;

    printf("Singleton Value: %d\n", instance->value);

    return 0;
}