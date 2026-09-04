#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*get_value)();
} Singleton;

Singleton* singleton_instance = NULL;

Singleton* get_singleton_instance() {
    if (singleton_instance == NULL) {
        singleton_instance = (Singleton*)malloc(sizeof(Singleton));
        singleton_instance->value = rand() % 100;
        singleton_instance->get_value = &get_singleton_instance->value;
    }
    return singleton_instance;
}

int main() {
    srand(time(0));
    Singleton* instance = get_singleton_instance();
    printf("Singleton value: %d\n", instance->get_value());
    return 0;
}