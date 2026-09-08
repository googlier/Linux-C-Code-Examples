#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct {
    int instance;
    int (*getInstance)(void);
} Singleton;

Singleton* SingletonGetInstance(void) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->instance = rand() % 100; // Random instance value
        instance->getInstance = SingletonGetInstance;
    }
    return instance;
}

int getInstance(void) {
    Singleton* singleton = SingletonGetInstance();
    return singleton->instance;
}

int main() {
    srand(time(NULL));
    int instance = getInstance();
    printf("Singleton instance: %d\n", instance);
    return 0;
}