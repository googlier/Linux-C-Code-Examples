#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        instance.value = rand() % MAX;
    }
    return instance.instance;
}

void printValue(Singleton* singleton) {
    printf("Value: %d\n", singleton->value);
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    printValue(singleton);
    return 0;
}