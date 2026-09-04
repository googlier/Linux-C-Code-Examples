#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define INSTANCE Singleton::getInstance()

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
    void showMessage() {
        printf("Singleton instance\n");
    }
};

// Strategy Design Pattern
typedef void (*Strategy)(int);

void strategyA(int x) {
    printf("Strategy A: %d\n", x * 2);
}

void strategyB(int x) {
    printf("Strategy B: %d\n", x * 3);
}

int main() {
    srand(time(NULL));
    int choice = rand() % 2 + 1;

    Strategy strategy;
    if (choice == 1) {
        strategy = strategyA;
    } else {
        strategy = strategyB;
    }

    INSTANCE->showMessage();
    strategy(rand() % 100);

    return 0;
}