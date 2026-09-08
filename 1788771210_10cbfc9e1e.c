#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton design pattern
struct Singleton {
    int value;
    struct Singleton *instance;
};

struct Singleton* getInstance() {
    static struct Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.instance = &instance;
        instance.value = rand() % 100;
        initialized = 1;
    }
    return instance.instance;
}

int main() {
    srand(time(0));
    struct Singleton *singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);
    return 0;
}