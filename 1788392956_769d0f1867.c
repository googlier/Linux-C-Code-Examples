#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define Singleton getInstance

class Singleton {
private:
    static Singleton* instance;
    int data;

    Singleton() : data(rand()) {}

public:
    static Singleton* getInstance() {
        if (!instance) {
            instance = new Singleton();
        }
        return instance;
    }

    int getData() {
        return data;
    }
};

Singleton* Singleton::instance = nullptr;

int main() {
    srand(time(0));
    Singleton* s1 = Singleton::getInstance();
    Singleton* s2 = Singleton::getInstance();

    printf("Data from s1: %d\n", s1->getData());
    printf("Data from s2: %d\n", s2->getData());

    if (s1 == s2) {
        printf("Both s1 and s2 point to the same instance\n");
    } else {
        printf("s1 and s2 point to different instances\n");
    }

    return 0;
}