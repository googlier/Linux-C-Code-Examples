#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

static Singleton *instances[MAX_INSTANCES] = {NULL};

Singleton* getInstance() {
    if (instances[0] == NULL) {
        instances[0] = (Singleton*)malloc(sizeof(Singleton));
        instances[0]->data = rand() % 100;
    }
    return instances[0];
}

void freeInstance() {
    if (instances[0] != NULL) {
        free(instances[0]);
        instances[0] = NULL;
    }
}

int main() {
    srand(time(NULL));
    
    Singleton *singleton1 = getInstance();
    printf("Singleton Data: %d\n", singleton1->data);
    
    Singleton *singleton2 = getInstance();
    printf("Singleton Data: %d\n", singleton2->data);
    
    freeInstance();
    
    return 0;
}