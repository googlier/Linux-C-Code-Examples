#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer Observer;
typedef struct Subject Subject;

struct Observer {
    void (*update)(Subject*);
    Observer* next;
};

struct Subject {
    Observer* observers;
    int value;
};

void add_observer(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void remove_observer(Subject* subject, Observer* observer) {
    Observer* current = subject->observers;
    Observer* previous = NULL;

    while (current != NULL) {
        if (current == observer) {
            if (previous == NULL) {
                subject->observers = current->next;
            } else {
                previous->next = current->next;
            }
            free(observer);
            return;
        }
        previous = current;
        current = current->next;
    }
}

void notify_observers(Subject* subject) {
    Observer* current = subject->observers;
    while (current != NULL) {
        current->update(subject);
        current = current->next;
    }
}

void update_observer(Subject* subject) {
    printf("Value updated to: %d\n", subject->value);
}

int main() {
    srand(time(NULL));

    Subject* subject = (Subject*)malloc(sizeof(Subject));
    subject->observers = NULL;
    subject->value = 0;

    Observer* observer1 = (Observer*)malloc(sizeof(Observer));
    observer1->update = update_observer;
    observer1->next = NULL;

    Observer* observer2 = (Observer*)malloc(sizeof(Observer));
    observer2->update = update_observer;
    observer2->next = NULL;

    add_observer(subject, observer1);
    add_observer(subject, observer2);

    subject->value = rand() % 100;

    notify_observers(subject);

    remove_observer(subject, observer1);

    subject->value = rand() % 100;

    notify_observers(subject);

    free(subject);
    free(observer1);
    free(observer2);

    return 0;
}