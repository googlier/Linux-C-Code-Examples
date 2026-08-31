```c
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define SingletonClassName Singleton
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

// Problem: Generate a random number between 1 and 100 and display it
int main() {
    srand(time(0));
    int randomNumber = Singleton::getInstance()->rand() % 100 + 1;
    printf("Random Number: %d\n", randomNumber);
    return 0;
}
```