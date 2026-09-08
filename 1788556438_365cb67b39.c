#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

void displayData() {
    Singleton* instance = getInstance();
    printf("Singleton Data: %d\n", instance->data);
}

int main() {
    srand(time(0));
    displayData();
    return 0;
}