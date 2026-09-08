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
    int getData() { return data; }
    void setData(int value) { data = value; }
};

// Function to generate a random number between min and max
int randomBetween(int min, int max) {
    return min + rand() % (max - min + 1);
}

int main() {
    srand(time(0));
    int num1 = randomBetween(1, 100);
    int num2 = randomBetween(1, 100);

    printf("Random number 1: %d\n", num1);
    printf("Random number 2: %d\n", num2);

    INSTANCE->setData(num1);
    printf("Singleton data: %d\n", INSTANCE->getData());

    INSTANCE->setData(num2);
    printf("Singleton data: %d\n", INSTANCE->getData());

    return 0;
}