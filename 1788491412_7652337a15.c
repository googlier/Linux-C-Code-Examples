#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*get_value)(struct Singleton*);
    void (*set_value)(struct Singleton*, int);
} Singleton;

Singleton* Singleton_instance = NULL;

Singleton* get_Singleton_instance() {
    if (Singleton_instance == NULL) {
        Singleton_instance = (Singleton*)malloc(sizeof(Singleton));
        Singleton_instance->value = 0;
        Singleton_instance->get_value = &Singleton_get_value;
        Singleton_instance->set_value = &Singleton_set_value;
    }
    return Singleton_instance;
}

int Singleton_get_value(Singleton* instance) {
    return instance->value;
}

void Singleton_set_value(Singleton* instance, int value) {
    instance->value = value;
}

int main() {
    srand(time(0));
    Singleton* singleton = get_Singleton_instance();
    int new_value = rand() % 100;
    singleton->set_value(singleton, new_value);
    printf("Singleton Value: %d\n", singleton->get_value(singleton));
    return 0;
}