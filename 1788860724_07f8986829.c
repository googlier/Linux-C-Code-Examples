#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern implementation
#define SINGLETON_INSTANCE(obj, class) ((class*) obj)
#define GET_SINGLETON(class) ((class*) SINGLETON_INSTANCE(singleton_instance, class))

typedef struct {
    int value;
} Singleton;

static Singleton* singleton_instance = NULL;

Singleton* get_singleton_instance() {
    if (singleton_instance == NULL) {
        singleton_instance = (Singleton*) malloc(sizeof(Singleton));
        if (singleton_instance == NULL) {
            return NULL;
        }
        singleton_instance->value = 0;
    }
    return singleton_instance;
}

// Problem: Generate a random number between 1 and 100 and store it in a singleton instance

int main() {
    srand(time(NULL));
    Singleton* instance = get_singleton_instance();
    if (instance != NULL) {
        instance->value = rand() % 100 + 1;
        printf("Random number: %d\n", instance->value);
    } else {
        printf("Failed to get singleton instance\n");
    }
    return 0;
}