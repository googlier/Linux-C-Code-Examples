#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    static struct Singleton* instance;
    int data;
    Singleton(int val) : data(val) {}
    static struct Singleton* getInstance(int val) {
        if (instance == NULL) {
            instance = new Singleton(val);
        }
        return instance;
    }
};

struct Singleton* Singleton::instance = NULL;

int main() {
    srand(time(0));
    int randomData = rand() % 100;

    struct Singleton* singletonInstance = Singleton::getInstance(randomData);

    printf("Singleton Data: %d\n", singletonInstance->data);

    return 0;
}