#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int data;
    int (*increment)(struct Singleton*);
    int (*get_data)(struct Singleton*);
} Singleton;

static Singleton *instance = NULL;
static int instance_count = 0;

int Singleton_increment(Singleton *self) {
    self->data++;
    return self->data;
}

int Singleton_get_data(Singleton *self) {
    return self->data;
}

Singleton* get_singleton_instance() {
    if (instance_count < MAX_INSTANCE) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->increment = Singleton_increment;
        instance->get_data = Singleton_get_data;
        instance_count++;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    int num = rand() % 10;

    Singleton* singleton = get_singleton_instance();
    for (int i = 0; i < num; i++) {
        singleton->increment(singleton);
    }

    printf("Singleton data: %d\n", singleton->get_data(singleton));

    free(singleton);
    return 0;
}