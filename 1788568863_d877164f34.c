#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Design Pattern
typedef struct {
    int value;
    int (*get_value)();
    void (*set_value)(int);
} Singleton;

Singleton* SingletonGetInstance() {
    static Singleton instance = {0};
    return &instance;
}

int SingletonGetValue() {
    Singleton* instance = SingletonGetInstance();
    return instance->value;
}

void SingletonSetValue(int value) {
    Singleton* instance = SingletonGetInstance();
    instance->value = value;
}

int main() {
    Singleton* singleton = SingletonGetInstance();
    singleton->set_value(42);
    printf("Singleton Value: %d\n", singleton->get_value());
    return 0;
}