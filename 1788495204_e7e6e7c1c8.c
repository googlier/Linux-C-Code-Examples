#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Singleton Pattern Implementation
typedef struct {
    int value;
    void (*increment)(void);
} Singleton;

void incrementValue(void) {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton *)malloc(sizeof(Singleton));
        instance->value = 0;
        instance->increment = incrementValue;
    }
    instance->value++;
    printf("Value: %d\n", instance->value);
}

int main() {
    incrementValue();
    incrementValue();
    incrementValue();
    return 0;
}