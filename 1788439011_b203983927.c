#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SINGLETON_INSTANCE Singleton* getInstance()

class Singleton {
private:
    static Singleton* instance;
    Singleton() {}
public:
    static Singleton* getInstance() {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }
};

Singleton* Singleton::instance = NULL;

// Function to generate random number
int generateRandomNumber(int min, int max) {
    return min + rand() % (max - min + 1);
}

int main() {
    srand(time(NULL)); // Seed for random number generation

    // Get Singleton instance
    SINGLETON_INSTANCE singleton = Singleton::getInstance();

    // Generate and print a random number
    int randomNumber = generateRandomNumber(1, 100);
    printf("Random Number: %d\n", randomNumber);

    return 0;
}