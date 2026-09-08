#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*get_data)(void*);
    void (*set_data)(void*, int);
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

int get_data(void* self) {
    Singleton* instance = (Singleton*)self;
    return instance->data;
}

void set_data(void* self, int value) {
    Singleton* instance = (Singleton*)self;
    instance->data = value;
}

// Problem: Implement a function to generate a random number between 1 and 100 and return it

int generate_random_number() {
    srand(time(NULL));
    return rand() % 100 + 1;
}

int main() {
    Singleton* singleton_instance = get_instance();
    int random_number = generate_random_number();
    singleton_instance->set_data(singleton_instance, random_number);
    printf("Random number: %d\n", singleton_instance->get_data(singleton_instance));
    return 0;
}