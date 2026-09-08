#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*get_data)(struct Singleton*);
    void (*set_data)(struct Singleton*, int);
} Singleton;

Singleton* get_instance() {
    static Singleton instance = {0, NULL, NULL};
    if (instance.get_data == NULL) {
        instance.get_data = &instance_get_data;
        instance.set_data = &instance_set_data;
    }
    return &instance;
}

int instance_get_data(Singleton* instance) {
    return instance->data;
}

void instance_set_data(Singleton* instance, int value) {
    instance->data = value;
}

// Factory Design Pattern
typedef struct {
    int (*create)(int);
} Factory;

int create_object(int value) {
    Singleton* instance = get_instance();
    instance_set_data(instance, value);
    return instance_get_data(instance);
}

Factory factory = {&create_object};

// Main function to demonstrate the design patterns
int main() {
    srand(time(NULL));
    int random_value = rand() % 100;
    int result = factory.create(random_value);
    printf("Random value created: %d\n", result);
    return 0;
}