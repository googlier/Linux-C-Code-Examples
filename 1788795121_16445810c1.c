#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*get_data)(void*);
} Singleton;

Singleton* instance = NULL;

Singleton* get_instance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->get_data = &get_instance->data;
    }
    return instance;
}

// Factory Method Pattern
typedef struct {
    void (*create)(void*);
} Factory;

void create_singleton(void* data) {
    Singleton* singleton = (Singleton*)data;
    singleton->data = rand() % 100;
}

Factory* get_factory() {
    static Factory factory = {create_singleton};
    return &factory;
}

int main() {
    srand(time(NULL));

    Factory* factory = get_factory();
    Singleton* singleton = (Singleton*)malloc(sizeof(Singleton));
    factory->create(singleton);

    printf("Singleton Data: %d\n", singleton->get_data(singleton));

    free(singleton);

    return 0;
}