#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int data;
    struct Singleton* getInstance() {
        if (instance == NULL) {
            instance = (struct Singleton*)malloc(sizeof(struct Singleton));
            instance->data = 0;
        }
        return instance;
    }
    void setData(int val) {
        instance->data = val;
    }
    int getData() {
        return instance->data;
    }
};

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int x) {
    printf("Executing Strategy A with value %d\n", x);
}

void strategyB(int x) {
    printf("Executing Strategy B with value %d\n", x);
}

// Context using Strategy
struct Context {
    Strategy* strategy;
    void setStrategy(Strategy* strat) {
        strategy = strat;
    }
    void executeStrategy(int value) {
        strategy->execute(value);
    }
};

int main() {
    srand(time(NULL));
    int choice = rand() % 2; // Randomly choose between 0 and 1

    // Singleton usage
    struct Singleton* singleton = singleton->getInstance();
    singleton->setData(choice);
    printf("Singleton Data: %d\n", singleton->getData());

    // Strategy usage
    struct Context context;
    Strategy* strat;
    if (choice == 0) {
        strat = (Strategy*)malloc(sizeof(Strategy));
        strat->execute = strategyA;
    } else {
        strat = (Strategy*)malloc(sizeof(Strategy));
        strat->execute = strategyB;
    }
    context.setStrategy(strat);
    context.executeStrategy(choice);

    return 0;
}