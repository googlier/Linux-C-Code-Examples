#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
    int count;
    struct Singleton *instances[MAX_INSTANCES];
} Singleton;

Singleton* getInstance(int value) {
    static Singleton instance;
    static int initialized = 0;

    if (!initialized) {
        instance.data = value;
        instance.count = 0;
        for (int i = 0; i < MAX_INSTANCES; i++) {
            instance.instances[i] = NULL;
        }
        initialized = 1;
    }

    if (instance.count < MAX_INSTANCES) {
        instance.instances[instance.count++] = &instance;
    }

    return &instance;
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;

    Singleton *singleton = getInstance(randomValue);
    printf("Singleton data: %d\n", singleton->data);

    return 0;
}