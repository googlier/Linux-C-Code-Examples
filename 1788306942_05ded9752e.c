#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    static int instance_count = 0;

    if (instance_count < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance_count++;
    }

    return instance;
}

int main() {
    srand(time(NULL));

    Singleton* instance1 = getInstance();
    Singleton* instance2 = getInstance();

    printf("Instance 1 Value: %d\n", instance1->value);
    printf("Instance 2 Value: %d\n", instance2->value);

    if (instance1 == instance2) {
        printf("Singleton Pattern is working correctly.\n");
    } else {
        printf("Singleton Pattern is not working correctly.\n");
    }

    free(instance1);
    free(instance2);

    return 0;
}