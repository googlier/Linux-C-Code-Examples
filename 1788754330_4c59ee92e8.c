#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void executeAdd(int num) {
    Singleton* instance = getInstance(num);
    printf("Added: %d\n", instance->data);
}

void executeSubtract(int num) {
    Singleton* instance = getInstance(num);
    printf("Subtracted: %d\n", instance->data);
}

Strategy strategies[] = {
    { executeAdd },
    { executeSubtract }
};

int main() {
    srand(time(NULL));
    int choice = rand() % 2;
    strategies[choice].execute(rand() % 100);
    return 0;
}