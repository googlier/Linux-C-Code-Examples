```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern Implementation
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        instance.value = rand() % 100;
    }
    return instance.instance;
}

int main() {
    srand(time(0));
    Singleton *singleton1 = getInstance();
    Singleton *singleton2 = getInstance();

    printf("Value from singleton1: %d\n", singleton1->value);
    printf("Value from singleton2: %d\n", singleton2->value);

    printf("Both pointers point to the same instance: %s\n", (singleton1 == singleton2) ? "true" : "false");

    return 0;
}
```