#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = rand() % MAX;
        initialized = 1;
    }
    return &instance;
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Random Number: %d\n", singleton->data);

    return 0;
}