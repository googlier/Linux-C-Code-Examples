#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    static int initialized = 0;

    if (!initialized) {
        instance.value = rand() % 100;
        initialized = 1;
    }

    return &instance;
}

// Observer Design Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer* next;
} Observer;

Observer* head = NULL;

void subscribe(void (*callback)(int)) {
    Observer* newObserver = (Observer*)malloc(sizeof(Observer));
    newObserver->update = callback;
    newObserver->next = head;
    head = newObserver;
}

void notifyObservers(int value) {
    Observer* current = head;
    while (current) {
        current->update(value);
        current = current->next;
    }
}

void updateValue(int value) {
    printf("New value: %d\n", value);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    subscribe(updateValue);
    notifyObservers(singleton->value + 10);

    Observer* current = head;
    while (current) {
        Observer* temp = current;
        current = current->next;
        free(temp);
    }

    return 0;
}