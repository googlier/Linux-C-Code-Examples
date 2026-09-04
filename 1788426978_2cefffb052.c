#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* singleton_instance = NULL;
int instance_count = 0;

Singleton* get_singleton_instance(int data) {
    if (instance_count >= MAX_INSTANCES) {
        return NULL;
    }
    if (singleton_instance == NULL) {
        singleton_instance = (Singleton*)malloc(sizeof(Singleton));
        if (singleton_instance == NULL) {
            return NULL;
        }
        singleton_instance->data = data;
        instance_count++;
    } else {
        singleton_instance->data = data;
    }
    return singleton_instance;
}

// Problem: Generate a random number between 1 and 100 and store it in a singleton instance

int main() {
    srand(time(NULL));
    int random_number = rand() % 100 + 1;
    Singleton* instance = get_singleton_instance(random_number);
    if (instance != NULL) {
        printf("Random number stored in singleton instance: %d\n", instance->data);
    } else {
        printf("Failed to create singleton instance\n");
    }
    return 0;
}