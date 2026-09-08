#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % MAX_NUM;
    }
    return instance;
}

void displayValue() {
    Singleton* instance = getInstance();
    printf("Random Value: %d\n", instance->value);
}

int main() {
    srand(time(NULL));
    displayValue();
    return 0;
}