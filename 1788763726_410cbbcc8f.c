#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
    struct Singleton* instance;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = rand() % 100;
        instance->instance = instance;
    }
    return instance;
}

// Observer Design Pattern
typedef struct Observer {
    void (*update)(struct Observer*);
    struct Observer* next;
} Observer;

void display(Observer* observer) {
    Singleton* singleton = getInstance();
    printf("Observer data: %d\n", singleton->data);
}

void addObserver(Observer* observer) {
    static Observer* head = NULL;
    observer->next = head;
    head = observer;
}

void notifyObservers() {
    Observer* observer = getInstance()->instance->next;
    while (observer != NULL) {
        observer->update(observer);
        observer = observer->next;
    }
}

int main() {
    srand(time(NULL));
    
    Observer observer1 = { .update = display };
    Observer observer2 = { .update = display };

    addObserver(&observer1);
    addObserver(&observer2);

    notifyObservers();

    return 0;
}