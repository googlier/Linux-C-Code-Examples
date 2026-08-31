#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
    struct Singleton(int val) : data(val) {}
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getInstance(int val) {
    if (instance == NULL) {
        instance = new Singleton(val);
    }
    return instance;
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100 + 1;
    struct Singleton* singletonInstance = getInstance(randomValue);
    printf("Random Value: %d\n", singletonInstance->data);
    return 0;
}