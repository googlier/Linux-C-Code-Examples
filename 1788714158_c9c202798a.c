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

int get_data(void* obj) {
    Singleton* s = (Singleton*)obj;
    return s->data;
}

void set_data(void* obj, int value) {
    Singleton* s = (Singleton*)obj;
    s->data = value;
}

// Problem: Generate a random number between 1 and 100 and store it in the singleton instance

int main() {
    srand(time(NULL));
    int random_number = rand() % 100 + 1;
    Singleton* singleton = get_instance();
    singleton->set_data(singleton, random_number);
    printf("Random number: %d\n", singleton->get_data(singleton));
    return 0;
}