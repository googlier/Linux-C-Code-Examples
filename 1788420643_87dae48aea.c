#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern

#define INSTANCE_SIZE 1

typedef struct {
    int data;
} Singleton;

static Singleton instance;

Singleton* getInstance() {
    static int initialized = 0;
    if (!initialized) {
        initialized = 1;
        instance.data = rand() % 100;
    }
    return &instance;
}

void displayData() {
    Singleton* obj = getInstance();
    printf("Data: %d\n", obj->data);
}

int main() {
    srand(time(NULL));
    displayData();
    return 0;
}