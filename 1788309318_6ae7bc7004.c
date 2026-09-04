#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*get_data)(struct Singleton*);
    void (*set_data)(struct Singleton*, int);
} Singleton;

Singleton* instance = NULL;

Singleton* get_instance() {
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->get_data = (int (*)(struct Singleton*)) &get_data;
        instance->set_data = (void (*)(struct Singleton*, int)) &set_data;
    }
    return instance;
}

int get_data(Singleton* self) {
    return self->data;
}

void set_data(Singleton* self, int value) {
    self->data = value;
}

// Problem: Generate a random number between 1 and 100 and store it in a singleton object
int main() {
    srand(time(NULL));
    int random_number = rand() % 100 + 1;

    Singleton* singleton = get_instance();
    singleton->set_data(singleton, random_number);

    printf("Random number: %d\n", singleton->get_data(singleton));

    free(singleton);
    return 0;
}