#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Singleton Design Pattern
struct Singleton {
    int value;
    struct Singleton *instance;
};

struct Singleton* getInstance(int value) {
    static struct Singleton instance;
    if (instance.instance == NULL) {
        instance.value = value;
        instance.instance = &instance;
    }
    return instance.instance;
}

int main() {
    srand(time(0));
    int randomValue = rand() % 100;
    struct Singleton* singleton = getInstance(randomValue);
    printf("Random Singleton Value: %d\n", singleton->value);
    return 0;
}