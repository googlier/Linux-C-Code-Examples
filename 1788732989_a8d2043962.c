#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*getValue)(void);
} Singleton;

Singleton* getInstance(void) {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % 100;
        instance.getValue = &getValue;
        initialized = 1;
    }
    return &instance;
}

int getValue(void) {
    return getInstance()->value;
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Random Value: %d\n", singleton->getValue());
    return 0;
}