#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
typedef struct Observer {
    void (*update)(void*);
} Observer;

typedef struct Subject {
    Observer** observers;
    int count;
} Subject;

void addObserver(Subject* subject, Observer* observer) {
    subject->observers = realloc(subject->observers, (subject->count + 1) * sizeof(Observer*));
    subject->observers[subject->count++] = observer;
}

void notifyObservers(Subject* subject) {
    for (int i = 0; i < subject->count; i++) {
        subject->observers[i]->update(subject);
    }
}

// Concrete Subject
typedef struct DataSubject {
    Subject subject;
    int data;
} DataSubject;

void setData(DataSubject* ds, int data) {
    ds->data = data;
    notifyObservers(&ds->subject);
}

// Concrete Observer
typedef struct DataObserver {
    int id;
} DataObserver;

void update(void* obj) {
    DataObserver* observer = (DataObserver*)obj;
    printf("Observer %d received data update\n", observer->id);
}

int main() {
    srand(time(NULL));

    DataSubject ds;
    ds.subject.observers = NULL;
    ds.subject.count = 0;
    ds.data = 0;

    DataObserver o1 = {1};
    DataObserver o2 = {2};

    addObserver(&ds.subject, &o1);
    addObserver(&ds.subject, &o2);

    for (int i = 0; i < 5; i++) {
        setData(&ds, rand() % 100);
        sleep(1);
    }

    return 0;
}