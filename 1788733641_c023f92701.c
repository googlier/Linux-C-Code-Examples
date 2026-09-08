#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.value = rand() % 100;
        instance.instance = &instance;
    }
    return instance.instance;
}

int main() {
    srand(time(0));
    Singleton *singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);
    return 0;
}