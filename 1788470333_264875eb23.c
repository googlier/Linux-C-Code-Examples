#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Singleton Design Pattern
static int instance = 0;

int get_instance() {
    if (instance == 0) {
        instance = 1;
        srand(time(NULL));
    }
    return rand() % 100;
}

// Factory Design Pattern
typedef struct {
    int (*create)();
} Factory;

Factory factory = {get_instance};

// Strategy Design Pattern
typedef struct {
    void (*execute)();
} Strategy;

void strategy_one() {
    int num = factory.create();
    printf("Random Number: %d\n", num);
}

void strategy_two() {
    int sum = 0;
    for (int i = 0; i < SIZE; i++) {
        sum += factory.create();
    }
    printf("Average Random Number: %d\n", sum / SIZE);
}

Strategy strategies[] = {strategy_one, strategy_two};

// Observer Design Pattern
typedef struct {
    void (*update)();
} Observer;

Observer observers[SIZE];
int observer_count = 0;

void register_observer(Observer observer) {
    observers[observer_count++] = observer;
}

void notify_observers() {
    for (int i = 0; i < observer_count; i++) {
        observers[i].update();
    }
}

// Command Design Pattern
typedef struct {
    void (*execute)();
} Command;

Command command = {notify_observers};

int main() {
    register_observer((Observer){strategy_one});
    register_observer((Observer){strategy_two});
    command.execute();
    return 0;
}