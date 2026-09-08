#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE singleton_instance

static struct Singleton* singleton_instance = NULL;

struct Singleton {
    int data;
};

struct Singleton* SingletonGetInstance() {
    if (singleton_instance == NULL) {
        singleton_instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        if (singleton_instance == NULL) {
            printf("Memory allocation failed\n");
            exit(1);
        }
        singleton_instance->data = rand() % 100;
    }
    return singleton_instance;
}

void SingletonSetData(int data) {
    struct Singleton* instance = SingletonGetInstance();
    instance->data = data;
}

int SingletonGetData() {
    struct Singleton* instance = SingletonGetInstance();
    return instance->data;
}

int main() {
    srand(time(0));

    // Using Singleton pattern
    SingletonSetData(42);
    printf("Singleton Data: %d\n", SingletonGetData());

    // Freeing the allocated memory
    struct Singleton* instance = SingletonGetInstance();
    free(instance);

    return 0;
}