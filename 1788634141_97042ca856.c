#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.instance = &instance;
        instance.data = rand() % 100;
    }
    return instance.instance;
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

int executeStrategy(Strategy* strategy, int a, int b) {
    return strategy->execute(a, b);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Strategy strategies[2] = { {add}, {subtract} };
    int a = rand() % 10;
    int b = rand() % 10;

    for (int i = 0; i < 2; i++) {
        printf("%d %c %d = %d\n", a, i == 0 ? '+' : '-', b, executeStrategy(&strategies[i], a, b));
    }

    return 0;
}