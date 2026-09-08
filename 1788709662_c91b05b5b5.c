#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
    int (*get_data)(struct Singleton*);
    void (*set_data)(struct Singleton*, int);
} Singleton;

static Singleton* instance = NULL;
static int instance_count = 0;

Singleton* get_singleton_instance() {
    if (instance_count < MAX_INSTANCES) {
        if (instance == NULL) {
            instance = (Singleton*)malloc(sizeof(Singleton));
            instance->data = 0;
            instance->get_data = (int (*)(struct Singleton*)) &get_data;
            instance->set_data = (void (*)(struct Singleton*, int)) &set_data;
            instance_count++;
        }
    }
    return instance;
}

int get_data(Singleton* self) {
    return self->data;
}

void set_data(Singleton* self, int value) {
    self->data = value;
}

int main() {
    srand(time(NULL));

    Singleton* singleton = get_singleton_instance();
    int random_value = rand() % 100;

    singleton->set_data(singleton, random_value);

    printf("Singleton Data: %d\n", singleton->get_data(singleton));

    return 0;
}