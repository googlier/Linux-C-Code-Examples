#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*get_value)();
    void (*set_value)(int);
} Singleton;

Singleton* instance = NULL;

Singleton* get_singleton() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = 0;
        instance->get_value = &get_value;
        instance->set_value = &set_value;
    }
    return instance;
}

int get_value() {
    return instance->value;
}

void set_value(int val) {
    instance->value = val;
}

int main() {
    srand(time(NULL));
    int num = rand() % 100;

    Singleton* singleton = get_singleton();
    singleton->set_value(num);

    printf("Random number: %d\n", singleton->get_value());

    free(singleton);
    return 0;
}