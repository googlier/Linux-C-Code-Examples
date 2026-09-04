#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int data;
    int (*get_data)(struct Singleton*);
    void (*set_data)(struct Singleton*, int);
} Singleton;

Singleton* singleton_instance = NULL;
int instance_count = 0;

Singleton* get_singleton_instance(int data) {
    if (instance_count < MAX_INSTANCE) {
        singleton_instance = (Singleton*)malloc(sizeof(Singleton));
        singleton_instance->data = data;
        singleton_instance->get_data = &get_data;
        singleton_instance->set_data = &set_data;
        instance_count++;
    }
    return singleton_instance;
}

int get_data(Singleton* instance) {
    return instance->data;
}

void set_data(Singleton* instance, int new_data) {
    instance->data = new_data;
}

// Problem: Generate a random number between 1 and 100 and store it in a Singleton instance

int main() {
    srand(time(0));
    int random_number = rand() % 100 + 1;
    Singleton* singleton = get_singleton_instance(random_number);
    printf("Random number: %d\n", singleton->get_data(singleton));
    singleton->set_data(singleton, 0);
    return 0;
}