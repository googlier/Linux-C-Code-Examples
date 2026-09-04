#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*get_data)(struct Singleton*);
    void (*set_data)(struct Singleton*, int);
} Singleton;

Singleton* instance = NULL;

Singleton* get_instance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->get_data = &get_data;
        instance->set_data = &set_data;
    }
    return instance;
}

int get_data(Singleton* self) {
    return self->data;
}

void set_data(Singleton* self, int value) {
    self->data = value;
}

// Problem: Generate and print a random number between 1 and 100

int main() {
    srand(time(NULL));
    Singleton* singleton = get_instance();
    int random_number = rand() % 100 + 1;
    singleton->set_data(singleton, random_number);
    printf("Random Number: %d\n", singleton->get_data(singleton));
    return 0;
}