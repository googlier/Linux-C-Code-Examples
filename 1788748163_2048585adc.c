#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

#define MAX_INSTANCE 1

static struct Singleton *instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* getInstance(int data) {
    if (instance == NULL && MAX_INSTANCE > 0) {
        instance = (struct Singleton*) malloc(sizeof(struct Singleton));
        if (instance == NULL) {
            fprintf(stderr, "Memory allocation failed\n");
            exit(1);
        }
        instance->data = data;
        MAX_INSTANCE--;
    }
    return instance;
}

void freeInstance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
        MAX_INSTANCE = 1;
    }
}

// Problem: Implement a program that uses the Singleton design pattern to create a single instance of a struct that holds a random integer between 1 and 100. The program should ensure that only one instance of this struct is created, and any subsequent requests for an instance should return the same instance.

int main() {
    srand(time(NULL));
    int random_data = rand() % 100 + 1;
    struct Singleton* singleton = getInstance(random_data);

    printf("Singleton data: %d\n", singleton->data);

    freeInstance();

    return 0;
}