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
typedef struct Observer Observer;
struct Observer {
    void (*update)(int);
    Observer* next;
};

void notifyObservers(int data, Observer* head) {
    Observer* current = head;
    while (current != NULL) {
        current->update(data);
        current = current->next;
    }
}

void addObserver(Observer** head, void (*update)(int)) {
    Observer* newObserver = (Observer*)malloc(sizeof(Observer));
    newObserver->update = update;
    newObserver->next = *head;
    *head = newObserver;
}

// Subject Class
typedef struct Subject Subject;
struct Subject {
    Singleton* singleton;
    Observer* observers;
};

void subjectChange(Subject* subject) {
    notifyObservers(subject->singleton->data, subject->observers);
}

// Observer Functions
void observer1(int data) {
    printf("Observer 1: Data changed to %d\n", data);
}

void observer2(int data) {
    printf("Observer 2: Data changed to %d\n", data);
}

int main() {
    srand(time(NULL));
    Subject subject = {getInstance(), NULL};
    add_observer(&subject.observers, observer1);
    add_observer(&subject.observers, observer2);

    for (int i = 0; i < 5; i++) {
        subjectChange(&subject);
        sleep(1);
    }

    Observer* current = subject.observers;
    while (current != NULL) {
        Observer* next = current->next;
        free(current);
        current = next;
    }

    free(subject.singleton);

    return 0;
}