#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct {
    int data;
    int (*get_data)(void);
} Singleton;

Singleton* Singleton_instance = NULL;

Singleton* get_singleton_instance() {
    if (Singleton_instance == NULL) {
        Singleton_instance = (Singleton*)malloc(sizeof(Singleton));
        Singleton_instance->data = rand() % 100;
        Singleton_instance->get_data = (int (*)(void))Singleton_instance->get_data;
    }
    return Singleton_instance;
}

int get_data() {
    return Singleton_instance->data;
}

// Strategy design pattern
typedef struct {
    int (*execute)(int, int);
} Strategy;

void add(int a, int b) {
    printf("%d + %d = %d\n", a, b, a + b);
}

void subtract(int a, int b) {
    printf("%d - %d = %d\n", a, b, a - b);
}

Strategy* get_strategy(char operation) {
    Strategy* strategy = (Strategy*)malloc(sizeof(Strategy));
    if (operation == '+') {
        strategy->execute = add;
    } else if (operation == '-') {
        strategy->execute = subtract;
    }
    return strategy;
}

int main() {
    srand(time(NULL));
    Singleton* singleton = get_singleton_instance();
    printf("Singleton data: %d\n", singleton->get_data());

    Strategy* strategy = get_strategy('+');
    strategy->execute(5, 3);

    strategy = get_strategy('-');
    strategy->execute(5, 3);

    return 0;
}