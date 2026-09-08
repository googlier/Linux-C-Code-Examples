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
    void doSomething() {
        printf("Singleton instance is doing something.\n");
    }
};

// Strategy Design Pattern
typedef void (*Strategy)();
void strategy1() {
    printf("Executing strategy 1\n");
}
void strategy2() {
    printf("Executing strategy 2\n");
}
Strategy currentStrategy = strategy1;

// State Design Pattern
typedef void (*State)();
State currentState = NULL;
void setState(State state) {
    currentState = state;
}
void stateA() {
    printf("State A\n");
    setState(stateB);
}
void stateB() {
    printf("State B\n");
    setState(stateA);
}

int main() {
    srand(time(0));
    int choice = rand() % 3;

    switch (choice) {
        case 0:
            INSTANCE->doSomething();
            break;
        case 1:
            currentStrategy();
            if (choice == 1) {
                currentStrategy = (choice == 1) ? strategy2 : strategy1;
            }
            break;
        case 2:
            currentState();
            if (currentState == stateA) {
                stateA();
            } else {
                stateB();
            }
            break;
    }

    return 0;
}