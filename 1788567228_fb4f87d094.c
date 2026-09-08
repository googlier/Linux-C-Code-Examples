#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct {
    int data;
    int (*get_data)(void*);
    void (*set_data)(void*, int);
} Singleton;

Singleton* singleton_instance = NULL;

int get_data(void* instance) {
    Singleton* instance_ptr = (Singleton*)instance;
    return instance_ptr->data;
}

void set_data(void* instance, int value) {
    Singleton* instance_ptr = (Singleton*)instance;
    instance_ptr->data = value;
}

Singleton* get_singleton() {
    if (singleton_instance == NULL) {
        singleton_instance = (Singleton*)malloc(sizeof(Singleton));
        singleton_instance->get_data = get_data;
        singleton_instance->set_data = set_data;
        singleton_instance->data = 0;
    }
    return singleton_instance;
}

int main() {
    srand(time(NULL));
    int random_value = rand() % 100;

    Singleton* singleton = get_singleton();
    singleton->set_data(singleton, random_value);

    printf("Random Value: %d\n", singleton->get_data(singleton));

    return 0;
}