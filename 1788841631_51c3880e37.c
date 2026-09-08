#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
#define MAX_INSTANCES 1

typedef struct {
    int instanceCount;
} Singleton;

Singleton* getInstance() {
    static Singleton instance;
    if (instance.instanceCount < MAX_INSTANCES) {
        instance.instanceCount++;
        return &instance;
    }
    return NULL;
}

// Observer Pattern
typedef struct Observer {
    struct Observer* next;
    void (*update)(int);
} Observer;

typedef struct Subject {
    Observer* observers;
    void (*addObserver)(Observer*);
    void (*removeObserver)(Observer*);
    void (*notify)(int);
} Subject;

void add_observer(Subject* s, Observer* o) {
    o->next = s->observers;
    s->observers = o;
}

void remove_observer(Subject* s, Observer* o) {
    Observer* current = s->observers;
    Observer* previous = NULL;
    while (current != NULL) {
        if (current == o) {
            if (previous == NULL) {
                s->observers = current->next;
            } else {
                previous->next = current->next;
            }
            break;
        }
        previous = current;
        current = current->next;
    }
}

void notify_observers(Subject* s, int value) {
    Observer* observer = s->observers;
    while (observer != NULL) {
        observer->update(value);
        observer = observer->next;
    }
}

void update_observer(Observer* o, int value) {
    printf("Observer updated with value: %d\n", value);
}

// Problem: Implement a simple counter that increments every second
int main() {
    srand(time(NULL));
    Singleton* singleton = getInstance();
    if (singleton == NULL) {
        printf("Singleton instance limit reached\n");
        return 1;
    }

    Subject subject;
    subject.observers = NULL;
    subject.addObserver = add_observer;
    subject.removeObserver = remove_observer;
    subject.notify = notify_observers;

    Observer observer;
    observer.update = update_observer;

    subject.addObserver(&observer);

    while (1) {
        int value = rand() % 100;
        subject.notify(&value);
        sleep(1);
    }

    return 0;
}