#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
struct Singleton {
    int data;
    static struct Singleton* instance;
};

struct Singleton* Singleton::instance = NULL;

struct Singleton* getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategy1(int value) {
    printf("Strategy 1: %d\n", value * 2);
}

void strategy2(int value) {
    printf("Strategy 2: %d\n", value + 10);
}

// Context Design Pattern
struct Context {
    Strategy* strategy;
    void setStrategy(Strategy* s) {
        strategy = s;
    }
    void executeStrategy(int value) {
        strategy->execute(value);
    }
};

int main() {
    srand(time(NULL));

    struct Context context;
    struct Strategy strategies[2] = {strategy1, strategy2};

    for (int i = 0; i < 5; i++) {
        int choice = rand() % 2;
        context.setStrategy(&strategies[choice]);
        context.executeStrategy(getInstance()->data);
    }

    return 0;
}