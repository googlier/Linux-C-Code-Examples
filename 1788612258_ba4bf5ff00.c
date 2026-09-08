#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*increment)(void);
    int (*get_value)(void);
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = 0;
        instance.increment = &increment;
        instance.get_value = &get_value;
        initialized = 1;
    }
    return &instance;
}

int increment() {
    Singleton* instance = getInstance();
    instance->value++;
    return instance->value;
}

int get_value() {
    Singleton* instance = getInstance();
    return instance->value;
}

// Problem: Generate a random number between 1 and 100 and allow incrementing it using a singleton instance.

int main() {
    srand(time(NULL));
    int random_number = rand() % 100 + 1;
    printf("Random Number: %d\n", random_number);

    Singleton* singleton = getInstance();
    printf("Initial Value: %d\n", singleton->get_value());
    printf("Incremented Value: %d\n", singleton->increment());

    return 0;
}