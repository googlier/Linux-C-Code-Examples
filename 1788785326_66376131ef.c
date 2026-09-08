#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Pattern
typedef struct Singleton {
    int value;
} Singleton;

Singleton* getInstance() {
    static Singleton* instance = NULL;
    if (instance == NULL) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->value = rand() % 100;
    }
    return instance;
}

// Observer Pattern
typedef struct Observer {
    void (*update)(int);
} Observer;

typedef struct Subject {
    Observer* observers[10];
    int count;
} Subject;

void addObserver(Subject* subject, Observer* observer) {
    subject->observers[subject->count++] = observer;
}

void notifyObservers(Subject* subject, int newValue) {
    for (int i = 0; i < subject->count; i++) {
        subject->observers[i]->update(newValue);
    }
}

void updateObserver(int newValue) {
    printf("Observer received new value: %d\n", newValue);
}

int main() {
    srand(time(NULL));

    Subject subject;
    subject.count = 0;

    Observer observer1 = {updateObserver};
    Observer observer2 = {updateObserver};

    addObserver(&subject, &observer1);
    addObserver(&subject, &observer2);

    Singleton* singleton = getInstance();
    printf("Singleton value: %d\n", singleton->value);

    notifyObservers(&subject, singleton->value);

    return 0;
}