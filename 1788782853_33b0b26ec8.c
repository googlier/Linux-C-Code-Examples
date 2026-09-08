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
        printf("Singleton instance\n");
    }
private:
    Singleton() {}
};

// Problem: Generate a random number between 1 and 100 and print it
int main() {
    srand(time(NULL));
    int randomNumber = rand() % 100 + 1;
    printf("Random number: %d\n", randomNumber);

    // Using Singleton Pattern
    SINGLETON_INSTANCE;
    Singleton::getInstance()->showMessage();

    return 0;
}