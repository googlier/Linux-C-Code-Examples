#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {0, NULL};
    if (instance.instance == NULL) {
        instance.instance = &instance;
    }
    return instance.instance;
}

int main() {
    srand(time(NULL));
    Singleton *singleton = getInstance();
    singleton->value = rand() % 100;
    printf("Singleton Value: %d\n", singleton->value);
    return 0;
}