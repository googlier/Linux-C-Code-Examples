#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1
typedef struct {
    int data;
    int instance_count;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton instances[MAX_INSTANCES];
    if (instances[0].instance_count < MAX_INSTANCES) {
        instances[0].data = data;
        instances[0].instance_count++;
        return &instances[0];
    } else {
        printf("Singleton instance limit reached\n");
        return NULL;
    }
}

void useSingleton(Singleton* instance) {
    if (instance != NULL) {
        printf("Singleton data: %d\n", instance->data);
    } else {
        printf("Singleton instance not available\n");
    }
}

// Problem: Generate a random number between 1 and 100 and use Singleton pattern to store and retrieve it

int main() {
    srand(time(0));
    int random_number = rand() % 100 + 1;
    Singleton* singletonInstance = getInstance(random_number);
    useSingleton(singletonInstance);
    return 0;
}