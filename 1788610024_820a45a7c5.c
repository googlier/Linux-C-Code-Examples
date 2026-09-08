#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
    int (*getValue)();
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {0, 0};
    if (instance.getValue == 0) {
        instance.getValue = &getInstance;
        instance.value = rand() % 100;
    }
    return &instance;
}

int main() {
    srand(time(0));
    Singleton* instance = getInstance();
    printf("Random value: %d\n", instance->value);
    return 0;
}