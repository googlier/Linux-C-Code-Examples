#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static int* singleton_instance = NULL;

int* get_singleton_instance() {
    if (singleton_instance == NULL) {
        singleton_instance = (int*)malloc(sizeof(int));
        *singleton_instance = rand() % 100;
    }
    return singleton_instance;
}

void free_singleton_instance() {
    if (singleton_instance != NULL) {
        free(singleton_instance);
        singleton_instance = NULL;
    }
}

// Observer Design Pattern
typedef struct Observer {
    struct Observer* next;
    void (*update)(int);
} Observer;

typedef struct Subject {
    Observer* observers;
    int value;
} Subject;

void attach(Subject* subject, Observer* observer) {
    observer->next = subject->observers;
    subject->observers = observer;
}

void detach(Subject* subject, Observer* observer) {
    Observer* current = subject->observers;
    Observer* prev = NULL;
    while (current != NULL) {
        if (current == observer) {
            if (prev == NULL) {
                subject->observers = current->next;
            } else {
                prev->next = current->next;
            }
            return;
        }
        prev = current;
        current = current->next;
    }
}

void notify(Subject* subject) {
    Observer* current = subject->observers;
    while (current != NULL) {
        current->update(subject->value);
        current = current->next;
    }
}

void observer_update(int value) {
    printf("Observer updated with value: %d\n", value);
}

int main() {
    srand(time(NULL));

    Subject subject = {NULL, 0};
    Observer observer1 = {NULL, observer_update};
    Observer observer2 = {NULL, observer_update};

    attach(&subject, &observer1);
    attach(&subject, &observer2);

    *get_singleton_instance() = 42;
    subject.value = *get_singleton_instance();
    notify(&subject);

    detach(&subject, &observer1);

    subject.value = *get_singleton_instance();
    notify(&subject);

    free_singleton_instance();

    return 0;
}