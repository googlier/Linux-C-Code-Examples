#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* singleton_instance = NULL;

Singleton* get_instance() {
    if (singleton_instance == NULL) {
        if (MAX_INSTANCES > 0) {
            singleton_instance = (Singleton*)malloc(sizeof(Singleton));
            singleton_instance->data = rand() % 100;
            MAX_INSTANCES--;
        }
    }
    return singleton_instance;
}

void free_instance() {
    if (singleton_instance != NULL) {
        free(singleton_instance);
        singleton_instance = NULL;
    }
}

int main() {
    srand(time(NULL));
    
    Singleton* instance1 = get_instance();
    Singleton* instance2 = get_instance();
    
    printf("Instance 1 data: %d\n", instance1->data);
    printf("Instance 2 data: %d\n", instance2->data);
    
    free_instance();
    free_instance();
    
    return 0;
}