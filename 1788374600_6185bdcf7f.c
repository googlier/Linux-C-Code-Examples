#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_CONNECTIONS 5
static int connections[MAX_CONNECTIONS];
static int current_connection = 0;

int get_connection() {
    if (current_connection < MAX_CONNECTIONS) {
        return connections[current_connection++];
    }
    return -1;
}

// Observer Pattern
typedef struct Observer {
    int id;
    struct Observer *next;
} Observer;

Observer *observers = NULL;

void add_observer(Observer *observer) {
    observer->next = observers;
    observers = observer;
}

void notify_observers(int event) {
    Observer *current = observers;
    while (current != NULL) {
        printf("Observer %d received event: %d\n", current->id, event);
        current = current->next;
    }
}

// Strategy Pattern
typedef void (*Strategy)(int);

void strategy_a(int value) {
    printf("Strategy A: %d\n", value * 2);
}

void strategy_b(int value) {
    printf("Strategy B: %d\n", value + 10);
}

Strategy get_strategy(char *type) {
    if (strcmp(type, "A") == 0) {
        return strategy_a;
    } else if (strcmp(type, "B") == 0) {
        return strategy_b;
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    // Singleton
    int conn1 = get_connection();
    int conn2 = get_connection();
    int conn3 = get_connection();
    int conn4 = get_connection();
    int conn5 = get_connection();
    int conn6 = get_connection();

    printf("Connection 1: %d\n", conn1);
    printf("Connection 2: %d\n", conn2);
    printf("Connection 3: %d\n", conn3);
    printf("Connection 4: %d\n", conn4);
    printf("Connection 5: %d\n", conn5);
    printf("Connection 6: %d\n", conn6);

    // Observer
    Observer observer1 = {1, NULL};
    Observer observer2 = {2, NULL};
    add_observer(&observer1);
    add_observer(&observer2);

    notify_observers(10);

    // Strategy
    Strategy strategy = get_strategy("A");
    if (strategy != NULL) {
        strategy(5);
    }

    strategy = get_strategy("B");
    if (strategy != NULL) {
        strategy(5);
    }

    return 0;
}