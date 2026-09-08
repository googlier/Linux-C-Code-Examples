#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Observer Pattern
typedef struct Observer {
    void (*update)(int);
    struct Observer *next;
} Observer;

void notifyObservers(int value, Observer *head) {
    Observer *current = head;
    while (current != NULL) {
        current->update(value);
        current = current->next;
    }
}

void updateValue(int value) {
    printf("Value updated to: %d\n", value);
}

Observer* createObserver() {
    Observer *observer = (Observer*)malloc(sizeof(Observer));
    observer->update = updateValue;
    observer->next = NULL;
    return observer;
}

int main() {
    srand(time(NULL));

    Singleton *singleton = getInstance();
    printf("Singleton Value: %d\n", singleton->value);

    Observer *observer1 = createObserver();
    Observer *observer2 = createObserver();
    observer1->next = observer2;

    notifyObservers(singleton->value, observer1);

    return 0;
}