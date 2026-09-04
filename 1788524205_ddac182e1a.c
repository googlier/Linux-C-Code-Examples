#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE static Singleton* _instance = NULL;

class Singleton {
private:
    Singleton() {}
public:
    static Singleton* getInstance() {
        if (_instance == NULL) {
            _instance = new Singleton();
        }
        return _instance;
    }
    void printMessage() {
        printf("Hello from Singleton!\n");
    }
};

// Function to generate a random number
int generateRandomNumber(int min, int max) {
    return (rand() % (max - min + 1)) + min;
}

int main() {
    srand(time(0));

    // Generate a random number between 1 and 100
    int randomNumber = generateRandomNumber(1, 100);
    printf("Random Number: %d\n", randomNumber);

    // Create a Singleton instance and print a message
    Singleton* singletonInstance = Singleton::getInstance();
    singletonInstance->printMessage();

    return 0;
}