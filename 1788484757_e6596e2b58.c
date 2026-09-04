#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCE 1

typedef struct {
    int data;
    int instance_count;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance_count < MAX_INSTANCE) {
        instance.data = rand();
        instance.instance_count++;
    }
    return &instance;
}

void displayData() {
    Singleton* instance = getInstance();
    printf("Data: %d\n", instance->data);
}

int main() {
    srand(time(NULL));
    displayData();
    return 0;
}