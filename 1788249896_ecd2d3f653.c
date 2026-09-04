#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*get_value)();
} Singleton;

Singleton* instance = NULL;

Singleton* get_singleton_instance() {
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

// Factory Method Design Pattern
typedef struct {
    void (*create)();
} Factory;

void create_object() {
    printf("Object created with value: %d\n", get_singleton_instance()->get_value());
}

Factory factory = { create_object };

// Main function
int main() {
    srand(time(0));
    factory.create();
    return 0;
}