#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
    int instance_count;
} Singleton;

Singleton* get_instance() {
    static Singleton instances[MAX_INSTANCES];
    static int count = 0;
    if (count >= MAX_INSTANCES) {
        fprintf(stderr, "Error: Too many instances\n");
        return NULL;
    }
    return &instances[count++];
}

// Factory Method Design Pattern
typedef struct {
    int (*create)(int);
} FactoryMethod;

int create_instance(int value) {
    Singleton* instance = get_instance();
    if (instance == NULL) {
        return -1;
    }
    instance->data = value;
    return 0;
}

FactoryMethod factory = {create_instance};

int main() {
    srand(time(NULL));
    int random_value = rand() % 100;

    if (factory.create(random_value) != 0) {
        printf("Failed to create instance\n");
        return 1;
    }

    Singleton* instance = get_instance();
    printf("Random value stored in instance: %d\n", instance->data);

    return 0;
}