#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int value;
    struct Singleton* instance;
};

struct Singleton* getInstance(int value) {
    static struct Singleton instance = {0};
    if (instance.instance == NULL) {
        instance.value = value;
        instance.instance = &instance;
    }
    return instance.instance;
}

int main() {
    srand(time(0));
    int value = rand() % 100;
    struct Singleton* singletonInstance = getInstance(value);
    printf("Singleton Value: %d\n", singletonInstance->value);
    return 0;
}