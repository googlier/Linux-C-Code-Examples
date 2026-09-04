#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int data;
} Singleton;

static Singleton *instance = NULL;
static int instance_count = 0;

Singleton* get_instance() {
    if (instance_count < MAX_INSTANCE) {
        if (instance == NULL) {
            instance = (Singleton*)malloc(sizeof(Singleton));
            instance->data = rand() % 100;
        }
        instance_count++;
    }
    return instance;
}

void free_instance() {
    if (instance != NULL) {
        free(instance);
        instance = NULL;
    }
}

// Problem: Generate a random number between 1 and 100 and store it in a singleton instance

int main() {
    srand(time(NULL));
    Singleton* singleton = get_instance();
    printf("Random number stored in singleton: %d\n", singleton->data);
    free_instance();
    return 0;
}