#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int data;
    int* (*get_data)(void);
    void (*set_data)(int);
} Singleton;

Singleton* singleton_instance = NULL;

int* get_data(void) {
    return &singleton_instance->data;
}

void set_data(int value) {
    singleton_instance->data = value;
}

Singleton* get_singleton_instance(void) {
    if (singleton_instance == NULL) {
        singleton_instance = (Singleton*)malloc(sizeof(Singleton));
        singleton_instance->data = 0;
        singleton_instance->get_data = get_data;
        singleton_instance->set_data = set_data;
    }
    return singleton_instance;
}

int main() {
    srand(time(NULL));
    int random_value = rand() % 100;
    Singleton* instance = get_singleton_instance();
    instance->set_data(random_value);
    printf("Random value set in Singleton: %d\n", *(instance->get_data()));
    return 0;
}