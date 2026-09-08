#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Design Pattern
typedef struct Observer Observer;
typedef struct Subject Subject;

struct Observer {
    void (*update)(Observer*, int);
    Observer* next;
};

struct Subject {
    int value;
    Observer* observers;
};

void addObserver(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void removeObserver(Subject* subject, Observer* observer) {
    Observer* current = subject->observers;
    Observer* previous = NULL;

    while (current != NULL) {
        if (current == observer) {
            if (previous == NULL) {
                subject->observers = current->next;
            } else {
                previous->next = current->next;
            }
            break;
        }
        previous = current;
        current = current->next;
    }
}

void notifyObservers(Subject* subject) {
    Observer* observer = subject->observers;
    while (observer != NULL) {
        observer->update(observer, subject->value);
        observer = observer->next;
    }
}

void updateValue(Subject* subject, int newValue) {
    subject->value = newValue;
    notifyObservers(subject);
}

void observer1Update(Observer* observer, int value) {
    printf("Observer 1: %d\n", value);
}

void observer2Update(Observer* observer, int value) {
    printf("Observer 2: %d\n");
}

int main() {
    srand(time(NULL));

    Subject subject;
    subject.value = 0;
    subject.observers = NULL;

    Observer observer1 = {observer1Update, NULL};
    Observer observer2 = {observer2Update, NULL};

    addObserver(&subject, &observer1);
    addObserver(&subject, &observer2);

    for (int i = 0; i < 5; i++) {
        int newValue = rand() % 100;
        updateValue(&subject, newValue);
        sleep(1);
    }

    removeObserver(&subject, &observer1);

    for (int i = 0; i < 5; i++) {
        int newValue = rand() % 100;
        updateValue(&subject, newValue);
        sleep(1);
    }

    return 0;
}