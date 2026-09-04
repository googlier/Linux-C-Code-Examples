#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer Observer;
struct Observer {
    void (*update)(Observer*, int);
    Observer* next;
};

void update(Observer* observer, int value) {
    printf("Observer received value: %d\n", value);
}

Observer* create_observer(void (*update)(Observer*, int)) {
    Observer* observer = malloc(sizeof(Observer));
    observer->update = update;
    observer->next = NULL;
    return observer;
}

void notify_observers(Observer* head, int value) {
    Observer* current = head;
    while (current != NULL) {
        current->update(current, value);
        current = current->next;
    }
}

// Singleton Pattern
typedef struct Singleton Singleton;
struct Singleton {
    int data;
    Singleton* instance;
};

Singleton* get_instance(int data) {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = malloc(sizeof(Singleton));
        instance->data = data;
        instance->instance = instance;
    }
    return instance;
}

// Subject Pattern
typedef struct Subject Subject;
struct Subject {
    Observer* observers;
    int data;
};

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
            break;
        }
        prev = current;
        current = current->next;
    }
}

void set_data(Subject* subject, int data) {
    subject->data = data;
    notify_observers(subject->observers, data);
}

int get_data(Subject* subject) {
    return subject->data;
}

int main() {
    srand(time(NULL));

    Subject subject;
    subject.observers = NULL;

    Observer* observer1 = create_observer(update);
    Observer* observer2 = create_observer(update);

    attach(&subject, observer1);
    attach(&subject, observer2);

    set_data(&subject, rand() % 100);
    set_data(&subject, rand() % 100);

    detach(&subject, observer1);

    set_data(&subject, rand() % 100);

    return 0;
}