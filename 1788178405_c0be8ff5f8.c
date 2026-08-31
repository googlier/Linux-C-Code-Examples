#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE static Singleton* instance = NULL

class Singleton {
public:
    static Singleton* getInstance() {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }

    void showMessage() {
        printf("Hello from Singleton!\n");
    }

private:
    Singleton() {}
    ~Singleton() {}
    SINGLETON_INSTANCE;
};

// Function to generate a random number
int generateRandomNumber(int min, int max) {
    return min + rand() % (max - min + 1);
}

int main() {
    srand(time(0)); // Seed for random number generation

    Singleton* singletonInstance = Singleton::getInstance();
    singletonInstance->showMessage();

    int randomNumber = generateRandomNumber(1, 100);
    printf("Random Number: %d\n", randomNumber);

    return 0;
}