#include <stdio.h>
#include <stdlib.h>
#include <time.h>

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
    printf("Data: %d\n", singleton->data);
}

int main() {
    srand(time(NULL));
    displayData();
    return 0;
}