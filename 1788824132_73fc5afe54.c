#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int data;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Strategy Pattern
typedef struct Strategy {
    int (*execute)(int, int);
} Strategy;

int add(int a, int b) {
    return a + b;
}

int subtract(int a, int b) {
    return a - b;
}

Strategy* createStrategy(char *type) {
    if (strcmp(type, "add") == 0) {
        Strategy *s = (Strategy*)malloc(sizeof(Strategy));
        s->execute = add;
        return s;
    } else if (strcmp(type, "subtract") == 0) {
        Strategy *s = (Strategy*)malloc(sizeof(Strategy));
        s->execute = subtract;
        return s;
    }
    return NULL;
}

int main() {
    srand(time(0));

    Singleton *singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Strategy *strategy = createStrategy("add");
    int result = strategy->execute(10, 5);
    printf("Add Result: %d\n", result);

    free(strategy);
    free(singleton);

    return 0;
}