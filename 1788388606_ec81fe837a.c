#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Observer Design Pattern
typedef struct Observer Observer;
typedef struct Subject Subject;

struct Observer {
    void (*update)(void*);
    Observer* next;
};

struct Subject {
    Observer* observers;
};

void addObserver(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void notifyObservers(Subject* subject) {
    Observer* observer = subject->observers;
    while (observer) {
        observer->update(observer);
        observer = observer->next;
    }
}

// Problem: Implement a program that generates random numbers and notifies observers when a new number is generated
int main() {
    srand(time(NULL));
    Subject subject = {NULL};

    Observer observer1 = {NULL, NULL};
    Observer observer2 = {NULL, NULL};

    observer1.update = [](void* obj) {
        int* number = (int*)obj;
        printf("Observer 1: New number generated: %d\n", *number);
    };

    observer2.update = [](void* obj) {
        int* number = (int*)obj;
        printf("Observer 2: New number generated: %d\n", *number);
    };

    addObserver(&subject, &observer1);
    addObserver(&subject, &observer2);

    while (1) {
        int number = rand() % 100;
        getInstance()->data = number;
        notifyObservers(&subject);
        sleep(1);
    }

    return 0;
}