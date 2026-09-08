#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Strategy Design Pattern
typedef struct Strategy {
    int (*execute)(int);
} Strategy;

int strategy1(int x) {
    return x * x;
}

int strategy2(int x) {
    return x + 5;
}

void applyStrategy(Strategy* strategy, int x) {
    printf("%d\n", strategy->execute(x));
}

int main() {
    srand(time(NULL));
    
    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);
    
    Strategy strategies[] = {
        {strategy1},
        {strategy2}
    };
    
    for (int i = 0; i < 2; i++) {
        applyStrategy(&strategies[i], singleton->data);
    }
    
    return 0;
}