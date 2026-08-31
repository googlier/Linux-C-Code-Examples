#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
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

int main() {
    srand(time(NULL));
    int randomNumber = rand() % 100;
    Singleton* singletonInstance = Singleton::getInstance();
    printf("Random Number: %d\n", randomNumber);
    return 0;
}