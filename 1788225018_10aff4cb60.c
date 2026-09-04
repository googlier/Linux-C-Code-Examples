#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
    int instance_count;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance[MAX_INSTANCES] = {NULL};
    int index = rand() % MAX_INSTANCES;

    if (instance[index] == NULL) {
        instance[index] = (Singleton*)malloc(sizeof(Singleton));
        instance[index]->value = rand();
        instance[index]->instance_count = 1;
    } else {
        instance[index]->instance_count++;
    }

    return instance[index];
}

void displaySingleton(Singleton *singleton) {
    printf("Singleton Value: %d, Instance Count: %d\n", singleton->value, singleton->instance_count);
}

int main() {
    srand(time(NULL));

    Singleton *singleton1 = getInstance();
    Singleton *singleton2 = getInstance();
    Singleton *singleton3 = getInstance();

    displaySingleton(singleton1);
    displaySingleton(singleton2);
    displaySingleton(singleton3);

    return 0;
}