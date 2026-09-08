#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*get_data)(struct Singleton*);
    void (*set_data)(struct Singleton*, int);
} Singleton;

Singleton* singleton_instance = NULL;

Singleton* get_singleton_instance() {
    if (singleton_instance == NULL) {
        singleton_instance = (Singleton*)malloc(sizeof(Singleton));
        singleton_instance->data = 0;
        singleton_instance->get_data = &get_data;
        singleton_instance->set_data = &set_data;
    }
    return singleton_instance;
}

int get_data(Singleton* instance) {
    return instance->data;
}

void set_data(Singleton* instance, int value) {
    instance->data = value;
}

// Problem: Generate a random number and set it to the Singleton instance's data
int main() {
    srand(time(NULL));
    int random_number = rand() % 100;
    Singleton* instance = get_singleton_instance();
    instance->set_data(instance, random_number);
    printf("Random number set in Singleton: %d\n", instance->get_data(instance));
    return 0;
}