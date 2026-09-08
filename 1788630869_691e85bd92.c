#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int data) {
    static Singleton instances[MAX_INSTANCES] = {0};
    static int count = 0;

    if (count < MAX_INSTANCES) {
        instances[count].data = data;
        instances[count].instance = &instances[count];
        count++;
        return instances[count-1].instance;
    }

    return instances[0].instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    void (*execute)(int);
} Strategy;

void strategyA(int data) {
    printf("Executing strategy A with data: %d\n", data);
}

void strategyB(int data) {
    printf("Executing strategy B with data: %d\n", data);
}

Strategy strategies[] = {strategyA, strategyB};

// Factory Design Pattern
typedef struct Factory {
    Strategy (*createStrategy)(int);
} Factory;

Factory factory = {strategies[rand() % 2]};

// Observer Design Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer *next;
} Observer;

void observer1(int data) {
    printf("Observer 1 received data: %d\n", data);
}

void observer2(int data) {
    printf("Observer 2 received data: %d\n", data);
}

Observer observers[] = {observer1, observer2};

void notifyObservers(int data) {
    Observer *observer = &observers[0];
    while (observer) {
        observer->update(data);
        observer = observer->next;
    }
}

int main() {
    srand(time(0));

    Singleton *singletonInstance = getInstance(42);
    printf("Singleton data: %d\n", singletonInstance->data);

    Strategy *strategy = factory.createStrategy(10);
    strategy->execute(10);

    notifyObservers(20);

    return 0;
}