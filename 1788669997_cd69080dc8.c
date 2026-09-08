#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int value;
    int instance_count;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton instance[MAX_INSTANCES];
    int i;

    for (i = 0; i < MAX_INSTANCES; i++) {
        if (instance[i].instance_count == 0) {
            instance[i].value = value;
            instance[i].instance_count++;
            return &instance[i];
        }
    }
    return NULL;
}

void freeInstance(Singleton* instance) {
    if (instance != NULL && instance->instance_count > 0) {
        instance->instance_count--;
    }
}

// Problem: Generate a random number and store it in a Singleton instance
int main() {
    srand(time(NULL));
    int random_number = rand() % 100;

    Singleton* singleton = getInstance(random_number);
    if (singleton != NULL) {
        printf("Random number stored in Singleton: %d\n", singleton->value);
    } else {
        printf("Failed to get Singleton instance\n");
    }

    freeInstance(singleton);

    return 0;
}