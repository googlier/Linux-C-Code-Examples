#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Observer Design Pattern
typedef struct Observer {
    struct Observer* next;
    void (*update)(int);
} Observer;

void notifyObservers(int value) {
    Observer* current = observers;
    while (current != NULL) {
        current->update(value);
        current = current->next;
    }
}

void addObserver(Observer* observer) {
    observer->next = observers;
    observers = observer;
}

// Concrete Observer
void observer1Update(int value) {
    printf("Observer 1: Received value %d\n", value);
}

void observer2Update(int value) {
    printf("Observer 2: Received value %d\n", value);
}

Observer* observer1 = (Observer*)malloc(sizeof(Observer));
Observer* observer2 = (Observer*)malloc(sizeof(Observer));
Observer* observers = NULL;

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton data: %d\n", singleton->data);

    observer1->update = observer1Update;
    observer2->update = observer2Update;

    addObserver(observer1);
    addObserver(observer2);

    notifyObservers(singleton->data);

    free(observer1);
    free(observer2);

    return 0;
}