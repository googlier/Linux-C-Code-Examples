#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        instance.data = rand() % 100;
    }
    return instance.instance;
}

void displayData() {
    Singleton *singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);
}

int main() {
    srand(time(0));
    displayData();
    return 0;
}