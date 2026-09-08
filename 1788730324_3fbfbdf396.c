#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define INSTANCE Singleton::getInstance()

class Singleton {
private:
    static Singleton* instance;
    int data;

    Singleton() : data(rand()) {}
public:
    static Singleton* getInstance() {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }

    int getData() {
        return data;
    }
};

int main() {
    srand(time(0));

    int randomData = INSTANCE->getData();
    printf("Random Data: %d\n", randomData);

    return 0;
}