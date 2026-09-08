#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    static struct Singleton* instance;
    int data;
    Singleton(int d) : data(d) {}
    static struct Singleton* getInstance(int d) {
        if (instance == NULL) {
            instance = new Singleton(d);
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