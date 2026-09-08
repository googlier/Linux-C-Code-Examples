#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int firstTime = 1;
    if (firstTime) {
        instance.value = rand() % 100;
        firstTime = 0;
    }
    return &instance;
}

// Factory Design Pattern
typedef struct {
    void (*create)(void);
} Factory;

void createSingleton(void) {
    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);
}

Factory factory = {createSingleton};

int main() {
    srand(time(NULL));
    factory.create();
    return 0;
}