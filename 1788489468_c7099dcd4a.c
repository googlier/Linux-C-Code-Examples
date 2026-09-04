#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Observer Pattern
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

void notifyObservers(Observer* head, int value) {
    while (head != NULL) {
        head->update(value);
        head = head->next;
    }
}

void observerUpdate(int value) {
    printf("Observer updated with value: %d\n", value);
}

int main() {
    srand(time(0));

    Singleton* singletonInstance = getInstance();
    printf("Singleton value: %d\n", singletonInstance->value);

    Observer* observers = NULL;
    addObserver(&observers, observerUpdate);

    notifyObservers(observers, singletonInstance->value);

    while (1) {
        singletonInstance->value = rand() % 100;
        printf("Singleton value changed to: %d\n", singletonInstance->value);
        notifyObservers(observers, singletonInstance->value);
        sleep(1);
    }

    return 0;
}