#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    instance.value = rand() % 100;
    return &instance;
}

// Observer Design Pattern
typedef struct Observer {
    int (*update)(int);
    struct Observer* next;
} Observer;

void addObserver(Observer** head, int (*update)(int)) {
    Observer* newObserver = (Observer*)malloc(sizeof(Observer));
    newObserver->update = update;
    newObserver->next = *head;
    *head = newObserver;
}

void notifyObservers(Observer* head, int newValue) {
    while (head != NULL) {
        head->update(newValue);
        head = head->next;
    }
}

int updateObserver(int newValue) {
    printf("Observer received value: %d\n", newValue);
    return 0;
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    Observer* observers = NULL;
    addObserver(&observers, updateObserver);
    addObserver(&observers, updateObserver);

    notifyObservers(observers, singleton->value);

    while (1) {
        int newValue = rand() % 100;
        singleton->value = newValue;
        notifyObservers(observers, newValue);
        sleep(1);
    }

    return 0;
}