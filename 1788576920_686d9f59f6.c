#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
    Singleton(int val) : data(val) {}
    static struct Singleton* getInstance(int val) {
        if (instance == NULL) {
            instance = new Singleton(val);
        }
        return instance;
    }
};

struct Singleton* Singleton::instance = NULL;

// Strategy Pattern
typedef void (*Strategy)(int);

void strategyA(int x) {
    printf("Strategy A: %d\n", x * 2);
}

void strategyB(int x) {
    printf("Strategy B: %d\n", x + 10);
}

void context(Strategy s, int x) {
    s(x);
}

int main() {
    srand(time(NULL));

    // Singleton Usage
    int randomValue = rand() % 100;
    struct Singleton* singleton = Singleton::getInstance(randomValue);
    printf("Singleton Data: %d\n", singleton->data);

    // Strategy Pattern Usage
    Strategy strategies[] = {strategyA, strategyB};
    int chosenStrategy = rand() % 2;
    context(strategies[chosenStrategy], randomValue);

    return 0;
}