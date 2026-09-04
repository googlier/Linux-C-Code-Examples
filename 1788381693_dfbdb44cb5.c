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
    void (*update)(int);
    struct Observer* next;
} Observer;

void addObserver(Observer** head, void (*update)(int)) {
    Observer* newObserver = (Observer*)malloc(sizeof(Observer));
    newObserver->update = update;
    newObserver->next = *head;
    *head = newObserver;
}

void notifyObservers(Observer* head, int data) {
    Observer* current = head;
    while (current != NULL) {
        current->update(data);
        current = current->next;
    }
}

// Subject Interface
typedef struct Subject {
    void (*registerObserver)(Observer*);
    void (*notifyObservers)(int);
} Subject;

Subject* createSubject() {
    Subject* subject = (Subject*)malloc(sizeof(Subject));
    subject->registerObserver = addObserver;
    subject->notifyObservers = notifyObservers;
    return subject;
}

// Main function
int main() {
    srand(time(0));

    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    Observer* observers = NULL;
    addObserver(&observers, printf);

    Subject* subject = createSubject();
    subject->registerObserver(&observers);

    int newData = rand() % 100;
    printf("New Data: %d\n", newData);
    subject->notifyObservers(newData);

    return 0;
}