#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*get_data)();
} Singleton;

Singleton* singleton_instance = NULL;

Singleton* get_singleton_instance() {
    if (singleton_instance == NULL) {
        singleton_instance = (Singleton*)malloc(sizeof(Singleton));
        singleton_instance->data = rand() % 100;
        singleton_instance->get_data = &get_data_from_singleton;
    }
    return singleton_instance;
}

int get_data_from_singleton() {
    return singleton_instance->data;
}

int main() {
    srand(time(NULL));
    Singleton* instance = get_singleton_instance();
    printf("Data from Singleton: %d\n", instance->get_data());
    return 0;
}