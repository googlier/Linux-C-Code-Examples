#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    static int instance_count = 0;

    if (instance_count < MAX_INSTANCE) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
        instance_count++;
    }

    return instance;
}

int main() {
    srand(time(0));

    int random_data = rand() % 100;
    Singleton* singleton = getInstance(random_data);

    printf("Random Data: %d\n", singleton->data);

    return 0;
}