#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

void displayData() {
    Singleton *singleton = getInstance();
    printf("Data: %d\n", singleton->data);
}

int main() {
    srand(time(0));
    displayData();
    return 0;
}