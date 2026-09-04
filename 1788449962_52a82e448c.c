#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
    struct Singleton() : data(0) {}
    static struct Singleton* getInstance() {
        if (instance == NULL) {
            instance = new struct Singleton();
        }
        return instance;
    }
};

struct Singleton* Singleton::instance = NULL;

int main() {
    srand(time(NULL));
    struct Singleton* singleton = Singleton::getInstance();
    singleton->data = rand() % 100;
    printf("Singleton Data: %d\n", singleton->data);
    return 0;
}