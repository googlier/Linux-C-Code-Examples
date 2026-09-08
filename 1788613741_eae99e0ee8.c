#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int value;
    struct Singleton* instance;
};

struct Singleton* getInstance() {
    static struct Singleton instance = {0, NULL};
    if (instance.instance == NULL) {
        instance.instance = &instance;
    }
    return instance.instance;
}

// Factory Method Design Pattern
typedef struct Factory {
    struct Singleton* (*create)();
} Factory;

struct Factory factory = {getInstance};

// Usage
int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;
    getInstance()->value = randomValue;
    printf("Singleton Value: %d\n", getInstance()->value);
    return 0;
}