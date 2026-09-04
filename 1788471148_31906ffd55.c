#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton design pattern
typedef struct {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    return &instance;
}

// Factory design pattern
typedef struct {
    int (*create)(int);
} Factory;

int createSingletonInstance(int value) {
    getInstance()->value = value;
    return getInstance()->value;
}

Factory factory = {createSingletonInstance};

// Observer design pattern
typedef struct Observer {
    struct Observer* next;
    void (*update)(int);
} Observer;

void add_observer(Observer** head, Observer* new_observer) {
    new_observer->next = *head;
    *head = new_observer;
}

void notify_observers(Observer* head, int value) {
    Observer* current = head;
    while (current != NULL) {
        current->update(value);
        current = current->next;
    }
}

// Subject
typedef struct {
    Observer* observers;
} Subject;

void subject_register_observer(Subject* subject, Observer* observer) {
    add_observer(&subject->observers, observer);
}

void subject_notify_observers(Subject* subject, int value) {
    notify_observers(subject->observers, value);
}

// Main function
int main() {
    srand(time(NULL));
    Subject subject = {NULL};

    Observer observer1 = {NULL, (void (*)(int))printf};
    Observer observer2 = {NULL, (void (*)(int))printf};

    subject_register_observer(&subject, &observer1);
    subject_register_observer(&subject, &observer2);

    int random_value = rand() % 100;
    subject_notify_observers(&subject, random_value);

    return 0;
}