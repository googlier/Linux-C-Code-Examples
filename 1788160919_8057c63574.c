#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCE 1

typedef struct {
    int value;
    int (*increment)(struct Singleton*);
    int (*decrement)(struct Singleton*);
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = 0;
        instance.increment = &increment;
        instance.decrement = &decrement;
        initialized = 1;
    }
    return &instance;
}

int increment(Singleton* self) {
    self->value++;
    return self->value;
}

int decrement(Singleton* self) {
    self->value--;
    return self->value;
}

int main() {
    srand(time(NULL));
    int random_number = rand() % MAX_INSTANCE;
    Singleton* singleton = getInstance();
    if (random_number == 0) {
        printf("Increment: %d\n", singleton->increment(singleton));
    } else {
        printf("Decrement: %d\n", singleton->decrement(singleton));
    }
    return 0;
}