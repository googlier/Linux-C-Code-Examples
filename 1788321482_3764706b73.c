#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton pattern
typedef struct {
    int data;
    int (*get_data)(struct Singleton*);
} Singleton;

Singleton* instance = NULL;

Singleton* get_instance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % MAX;
    }
    return instance;
}

int get_data(Singleton* s) {
    return s->data;
}

// Factory pattern
typedef struct {
    int (*create_object)();
} Factory;

Factory* factory;

void set_factory(Factory* f) {
    factory = f;
}

Singleton* create_singleton() {
    return get_instance();
}

Factory* get_factory() {
    Factory* f = (Factory*)malloc(sizeof(Factory));
    f->create_object = create_singleton;
    return f;
}

int main() {
    srand(time(0));
    set_factory(get_factory());
    Singleton* s = factory->create_object();
    printf("Random number: %d\n", s->get_data(s));
    return 0;
}