#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    int (*getData)(void);
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;

    if (!initialized) {
        instance.data = rand() % 100;
        instance.getData = &getData;
        initialized = 1;
    }

    return &instance;
}

int getData() {
    Singleton* instance = getInstance();
    return instance->data;
}

int main() {
    srand(time(0));
    printf("Random Number: %d\n", getInstance()->getData());
    return 0;
}