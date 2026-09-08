#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int value;
    static struct Singleton* instance;
    Singleton(int v) : value(v) {}
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getInstance(int v) {
    if (instance == NULL) {
        instance = new Singleton(v);
    }
    return instance;
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;
    struct Singleton* singleton = getInstance(randomValue);
    printf("Singleton Value: %d\n", singleton->value);
    return 0;
}