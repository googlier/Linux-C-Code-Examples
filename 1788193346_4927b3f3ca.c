#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
#define MAX_VALUE 100

class Singleton {
private:
    static Singleton* instance;
    int value;
    Singleton() : value(rand() % MAX_VALUE) {}
public:
    static Singleton* getInstance() {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }
    int getValue() {
        return value;
    }
};

Singleton* Singleton::instance = NULL;

int main() {
    srand(time(NULL));
    Singleton* singleton = Singleton::getInstance();
    printf("Random value: %d\n", singleton->getValue());
    return 0;
}