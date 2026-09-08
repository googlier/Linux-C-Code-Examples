#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Observer interface
typedef void (*ObserverFunc)(int);

// Subject struct
typedef struct {
    int data;
    ObserverFunc observer;
} Subject;

// Set observer for the subject
void setObserver(Subject *subject, ObserverFunc observer) {
    subject->observer = observer;
}

// Notify the observer with new data
void notifyObserver(Subject *subject, int newData) {
    subject->data = newData;
    if (subject->observer) {
        subject->observer(newData);
    }
}

// Strategy interface
typedef int (*StrategyFunc)(int);

// Strategy context struct
typedef struct {
    StrategyFunc strategy;
} StrategyContext;

// Set strategy for the context
void setStrategy(StrategyContext *context, StrategyFunc strategy) {
    context->strategy = strategy;
}

// Execute the strategy
int executeStrategy(StrategyContext *context, int data) {
    return context->strategy(data);
}

// Concrete strategy: Multiply by 2
int multiplyByTwo(int data) {
    return data * 2;
}

// Concrete strategy: Add 10
int addTen(int data) {
    return data + 10;
}

// Concrete strategy: Subtract 5
int subtractFive(int data) {
    return data - 5;
}

int main() {
    srand(time(NULL));

    Subject subject;
    StrategyContext context;

    // Initialize subject and context
    setObserver(&subject, NULL);
    setStrategy(&context, multiplyByTwo);

    // Simulate data changes and strategy execution
    for (int i = 0; i < 5; i++) {
        int newData = rand() % MAX;
        setObserver(&subject, &printf);
        notifyObserver(&subject, newData);
        printf("Data: %d, Strategy Result: %d\n", newData, executeStrategy(&context, newData));
        sleep(1);
    }

    return 0;
}