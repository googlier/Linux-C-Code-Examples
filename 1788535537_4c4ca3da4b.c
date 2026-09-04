#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int firstTime = 1;
    if (firstTime) {
        instance.data = rand() % 100;
        firstTime = 0;
    }
    return &instance;
}

int main() {
    srand(time(0));
    Singleton* instance = getInstance();
    printf("Data from Singleton: %d\n", instance->data);
    return 0;
}