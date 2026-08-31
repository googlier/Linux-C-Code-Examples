#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*get_value)();
    void (*set_value)(int);
} Singleton;

Singleton* instance = NULL;

Singleton* getInstance() {
    if(instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = 0;
        instance->get_value = &(instance->get_value);
        instance->set_value = &(instance->set_value);
    }
    return instance;
}

int get_value() {
    return getInstance()->value;
}

void set_value(int val) {
    getInstance()->value = val;
}

// Problem: Implement a function that generates a random number between 1 and 100 and returns it using the Singleton pattern.

int main() {
    srand(time(0));
    int random_number = rand() % 100 + 1;
    set_value(random_number);
    printf("Random Number: %d\n", get_value());
    return 0;
}