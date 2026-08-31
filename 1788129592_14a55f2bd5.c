```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->instance = rand() % 100;
    }
    return instance;
}

void displayInstance() {
    Singleton *instance = getInstance();
    printf("Instance Value: %d\n", instance->instance);
}

int main() {
    srand(time(NULL));
    displayInstance();
    displayInstance();
    return 0;
}
```