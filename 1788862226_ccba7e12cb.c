#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define INSTANCE(type) ((type*)singleton_get_instance(type))

typedef struct Singleton {
    void (*init)();
    void (*method)();
    struct Singleton *instance;
} Singleton;

Singleton* singleton_get_instance(Singleton* self) {
    if (!self->instance) {
        self->instance = (Singleton*)malloc(sizeof(Singleton));
        self->instance->init = self->init;
        self->instance->method = self->method;
        self->instance->instance = NULL;
    }
    return self->instance;
}

void singleton_init(Singleton* self) {
    // Initialization logic here
    printf("Singleton instance created\n");
}

void singleton_method(Singleton* self) {
    // Method logic here
    printf("Singleton method called\n");
}

Singleton singleton = {
    .init = singleton_init,
    .method = singleton_method,
    .instance = NULL
};

int main() {
    srand(time(NULL));
    int choice = rand() % 2;

    if (choice == 0) {
        INSTANCE(Singleton)->method(INSTANCE(Singleton));
    } else {
        INSTANCE(Singleton)->init(INSTANCE(Singleton));
    }

    return 0;
}