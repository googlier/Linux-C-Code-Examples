#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Observer Design Pattern
typedef struct Observer {
    struct Observer* next;
    void (*update)(int);
} Observer;

void notifyObservers(int newValue) {
    Observer* current = getInstance()->data;
    while (current != NULL) {
        current->update(newValue);
        current = current->next;
    }
}

void addObserver(Observer* newObserver) {
    newObserver->next = getInstance()->data;
    getInstance()->data = newObserver;
}

// Subject Design Pattern
void subjectMethod(int value) {
    printf("Subject: New value is %d\n", value);
    notifyObservers(value);
}

// Observer Implementation
void update(int newValue) {
    printf("Observer: Received update with value %d\n", newValue);
}

int main() {
    srand(time(0));
    getInstance()->data = NULL;

    Observer observer1 = {NULL, update};
    Observer observer2 = {NULL, update};

    addObserver(&observer1);
    addObserver(&observer2);

    for (int i = 0; i < 5; i++) {
        subjectMethod(rand() % 100);
    }

    return 0;
}