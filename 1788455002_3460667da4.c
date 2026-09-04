#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*get_value)(void);
} Singleton;

Singleton* singleton_instance = NULL;

Singleton* get_singleton_instance() {
    if (singleton_instance == NULL) {
        singleton_instance = (Singleton*)malloc(sizeof(Singleton));
        singleton_instance->value = rand() % 100;
        singleton_instance->get_value = &get_value;
    }
    return singleton_instance;
}

int get_value() {
    return singleton_instance->value;
}

int main() {
    srand(time(NULL));
    Singleton* instance = get_singleton_instance();
    printf("Singleton Value: %d\n", instance->get_value());
    return 0;
}