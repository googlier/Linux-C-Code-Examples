#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
    int (*get_value)();
    void (*set_value)(int);
} Singleton;

Singleton* instance = NULL;

Singleton* get_instance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = 0;
        instance->get_value = (int(*)())get_instance;
        instance->set_value = (void(*)(int))set_instance;
    }
    return instance;
}

void set_instance(int value) {
    instance->value = value;
}

int main() {
    srand(time(NULL));

    Singleton* singleton = get_instance();
    int random_value = rand() % 100;

    singleton->set_value(random_value);
    printf("Singleton value: %d\n", singleton->get_value());

    return 0;
}