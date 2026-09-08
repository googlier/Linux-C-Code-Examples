#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton instance = {0, NULL};
    if (instance.instance == NULL) {
        instance.instance = &instance;
    }
    return instance.instance;
}

// Observer Design Pattern
typedef struct Observer {
    struct Observer* next;
    void (*update)(struct Observer*, int);
} Observer;

void addObserver(Observer** head, void (*update)(Observer*, int)) {
    Observer* newObserver = (Observer*)malloc(sizeof(Observer));
    newObserver->update = update;
    newObserver->next = *head;
    *head = newObserver;
}

void notifyObservers(Observer* head, int value) {
    Observer* current = head;
    while (current != NULL) {
        current->update(current, value);
        current = current->next;
    }
}

// Concrete Observer
void updateValue(Observer* observer, int value) {
    printf("Observed value: %d\n", value);
}

int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    singleton->value = rand() % 100;

    Observer* observers = NULL;
    addObserver(&observers, updateValue);

    notifyObservers(observers, singleton->value);

    Observer* current = observers;
    while (current != NULL) {
        Observer* next = current->next;
        free(current);
        current = next;
    }

    return 0;
}