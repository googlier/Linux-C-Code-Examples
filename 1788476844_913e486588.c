#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int data;
    int (*get_data)(void);
} Singleton;

Singleton* instance = NULL;

int get_data_singleton(void) {
    return instance->data;
}

Singleton* get_instance(void) {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->get_data = get_data_singleton;
    }
    return instance;
}

// Factory Pattern
typedef struct {
    Singleton* (*create_singleton)(void);
} Factory;

Factory* factory = NULL;

Factory* get_factory(void) {
    if (factory == NULL) {
        factory = (Factory*)malloc(sizeof(Factory));
        factory->create_singleton = get_instance;
    }
    return factory;
}

int main(void) {
    srand(time(0));
    Factory* factory = get_factory();
    Singleton* singleton = factory->create_singleton();
    printf("Data: %d\n", singleton->get_data());
    free(singleton);
    free(factory);
    return 0;
}