#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
    }
    return instance.instance;
}

int main() {
    srand(time(0));
    int number = rand() % 100 + 1;

    Singleton* singleton = getInstance();
    singleton->data = number;

    printf("Random number: %d\n", singleton->data);

    return 0;
}