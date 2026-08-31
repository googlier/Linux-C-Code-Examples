```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

void setValue(Singleton* instance, int value) {
    instance->value = value;
}

int getValue(Singleton* instance) {
    return instance->value;
}

int main() {
    srand(time(0));
    int randomValue = rand() % 100;

    Singleton* singleton = getInstance();
    setValue(singleton, randomValue);

    printf("Random value set in Singleton: %d\n", getValue(singleton));

    return 0;
}
```