#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int *data;
    int size;
} Singleton;

Singleton *get_instance(int size) {
    static Singleton *instance = NULL;
    static int instance_count = 0;

    if (instance_count >= MAX_INSTANCES) {
        fprintf(stderr, "Too many instances\n");
        return NULL;
    }

    if (instance == NULL) {
        instance = (Singleton *)malloc(sizeof(Singleton));
        instance->data = (int *)malloc(size * sizeof(int));
        instance->size = size;
        srand(time(NULL));
        for (int i = 0; i < size; i++) {
            instance->data[i] = rand() % 100;
        }
        instance_count++;
    }

    return instance;
}

void print_data(Singleton *instance) {
    if (instance != NULL) {
        for (int i = 0; i < instance->size; i++) {
            printf("%d ", instance->data[i]);
        }
        printf("\n");
    }
}

int main() {
    Singleton *instance1 = get_instance(5);
    print_data(instance1);

    Singleton *instance2 = get_instance(10);
    print_data(instance2);

    return 0;
}