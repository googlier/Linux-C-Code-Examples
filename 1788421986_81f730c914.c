#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCES 1

typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance[MAX_INSTANCES];
    static int instance_count = 0;
    if (instance_count < MAX_INSTANCES) {
        instance[instance_count].value = rand() % 100;
        instance_count++;
    }
    return &instance[0];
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

void notifyObservers(Observer* head, int newValue) {
    Observer* current = head;
    while (current != NULL) {
        current->update(newValue);
        current = current->next;
    }
}

void printValue(int newValue) {
    printf("New value: %d\n", newValue);
}

int main() {
    srand(time(NULL));

    Observer* observers = NULL;
    addObserver(&observers, printValue);

    Singleton* singleton = getInstance();
    printf("Initial value: %d\n", singleton->value);

    notifyObservers(observers, singleton->value);

    return 0;
}