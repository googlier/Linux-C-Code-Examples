#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton design pattern implementation in C

typedef struct {
    int value;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton instance;
    instance.value = value;
    return &instance;
}

int main() {
    Singleton* singleton1 = getInstance(10);
    Singleton* singleton2 = getInstance(20);

    printf("singleton1 value: %d\n", singleton1->value);
    printf("singleton2 value: %d\n", singleton2->value);

    if (singleton1 == singleton2) {
        printf("singleton1 and singleton2 are the same instance\n");
    } else {
        printf("singleton1 and singleton2 are different instances\n");
    }

    return 0;
}