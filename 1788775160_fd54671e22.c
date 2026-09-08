#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = 42;
        instance->instance = instance;
    }
    return instance;
}

// Observer Design Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer* next;
} Observer;

void notifyObservers(Observer* observers, int value) {
    while (observers != NULL) {
        observers->update(value);
        observers = observers->next;
    }
}

void observer1(int value) {
    printf("Observer 1: Value is %d\n", value);
}

void observer2(int value) {
    printf("Observer 2: Value is %d\n", value);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    Observer observer1 = {observer1, NULL};
    Observer observer2 = {observer2, NULL};
    observer1.next = &observer2;

    int randomValue = rand() % 100;
    notifyObservers(&observer1, randomValue);

    return 0;
}