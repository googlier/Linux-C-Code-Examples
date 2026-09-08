#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*get_value)();
    void (*set_value)(int);
} Singleton;

Singleton* Singleton_instance = NULL;

Singleton* get_singleton_instance() {
    if (Singleton_instance == NULL) {
        Singleton_instance = (Singleton*)malloc(sizeof(Singleton));
        Singleton_instance->value = 0;
        Singleton_instance->get_value = &get_value;
        Singleton_instance->set_value = &set_value;
    }
    return Singleton_instance;
}

int get_value() {
    return Singleton_instance->value;
}

void set_value(int val) {
    Singleton_instance->value = val;
}

// Problem: Generate a random number between 1 and 100 and print it using Singleton pattern

int main() {
    srand(time(NULL));
    int random_number = rand() % 100 + 1;

    Singleton* instance = get_singleton_instance();
    instance->set_value(random_number);

    printf("Random Number: %d\n", instance->get_value());

    return 0;
}