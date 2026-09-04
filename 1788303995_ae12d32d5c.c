#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton *getInstance(int data) {
    static Singleton *instances[MAX_INSTANCES] = {NULL};
    static int count = 0;

    if (count < MAX_INSTANCES) {
        if (instances[count] == NULL) {
            instances[count] = (Singleton *)malloc(sizeof(Singleton));
            instances[count]->data = data;
            instances[count]->instance = instances[count];
        }
        count++;
        return instances[count - 1];
    } else {
        return NULL;
    }
}

// Function to generate a random integer
int generateRandom() {
    return rand() % 100;
}

int main() {
    srand(time(NULL));
    int randomData = generateRandom();
    Singleton *singletonInstance = getInstance(randomData);

    if (singletonInstance != NULL) {
        printf("Singleton Data: %d\n", singletonInstance->data);
    } else {
        printf("Failed to create Singleton instance\n");
    }

    return 0;
}