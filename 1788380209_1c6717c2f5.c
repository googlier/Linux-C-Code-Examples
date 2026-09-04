#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SIZE 100

// Singleton Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance(int value) {
    static Singleton instance;
    if (instance.instance == NULL) {
        instance.value = value;
        instance.instance = &instance;
    }
    return instance.instance;
}

// Observer Pattern
typedef struct Observer {
    int (*update)(int);
    struct Observer *next;
} Observer;

void addObserver(Observer** head, int (*update)(int)) {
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

int notify(int value) {
    printf("Notified with value: %d\n", value);
    return 0;
}

int main() {
    srand(time(NULL));
    int randomValue = rand() % MAX_SIZE;

    Singleton* singleton = getInstance(randomValue);
    printf("Singleton value: %d\n", singleton->value);

    Observer* observers = NULL;
    addObserver(&observers, notify);
    notifyObservers(observers, randomValue);

    return 0;
}