#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

// Singleton pattern implementation
typedef struct {
    int data[MAX];
    int size;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.size = 0;
    return &instance;
}

void addData(int value) {
    Singleton* instance = getInstance();
    if (instance->size < MAX) {
        instance->data[instance->size++] = value;
    }
}

int fetchData(int index) {
    Singleton* instance = getInstance();
    if (index >= 0 && index < instance->size) {
        return instance->data[index];
    }
    return -1;
}

// Strategy pattern implementation
typedef struct {
    void (*execute)(int);
} Strategy;

void strategy1(int data) {
    printf("Strategy 1 executed with data: %d\n", data);
}

void strategy2(int data) {
    printf("Strategy 2 executed with data: %d\n", data);
}

void executeStrategy(Strategy* strategy, int data) {
    strategy->execute(data);
}

int main() {
    srand(time(0));

    // Singleton usage
    addData(rand() % 100);
    printf("Fetched data: %d\n", fetchData(0));

    // Strategy pattern usage
    Strategy strategies[] = { {strategy1}, {strategy2} };
    int randomStrategy = rand() % 2;
    executeStrategy(&strategies[randomStrategy], fetchData(0));

    return 0;
}