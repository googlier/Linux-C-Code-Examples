```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_VALUE 100

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.value == 0) {
        instance.value = rand() % MAX_VALUE;
    }
    return &instance;
}

int main() {
    srand(time(0));
    Singleton* instance = getInstance();
    printf("Random Value: %d\n", instance->value);
    return 0;
}
```