#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
struct Singleton {
    int data;
    static struct Singleton* instance;

    Singleton(int value) : data(value) {}

    static struct Singleton* getInstance(int value) {
        if (instance == NULL) {
            instance = new Singleton(value);
        }
        return instance;
    }

    void setData(int value) {
        data = value;
    }

    int getData() {
        return data;
    }
};

struct Singleton* Singleton::instance = NULL;

// Function to generate a random number between 1 and 100
int generateRandomNumber() {
    return rand() % 100 + 1;
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    int randomNumber = generateRandomNumber();
    struct Singleton* singletonInstance = Singleton::getInstance(randomNumber);

    printf("Random Number: %d\n", singletonInstance->getData());

    return 0;
}