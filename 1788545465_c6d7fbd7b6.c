#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;
    if (!initialized) {
        instance.value = rand() % 100;
        initialized = 1;
    }
    return &instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    int (*execute)(int, int);
} Strategy;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

Strategy strategies[2] = {
    { add },
    { subtract }
};

int getStrategy(int index) {
    if (index < 0 || index >= 2) {
        return -1;
    }
    return strategies[index].execute;
}

int main() {
    srand(time(0));
    Singleton* singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    int a = rand() % 100;
    int b = rand() % 100;
    int choice = rand() % 2;

    int (*strategy)(int, int) = getStrategy(choice);
    if (strategy == -1) {
        printf("Invalid Strategy\n");
    } else {
        int result = strategy(a, b);
        printf("Result: %d\n", result);
    }

    return 0;
}