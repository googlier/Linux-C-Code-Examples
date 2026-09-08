#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

int main() {
    srand(time(NULL));

    int data = rand() % 100;
    Singleton* instance1 = getInstance(data);
    Singleton* instance2 = getInstance(data + 1);

    printf("Instance 1 Data: %d\n", instance1->data);
    printf("Instance 2 Data: %d\n", instance2->data);

    if (instance1 == instance2) {
        printf("Both instances are the same.\n");
    } else {
        printf("Instances are different.\n");
    }

    free(instance1);
    free(instance2);

    return 0;
}