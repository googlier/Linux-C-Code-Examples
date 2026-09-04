#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE Singleton* getInstance()
#define SINGLETON_DELETE deleteInstance()

class Singleton {
private:
    static Singleton* instance;
    Singleton() {}
public:
    static Singleton* getInstance() {
        if (instance == nullptr) {
            instance = new Singleton();
        }
        return instance;
    }
    static void deleteInstance() {
        if (instance != nullptr) {
            delete instance;
            instance = nullptr;
        }
    }
};

Singleton* Singleton::instance = nullptr;

// Problem: Implement a function that generates a random number between a given range using a Singleton class

int generateRandomNumber(int min, int max) {
    SINGLETON_INSTANCE;
    srand(time(0) ^ (instance->*reinterpret_cast<int(Singleton::*)()>(&Singleton::getInstance))());
    return min + rand() % (max - min + 1);
}

int main() {
    int min = 1, max = 100;
    int randomNumber = generateRandomNumber(min, max);
    printf("Random number between %d and %d: %d\n", min, max, randomNumber);
    SINGLETON_DELETE;
    return 0;
}