#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define GET_SINGLETON(class) ((class*)singleton_get_instance())

typedef struct Singleton {
    int data;
    struct Singleton* (*get_instance)();
} Singleton;

Singleton* singleton_instance = NULL;

Singleton* singleton_get_instance() {
    if (singleton_instance == NULL) {
        singleton_instance = (Singleton*)malloc(sizeof(Singleton));
        if (singleton_instance == NULL) {
            exit(1);
        }
        singleton_instance->data = rand() % 100;
        singleton_instance->get_instance = singleton_get_instance;
    }
    return singleton_instance;
}

int main() {
    srand(time(NULL));
    printf("Random Data from Singleton: %d\n", GET_SINGLETON(Singleton)->data);
    return 0;
}