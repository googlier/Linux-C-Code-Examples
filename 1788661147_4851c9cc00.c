#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int value;
    struct Singleton *instance;
} Singleton;

Singleton* getInstance() {
    static Singleton *instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        if (instance != NULL) {
            instance->value = rand() % 100;
            instance->instance = instance;
        }
    }
    return instance;
}

// Observer Pattern
typedef struct Observer {
    int (*update)(int);
    struct Observer *next;
} Observer;

void registerObserver(Observer **head, Observer *observer) {
    Observer *temp = *head;
    if (temp == NULL) {
        *head = observer;
    } else {
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = observer;
    }
}

int notifyObservers(Observer *head, int newValue) {
    Observer *temp = head;
    int sum = 0;
    while (temp != NULL) {
        sum += temp->update(newValue);
        temp = temp->next;
    }
    return sum;
}

// Subject
typedef struct Subject {
    int value;
    Observer *observers;
} Subject;

void setValue(Subject *subject, int value) {
    subject->value = value;
    notifyObservers(subject->observers, value);
}

// Concrete Observer
int observerUpdate(int value) {
    printf("Observer received value: %d\n", value);
    return value;
}

int main() {
    srand(time(NULL));
    Singleton *singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    Subject subject;
    subject.value = 0;
    subject.observers = NULL;

    Observer observer1;
    observer1.update = observerUpdate;
    registerObserver(&subject.observers, &observer1);

    Observer observer2;
    observer2.update = observerUpdate;
    registerObserver(&subject.observers, &observer2);

    setValue(&subject, 10);
    setValue(&subject, 20);

    return 0;
}