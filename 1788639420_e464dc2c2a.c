#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*get_value)(void);
    void (*set_value)(int);
} Singleton;

Singleton* singleton_instance = NULL;

Singleton* get_singleton_instance(void) {
    if (singleton_instance == NULL) {
        singleton_instance = (Singleton*)malloc(sizeof(Singleton));
        singleton_instance->value = 0;
        singleton_instance->get_value = &get_value;
        singleton_instance->set_value = &set_value;
    }
    return singleton_instance;
}

int get_value(void) {
    return singleton_instance->value;
}

void set_value(int value) {
    singleton_instance->value = value;
}

// Problem: Implement a function to generate a random number between 1 and 100
// and store it in the singleton instance. Then, create another function to
// retrieve the random number.

int generate_random_number(void) {
    srand(time(NULL));
    return (rand() % 100) + 1;
}

int main(void) {
    Singleton* instance = get_singleton_instance();
    instance->set_value(generate_random_number());
    printf("Random Number: %d\n", instance->get_value());
    return 0;
}