#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct Singleton {
    int data;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->data = 0;
    }
    return instance;
}

// Observer Design Pattern
typedef struct Observer {
    void (*update)(struct Observer*, int);
} Observer;

typedef struct Subject {
    Observer* observers[10];
    int count;
    int state;
} Subject;

void add_observer(Subject* subject, Observer* observer) {
    if (subject->count < 10) {
        subject->observers[subject->count++] = observer;
    }
}

void notify_observers(Subject* subject, int state) {
    subject->state = state;
    for (int i = 0; i < subject->count; i++) {
        subject->observers[i]->update(subject->observers[i], state);
    }
}

void update_observer(Observer* observer, int state) {
    printf("Observer state updated to %d\n", state);
}

int main() {
    srand(time(0));
    Subject* subject = (Subject*)malloc(sizeof(Subject));
    subject->count = 0;

    Observer* observer1 = (Observer*)malloc(sizeof(Observer));
    observer1->update = update_observer;

    Observer* observer2 = (Observer*)malloc(sizeof(Observer));
    observer2->update = update_observer;

    add_observer(subject, observer1);
    add_observer(subject, observer2);

    int random_state = rand() % 100;
    notify_observers(subject, random_state);

    free(subject);
    free(observer1);
    free(observer2);

    return 0;
}