#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int data;
} Singleton;

Singleton *getInstance() {
    static Singleton *instance = NULL;
    static int instance_count = 0;

    if (instance == NULL) {
        if (instance_count < MAX_INSTANCE) {
            instance = (Singleton *)malloc(sizeof(Singleton));
            instance->data = rand() % 100;
            instance_count++;
        } else {
            fprintf(stderr, "Too many instances\n");
            exit(EXIT_FAILURE);
        }
    }

    return instance;
}

int main() {
    srand(time(0));

    Singleton *singleton1 = getInstance();
    Singleton *singleton2 = getInstance();

    if (singleton1 == singleton2) {
        printf("Same instance: Data = %d\n", singleton1->data);
    } else {
        printf("Different instances\n");
    }

    free(singleton1);

    return 0;
}