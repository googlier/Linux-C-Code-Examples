#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*get_value)();
    void (*set_value)(int);
} Singleton;

Singleton* singleton_instance = NULL;

Singleton* get_singleton_instance() {
    if (singleton_instance == NULL) {
        singleton_instance = (Singleton*)malloc(sizeof(Singleton));
        singleton_instance->value = 0;
        singleton_instance->get_value = (int(*)())get_singleton_instance;
        singleton_instance->set_value = (void(*)(int))set_singleton_instance;
    }
    return singleton_instance;
}

void set_singleton_instance(int value) {
    singleton_instance->value = value;
}

int main() {
    srand(time(NULL));
    int random_value = rand() % 100;

    get_singleton_instance()->set_value(random_value);

    printf("Random value: %d\n", get_singleton_instance()->get_value());

    return 0;
}