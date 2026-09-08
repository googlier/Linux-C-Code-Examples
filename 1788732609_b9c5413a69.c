#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct {
    int data;
    int (*get_data)(void*);
    void (*set_data)(void*, int);
} Singleton;

Singleton* instance = NULL;

Singleton* get_instance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->get_data = &get_data;
        instance->set_data = &set_data;
    }
    return instance;
}

int get_data(void* obj) {
    Singleton* s = (Singleton*)obj;
    return s->data;
}

void set_data(void* obj, int value) {
    Singleton* s = (Singleton*)obj;
    s->data = value;
}

int main() {
    srand(time(NULL));
    int random_value = rand() % 100;

    Singleton* singleton = get_instance();
    singleton->set_data(singleton, random_value);

    printf("Random Value: %d\n", singleton->get_data(singleton));

    free(singleton);
    return 0;
}