#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 100

// Observer Pattern
typedef struct Observer Observer;
typedef struct Subject Subject;

struct Observer {
    void (*update)(void*, int);
    Observer* next;
};

struct Subject {
    int value;
    Observer* observers;
};

void add_observer(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void remove_observer(Subject* subject, Observer* observer) {
    Observer* current = subject->observers;
    Observer* prev = NULL;

    while (current != NULL) {
        if (current == observer) {
            if (prev == NULL) {
                subject->observers = current->next;
            } else {
                prev->next = current->next;
            }
            break;
        }
        prev = current;
        current = current->next;
    }
}

void notify_observers(Subject* subject) {
    Observer* current = subject->observers;
    while (current != NULL) {
        current->update(subject, subject->value);
        current = current->next;
    }
}

void set_value(Subject* subject, int value) {
    subject->value = value;
    notify_observers(subject);
}

void print_value(void* subject, int value) {
    printf("Value: %d\n", value);
}

int main() {
    srand(time(NULL));

    Subject* subject = (Subject*)malloc(sizeof(Subject));
    subject->value = 0;
    subject->observers = NULL;

    Observer* observer1 = (Observer*)malloc(sizeof(Observer));
    observer1->update = print_value;
    observer1->next = NULL;

    Observer* observer2 = (Observer*)malloc(sizeof(Observer));
    observer2->update = print_value;
    observer2->next = NULL;

    add_observer(subject, observer1);
    add_observer(subject, observer2);

    for (int i = 0; i < ARRAY_SIZE; i++) {
        set_value(subject, rand() % 100);
    }

    remove_observer(subject, observer1);
    remove_observer(subject, observer2);

    free(subject);
    free(observer1);
    free(observer2);

    return 0;
}