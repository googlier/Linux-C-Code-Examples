#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int firstTime = 1;
    if (firstTime) {
        instance.value = rand() % 100;
        firstTime = 0;
    }
    return &instance;
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);
    return 0;
}