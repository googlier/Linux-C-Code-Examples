#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define GET_SINGLETON(class) ((class*) singleton_get_instance())

typedef struct Singleton {
    void* (*get_instance)();
} Singleton;

void* singleton_get_instance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        initialized = 1;
        instance.get_instance = singleton_get_instance;
    }
    return &instance;
}

typedef struct Data {
    int value;
} Data;

Data* data_instance = NULL;

void* data_get_instance() {
    if (!data_instance) {
        data_instance = (Data*) malloc(sizeof(Data));
        data_instance->value = rand() % 100;
    }
    return data_instance;
}

// Factory Method Pattern
typedef struct Factory {
    void* (*create)();
} Factory;

Factory* factory_instance = NULL;

void* factory_get_instance() {
    if (!factory_instance) {
        factory_instance = (Factory*) malloc(sizeof(Factory));
        factory_instance->create = factory_get_instance;
    }
    return factory_instance;
}

void* factory_create() {
    return data_get_instance();
}

int main() {
    srand(time(NULL));

    Factory* factory = (Factory*) factory_get_instance();
    Data* data = (Data*) factory->create();

    printf("Random value: %d\n", data->value);

    return 0;
}