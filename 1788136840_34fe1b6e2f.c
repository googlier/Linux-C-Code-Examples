```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.data = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

int main() {
    srand(time(NULL));
    Singleton* instance = getInstance();
    printf("Singleton Data: %d\n", instance->data);
    return 0;
}
```