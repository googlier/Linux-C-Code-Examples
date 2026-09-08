#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int firstCall = 1;
    if(firstCall) {
        instance.value = rand();
        firstCall = 0;
    }
    return &instance;
}

void useSingleton() {
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);
}

int main() {
    srand(time(NULL));
    useSingleton();
    return 0;
}