#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Singleton Pattern
#define SINGLETON_INSTANCE static_instance

typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
    }
    return instance;
}

// Factory Pattern
typedef struct {
    int (*generate)();
} Factory;

int generateRandomNumber() {
    return rand() % ARRAY_SIZE;
}

Factory factory = {
    .generate = generateRandomNumber
};

// Observer Pattern
typedef struct Observer Observer;
typedef struct Subject Subject;

struct Observer {
    void (*update)(Observer*, int);
    Observer* next;
};

struct Subject {
    int value;
    Observer* first;
};

void addObserver(Subject* subject, Observer* observer) {
    observer->next = subject->first;
    subject->first = observer;
}

void removeObserver(Subject* subject, Observer* observer) {
    Observer* current = subject->first;
    Observer* previous = NULL;

    while (current != NULL) {
        if (current == observer) {
            if (previous == NULL) {
                subject->first = current->next;
            } else {
                previous->next = current->next;
            }
            break;
        }
        previous = current;
        current = current->next;
    }
}

void notifyObservers(Subject* subject, int value) {
    Observer* current = subject->first;
    while (current != NULL) {
        current->update(current, value);
        current = current->next;
    }
}

void updateObserver(Observer* observer, int value) {
    printf("Observer received: %d\n", value);
}

int main() {
    srand(time(NULL));

    Singleton* singleton = getInstance();
    printf("Singleton Data: %d\n", singleton->data);

    int randomNumber = factory.generate();
    printf("Random Number: %d\n", randomNumber);

    Subject subject = {0, NULL};
    Observer observer = {updateObserver, NULL};
    addObserver(&subject, &observer);

    notifyObservers(&subject, randomNumber);

    removeObserver(&subject, &observer);

    return 0;
}