#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
struct Subject {
    int state;
    void (*update)(struct Subject*);
};

struct Observer {
    struct Subject* subject;
    void (*notify)(void);
};

void subject_set_state(struct Subject* subject, int state) {
    subject->state = state;
    subject->update(subject);
}

void observer_notify(void) {
    printf("Observer notified\n");
}

void subject_update(struct Subject* subject) {
    for (Observer* observer = subject->observers; observer != NULL; observer = observer->next) {
        observer->notify();
    }
}

void subject_add_observer(struct Subject* subject, struct Observer* observer) {
    observer->subject = subject;
    observer->next = subject->observers;
    subject->observers = observer;
}

// Problem: Implement a simple system that counts the number of positive, negative, and zero numbers entered by the user. Use the Observer Pattern to notify when a new number is entered.

int main() {
    srand(time(NULL));

    struct Subject* numberSubject = (struct Subject*)malloc(sizeof(struct Subject));
    numberSubject->state = 0;
    numberSubject->update = subject_update;

    struct Observer* observer = (struct Observer*)malloc(sizeof(struct Observer));
    observer->notify = observer_notify;

    subject_add_observer(numberSubject, observer);

    int number;
    for (int i = 0; i < 10; i++) {
        number = rand() % 3 - 1; // Generates -1, 0, 1
        printf("Number entered: %d\n", number);
        subject_set_state(numberSubject, number);
    }

    free(numberSubject);
    free(observer);

    return 0;
}