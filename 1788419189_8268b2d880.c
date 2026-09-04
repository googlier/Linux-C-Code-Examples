#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Observer Pattern
typedef struct Observer {
    void (*update)(int);
} Observer;

void addObserver(Observer* observer, void (*update)(int)) {
    observer->update = update;
}

void notifyObservers(int value) {
    // Simulating observers
    Observer observer1 = {0};
    Observer observer2 = {0};
    addObserver(&observer1, [](int v) { printf("Observer 1 received: %d\n", v); });
    addObserver(&observer2, [](int v) { printf("Observer 2 received: %d\n", v); });
    if (observer1.update) observer1.update(value);
    if (observer2.update) observer2.update(value);
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % 100;
    printf("Random value generated: %d\n", randomValue);
    getInstance()->value = randomValue;
    notifyObservers(getInstance()->value);
    return 0;
}