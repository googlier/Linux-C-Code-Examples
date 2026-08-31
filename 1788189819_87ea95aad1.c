#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.data = rand() % 100;
    return &instance;
}

// Observer Design Pattern
typedef struct Observer {
    struct Observer* next;
    void (*update)(int);
} Observer;

void addObserver(Observer** head, void (*update)(int)) {
    Observer* newObserver = (Observer*)malloc(sizeof(Observer));
    newObserver->update = update;
    newObserver->next = *head;
    *head = newObserver;
}

void notifyObservers(Observer* head, int newData) {
    Observer* current = head;
    while (current != NULL) {
        current->update(newData);
        current = current->next;
    }
}

void displayData(int data) {
    printf("Data: %d\n", data);
}

int main() {
    srand(time(NULL));

    Observer* observers = NULL;
    addObserver(&observers, displayData);

    Singleton* singletonInstance = getInstance();
    notifyObservers(observers, singletonInstance->data);

    while (1) {
        singletonInstance->data = rand() % 100;
        notifyObservers(observers, singletonInstance->data);
        sleep(1);
    }

    return 0;
}