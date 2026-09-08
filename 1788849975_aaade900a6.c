#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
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
    srand(time(NULL));
    Singleton* singleton1 = getInstance();
    Singleton* singleton2 = getInstance();
    printf("Singleton value: %d\n", singleton1->value);
    printf("Singleton value from another instance: %d\n", singleton2->value);
    if (singleton1 == singleton2) {
        printf("Both instances are the same\n");
    } else {
        printf("Both instances are different\n");
    }
    return 0;
}