#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
struct Singleton {
    static struct Singleton* instance;
    int data;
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

    int num1 = rand() % 100;
    int num2 = rand() % 100;

    struct Singleton* singleton = Singleton::getInstance();
    singleton->data = num1 + num2;

    printf("Singleton Data: %d\n", singleton->data);

    return 0;
}