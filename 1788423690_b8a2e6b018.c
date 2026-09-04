#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define GET_SINGLETON_INSTANCE(type) ((type*)singleton_get_instance(#type))

typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

void* singleton_get_instance(const char* type) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
        instance->instance = instance;
    }
    return instance;
}

int main() {
    srand(time(NULL));
    int random_number = rand() % 100;

    Singleton *singleton = GET_SINGLETON_INSTANCE(Singleton);
    singleton->data = random_number;

    printf("Random number: %d\n", singleton->data);

    return 0;
}