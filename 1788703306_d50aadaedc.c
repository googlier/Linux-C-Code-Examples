#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define SingletonInstance static Singleton* instance = NULL

class Singleton {
public:
    static Singleton* getInstance() {
        if (instance == NULL) {
            instance = new Singleton();
        }
        return instance;
    }
    void showMessage() {
        printf("Singleton Pattern in Action\n");
    }
private:
    Singleton() {}
    Singleton(const Singleton&) {}
    Singleton& operator=(const Singleton&) {}
};

// Strategy Pattern
typedef void (*Strategy)(int, int);

void strategyAdd(int a, int b) {
    printf("Result: %d + %d = %d\n", a, b, a + b);
}

void strategySubtract(int a, int b) {
    printf("Result: %d - %d = %d\n", a, b, a - b);
}

int main() {
    srand(time(NULL));
    int num1 = rand() % 100;
    int num2 = rand() % 100;

    Singleton* singleton = Singleton::getInstance();
    singleton->showMessage();

    Strategy strategy = (rand() % 2 == 0) ? strategyAdd : strategySubtract;
    strategy(num1, num2);

    return 0;
}