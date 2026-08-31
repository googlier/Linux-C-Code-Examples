```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int firstTime = 1;
    if(firstTime) {
        instance.value = rand() % MAX;
        firstTime = 0;
    }
    return &instance;
}

void printValue() {
    Singleton* singleton = getInstance();
    printf("Value: %d\n", singleton->value);
}

int main() {
    srand(time(NULL));
    printValue();
    return 0;
}
```