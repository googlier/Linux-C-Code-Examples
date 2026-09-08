#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Design Pattern
struct Singleton {
    int value;
    struct Singleton *instance;
};

struct Singleton* getInstance() {
    static struct Singleton instance;
    if (instance.instance == NULL) {
        instance.value = rand() % 100;
        instance.instance = &instance;
    }
    return instance.instance;
}

int main() {
    srand(time(0));
    struct Singleton *singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);
    return 0;
}