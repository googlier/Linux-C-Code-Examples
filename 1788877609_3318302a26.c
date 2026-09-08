#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int instance_count = 0;

    if (instance_count < MAX_INSTANCES) {
        instance_count++;
        instance.data = rand() % 100;
        return &instance;
    } else {
        printf("Singleton instance limit reached\n");
        return NULL;
    }
}

// Strategy Design Pattern
typedef struct {
    void (*execute)(int);
} Strategy;

void strategy1(int data) {
    printf("Executing strategy 1: %d\n", data);
}

void strategy2(int data) {
    printf("Executing strategy 2: %d\n", data);
}

// Context Design Pattern
typedef struct {
    Strategy* strategy;
} Context;

void setStrategy(Context* context, Strategy* strategy) {
    context->strategy = strategy;
}

void executeStrategy(Context* context, int data) {
    if (context->strategy != NULL) {
        context->strategy->execute(data);
    } else {
        printf("No strategy set\n");
    }
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    if (singleton != NULL) {
        printf("Singleton Data: %d\n", singleton->data);
    }

    Strategy strategies[2] = {strategy1, strategy2};
    Context context;

    int choice = rand() % 2;
    setStrategy(&context, strategies + choice);

    executeStrategy(&context, singleton->data);

    return 0;
}