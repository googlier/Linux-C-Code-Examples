#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int* (*add_data)(int);
    int* (*get_data)(void);
} Singleton;

Singleton* instance = NULL;

int* add_data(int value) {
    instance->data += value;
    return &instance->data;
}

int* get_data(void) {
    return &instance->data;
}

Singleton* get_instance(void) {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->add_data = add_data;
        instance->get_data = get_data;
    }
    return instance;
}

// Problem: Generate a random number and add it to the singleton data

int main() {
    srand(time(NULL));
    int random_number = rand() % 100;
    Singleton* singleton = get_instance();
    *(singleton->add_data(random_number));
    printf("Random Number: %d\n", random_number);
    printf("Singleton Data: %d\n", *singleton->get_data());
    return 0;
}