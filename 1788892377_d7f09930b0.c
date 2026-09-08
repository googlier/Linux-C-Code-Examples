#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1
typedef struct {
    int data;
} Singleton;

Singleton *getInstance() {
    static Singleton instance;
    static int created = 0;
    if (!created) {
        instance.data = rand();
        created = 1;
    }
    return &instance;
}

int main() {
    srand(time(NULL));
    Singleton *singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);
    return 0;
}