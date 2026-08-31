#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 10

// Observer pattern
typedef struct Observer {
    int (*update)(int);
    struct Observer *next;
} Observer;

typedef struct Subject {
    int value;
    Observer *observers;
} Subject;

int notify(Subject *subject) {
    Observer *current = subject->observers;
    while (current != NULL) {
        current->update(subject->value);
        current = current->next;
    }
    return 0;
}

Subject *create_subject() {
    Subject *subject = (Subject *)malloc(sizeof(Subject));
    subject->value = 0;
    subject->observers = NULL;
    return subject;
}

void add_observer(Subject *subject, Observer *observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

int update_observer(int newValue) {
    printf("Value updated to: %d\n", newValue);
    return 0;
}

int main() {
    srand(time(NULL));
    Subject *subject = create_subject();
    Observer *observer1 = (Observer *)malloc(sizeof(Observer));
    observer1->update = update_observer;
    Observer *observer2 = (Observer *)malloc(sizeof(Observer));
    observer2->update = update_observer;

    add_observer(subject, observer1);
    add_observer(subject, observer2);

    for (int i = 0; i < SIZE; i++) {
        subject->value = rand() % 100;
        notify(subject);
    }

    free(subject);
    free(observer1);
    free(observer2);

    return 0;
}