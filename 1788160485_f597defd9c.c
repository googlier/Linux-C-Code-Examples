#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
static struct Singleton* instance = NULL;

struct Singleton {
    int data;
    struct Singleton* getInstance();
};

struct Singleton* Singleton::getInstance() {
    if (instance == NULL) {
        instance = (struct Singleton*)malloc(sizeof(struct Singleton));
        instance->data = rand() % 100;
    }
    return instance;
}

// Observer Design Pattern
typedef void (*Callback)(int);

struct Observer {
    Callback cb;
    struct Observer* next;
};

struct Subject {
    int state;
    struct Observer* observers;
    void addObserver(Callback cb);
    void notifyObservers();
};

void Subject::addObserver(Callback cb) {
    struct Observer* newObserver = (struct Observer*)malloc(sizeof(struct Observer));
    newObserver->cb = cb;
    newObserver->next = observers;
    observers = newObserver;
}

void Subject::notifyObservers() {
    struct Observer* current = observers;
    while (current != NULL) {
        current->cb(state);
        current = current->next;
    }
}

int main() {
    srand(time(NULL));

    struct Subject subject;
    subject.observers = NULL;

    void display(int data) {
        printf("Data changed: %d\n", data);
    }

    subject.addObserver(display);

    struct Singleton* singleton = Singleton::getInstance();
    printf("Singleton data: %d\n", singleton->data);

    subject.state = singleton->data;
    subject.notifyObservers();

    return 0;
}