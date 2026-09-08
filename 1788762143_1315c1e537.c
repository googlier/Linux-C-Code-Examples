#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.data = rand() % 100;
    return &instance;
}

void printData() {
    Singleton* instance = getInstance();
    printf("Data: %d\n", instance->data);
}

int main() {
    srand(time(NULL));
    printData();
    return 0;
}