#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
    int (*get_value)();
    void (*set_value)(int);
} Singleton;

Singleton* singleton_instance = NULL;

Singleton* get_singleton_instance() {
    if (singleton_instance == NULL) {
        singleton_instance = (Singleton*)malloc(sizeof(Singleton));
        singleton_instance->value = 0;
        singleton_instance->get_value = (int (*)())singleton_get_value;
        singleton_instance->set_value = (void (*)(int))singleton_set_value;
    }
    return singleton_instance;
}

int singleton_get_value() {
    return singleton_instance->value;
}

void singleton_set_value(int value) {
    singleton_instance->value = value;
}

// Problem: Generate a random number between 1 and 100 and store it in the singleton instance

int main() {
    srand(time(0));
    int random_number = rand() % 100 + 1;
    singleton_set_value(random_number);
    printf("Random number: %d\n", singleton_get_value());
    return 0;
}