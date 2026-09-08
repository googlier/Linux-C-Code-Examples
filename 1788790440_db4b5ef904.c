#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
typedef struct {
    int value;
    int (*increment)(struct Singleton*);
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.value == 0) {
        instance.value = rand() % 100;
        instance.increment = &increment;
    }
    return &instance;
}

int increment(Singleton* self) {
    self->value += 10;
    return self->value;
}

int main() {
    srand(time(0));
    Singleton* singleton = getInstance();
    printf("Initial Value: %d\n", singleton->value);
    printf("Incremented Value: %d\n", singleton->increment(singleton));
    printf("Incremented Value: %d\n", singleton->increment(singleton));
    return 0;
}