#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
typedef struct {
    int data;
    int (*increment)(struct Singleton*);
    int (*decrement)(struct Singleton*);
    int (*get_data)(struct Singleton*);
} Singleton;

Singleton* get_instance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->increment = &increment;
        instance->decrement = &decrement;
        instance->get_data = &get_data;
    }
    return instance;
}

int increment(Singleton* self) {
    return ++self->data;
}

int decrement(Singleton* self) {
    return --self->data;
}

int get_data(Singleton* self) {
    return self->data;
}

int main() {
    srand(time(0));
    int operation = rand() % 3;
    Singleton* instance = get_instance();

    switch (operation) {
        case 0:
            printf("Incremented: %d\n", instance->increment(instance));
            break;
        case 1:
            printf("Decremented: %d\n", instance->decrement(instance));
            break;
        case 2:
            printf("Current Data: %d\n", instance->get_data(instance));
            break;
    }

    free(instance);
    return 0;
}