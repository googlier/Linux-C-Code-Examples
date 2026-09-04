#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Pattern
class Singleton {
private:
    static Singleton* instance;
    int value;

    Singleton(int v) : value(v) {}

public:
    static Singleton* getInstance(int v) {
        if (instance == NULL) {
            instance = new Singleton(v);
        }
        return instance;
    }

    int getValue() {
        return value;
    }
};

Singleton* Singleton::instance = NULL;

int main() {
    srand(time(0));

    int randomValue = rand() % 100;
    Singleton* singleton = Singleton::getInstance(randomValue);

    printf("Singleton Value: %d\n", singleton->getValue());

    return 0;
}