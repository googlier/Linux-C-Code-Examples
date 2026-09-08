#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE \
    static Singleton* instance = NULL; \
    if (instance == NULL) { \
        instance = (Singleton*)malloc(sizeof(Singleton)); \
        if (instance != NULL) { \
            instance->value = rand() % 100; \
        } \
    } \
    return instance;

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() SINGLETON_INSTANCE

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);
    return 0;
}