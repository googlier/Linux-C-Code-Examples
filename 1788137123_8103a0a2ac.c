```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int value;
    int (*getValue)(void);
    void (*setValue)(int);
} Singleton;

Singleton* getInstance(int value) {
    static Singleton instance = {0};
    static int initialized = 0;
    if (!initialized) {
        instance.value = value;
        instance.getValue = &instance.getValue;
        instance.setValue = &instance.setValue;
        initialized = 1;
    }
    return &instance;
}

int getValue(void) {
    Singleton* instance = getInstance(0);
    return instance->value;
}

void setValue(int value) {
    Singleton* instance = getInstance(0);
    instance->value = value;
}

// Problem: Generate a random number between 1 and 100 and store it in the Singleton instance
int main() {
    srand(time(NULL));
    setValue(rand() % 100 + 1);
    printf("Random number: %d\n", getValue());
    return 0;
}
```