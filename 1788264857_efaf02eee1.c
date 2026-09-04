#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int data;
    int* (*get_data)(struct Singleton*);
    void (*set_data)(struct Singleton*, int);
} Singleton;

Singleton* Singleton_instance = NULL;

int* Singleton_get_data(Singleton* s) {
    return &(s->data);
}

void Singleton_set_data(Singleton* s, int value) {
    s->data = value;
}

Singleton* get_singleton_instance() {
    if (Singleton_instance == NULL) {
        Singleton_instance = (Singleton*)malloc(sizeof(Singleton));
        Singleton_instance->get_data = Singleton_get_data;
        Singleton_instance->set_data = Singleton_set_data;
        Singleton_instance->data = 0;
    }
    return Singleton_instance;
}

int main() {
    srand(time(0));
    Singleton* instance = get_singleton_instance();
    int random_value = rand() % 100;
    instance->set_data(instance, random_value);
    printf("Random Value: %d\n", *(instance->get_data(instance)));
    free(instance);
    return 0;
}