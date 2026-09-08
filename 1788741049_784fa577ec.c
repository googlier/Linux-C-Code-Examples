#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton instance[MAX_INSTANCE];
    static int instanceCount = 0;
    if (instanceCount < MAX_INSTANCE) {
        instance[instanceCount].data = data;
        instanceCount++;
        return &instance[0];
    }
    return NULL;
}

int main() {
    srand(time(0));
    int randomData = rand() % 100;
    Singleton* singleton = getInstance(randomData);
    if (singleton != NULL) {
        printf("Singleton data: %d\n", singleton->data);
    } else {
        printf("Singleton instance limit reached\n");
    }
    return 0;
}