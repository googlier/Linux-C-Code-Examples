#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Design Pattern: Singleton

// Singleton Class
typedef struct {
    int value;
    int (*get_value)(void);
    void (*set_value)(int);
} Singleton;

// Singleton Instance
Singleton* singleton_instance = NULL;

// Singleton Constructor
Singleton* create_singleton() {
    if (singleton_instance == NULL) {
        singleton_instance = (Singleton*)malloc(sizeof(Singleton));
        singleton_instance->value = 0;
        singleton_instance->get_value = &get_singleton_value;
        singleton_instance->set_value = &set_singleton_value;
    }
    return singleton_instance;
}

// Get Singleton Value
int get_singleton_value() {
    return singleton_instance->value;
}

// Set Singleton Value
void set_singleton_value(int value) {
    singleton_instance->value = value;
}

// Main Function
int main() {
    srand(time(NULL));
    int random_value = rand() % 100;
    set_singleton_value(random_value);
    printf("Random Value: %d\n", get_singleton_value());
    return 0;
}