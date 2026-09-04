#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*increment)(struct Singleton*);
    int (*decrement)(struct Singleton*);
} Singleton;

Singleton* singleton_instance = NULL;

Singleton* get_singleton_instance() {
    if (singleton_instance == NULL) {
        singleton_instance = (Singleton*)malloc(sizeof(Singleton));
        singleton_instance->value = 0;
        singleton_instance->increment = (int (*)(struct Singleton*))(&increment);
        singleton_instance->decrement = (int (*)(struct Singleton*))(&decrement);
    }
    return singleton_instance;
}

int increment(Singleton* instance) {
    instance->value++;
    return instance->value;
}

int decrement(Singleton* instance) {
    instance->value--;
    return instance->value;
}

int main() {
    srand(time(NULL));
    int operation = rand() % 2;
    Singleton* instance = get_singleton_instance();

    if (operation == 0) {
        printf("Incremented: %d\n", instance->increment(instance));
    } else {
        printf("Decremented: %d\n", instance->decrement(instance));
    }

    free(instance);
    return 0;
}