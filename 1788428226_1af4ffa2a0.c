#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM 100

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = rand() % MAX_NUM;
        initialized = 1;
    }
    return &instance;
}

int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    printf("Random Number: %d\n", singleton->data);

    return 0;
}