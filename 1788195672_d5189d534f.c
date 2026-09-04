#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern

// Observer interface
typedef struct Observer Observer;

struct Observer {
    void (*update)(Observer *, int);
};

// Subject class
typedef struct Subject Subject;

struct Subject {
    Observer **observers;
    int observer_count;
};

// Constructor for Subject
Subject* create_subject() {
    Subject *s = (Subject *)malloc(sizeof(Subject));
    s->observers = NULL;
    s->observer_count = 0;
    return s;
}

// Method to add an observer
void add_observer(Subject *s, Observer *o) {
    s->observers = (Observer **)realloc(s->observers, (s->observer_count + 1) * sizeof(Observer *));
    s->observers[s->observer_count] = o;
    s->observer_count++;
}

// Method to notify observers
void notify_observers(Subject *s, int data) {
    for (int i = 0; i < s->observer_count; i++) {
        s->observers[i]->update(s->observers[i], data);
    }
}

// Concrete Observer
typedef struct ConcreteObserver ConcreteObserver;

struct ConcreteObserver {
    Observer base;
    int id;
};

// Constructor for ConcreteObserver
ConcreteObserver* create_concrete_observer(int id) {
    ConcreteObserver *co = (ConcreteObserver *)malloc(sizeof(ConcreteObserver));
    co->base.update = update_concrete_observer;
    co->id = id;
    return co;
}

// Update method for ConcreteObserver
void update_concrete_observer(Observer *o, int data) {
    ConcreteObserver *co = (ConcreteObserver *)o;
    printf("Observer %d received data: %d\n", co->id, data);
}

int main() {
    srand(time(NULL));
    Subject *subject = create_subject();
    ConcreteObserver *observer1 = create_concrete_observer(1);
    ConcreteObserver *observer2 = create_concrete_observer(2);

    add_observer(subject, (Observer *)observer1);
    add_observer(subject, (Observer *)observer2);

    int random_data = rand() % 100;
    notify_observers(subject, random_data);

    free(subject->observers);
    free(subject);
    free(observer1);
    free(observer2);

    return 0;
}