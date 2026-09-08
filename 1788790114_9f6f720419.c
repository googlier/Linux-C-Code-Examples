#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*get_value)();
} Singleton;

Singleton* instance = NULL;

Singleton* get_instance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->get_value = &get_value;
    }
    return instance;
}

int get_value() {
    return instance->value;
}

// Problem: Implement a function that returns a random value between 0 and 99
// and ensure that the value is the same for the duration of the program

int main() {
    srand(time(NULL));
    Singleton* singleton = get_instance();
    printf("Random value: %d\n", singleton->get_value());
    return 0;
}