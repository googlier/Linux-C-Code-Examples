#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*getValue)();
} Singleton;

Singleton* getInstance(int initialValue) {
    static Singleton instance = { initialValue, NULL };
    if (instance.getValue == NULL) {
        instance.getValue = &(instance.value);
    }
    return &instance;
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;
    Singleton* singletonInstance = getInstance(randomValue);
    printf("Singleton Value: %d\n", (*singletonInstance->getValue)());
    return 0;
}