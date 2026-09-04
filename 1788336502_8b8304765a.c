#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    static int instanceCount = 0;

    if (instanceCount < MAX_INSTANCES) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instanceCount++;
    }

    return instance;
}

int main() {
    srand(time(0));

    Singleton* singleton1 = getInstance();
    Singleton* singleton2 = getInstance();

    if (singleton1 == singleton2) {
        printf("Singleton instance reused: %d\n", singleton1->data);
    } else {
        printf("Error: Multiple instances created.\n");
    }

    free(singleton1);
    free(singleton2);

    return 0;
}