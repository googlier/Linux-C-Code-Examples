#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STR_LEN 100

// Singleton Design Pattern
typedef struct {
    char data[MAX_STR_LEN];
    int initialized;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (!instance.initialized) {
        instance.initialized = 1;
        strcpy(instance.data, "Hello, Singleton!");
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct {
    void (*operation)(void);
} Strategy;

void operationA(void) {
    printf("Operation A\n");
}

void operationB(void) {
    printf("Operation B\n");
}

void performOperation(Strategy* strategy) {
    if (strategy) {
        strategy->operation();
    }
}

int main() {
    // Use Singleton
    Singleton* singleton = getInstance();
    printf("%s\n", singleton->data);

    // Use Strategy
    Strategy strategyA = {operationA};
    Strategy strategyB = {operationB};
    performOperation(&strategyA);
    performOperation(&strategyB);

    return 0;
}