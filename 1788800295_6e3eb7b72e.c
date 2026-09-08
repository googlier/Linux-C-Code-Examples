#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        if (instance == NULL) {
            printf("Memory allocation failed\n");
            exit(1);
        }
    }
    return instance;
}

// Strategy Pattern
typedef void (*Strategy)(int);

void strategyA(int data) {
    printf("Strategy A: %d\n", data * 2);
}

void strategyB(int data) {
    printf("Strategy B: %d\n", data + 10);
}

int main() {
    srand(time(NULL));
    
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);
    
    Strategy strategy = strategyA; // Choose strategy randomly
    if (rand() % 2 == 0) {
        strategy = strategyB;
    }
    
    strategy(singleton->data);
    
    free(singleton);
    
    return 0;
}