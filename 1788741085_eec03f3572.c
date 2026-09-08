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

// Problem: Generate and print a random number between 1 and 100
int main() {
    srand(time(0));
    int random_number = rand() % 100 + 1;
    printf("Random number between 1 and 100: %d\n", random_number);
    return 0;
}