#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
typedef struct {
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

// Observer Design Pattern
typedef struct Observer Observer;
typedef struct Subject Subject;

struct Observer {
    void (*update)(Observer*, int);
    Observer* next;
};

struct Subject {
    int value;
    Observer* firstObserver;
};

void notify(Subject* subject) {
    Observer* observer = subject->firstObserver;
    while (observer != NULL) {
        observer->update(observer, subject->value);
        observer = observer->next;
    }
}

void addObserver(Subject* subject, Observer* observer) {
    observer->next = subject->firstObserver;
    subject->firstObserver = observer;
}

void updateValue(Observer* observer, int newValue) {
    printf("Observer got updated with value: %d\n", newValue);
}

int main() {
    srand(time(NULL));
    
    Subject subject = {0, NULL};
    
    Observer observer1 = {updateValue, NULL};
    Observer observer2 = {updateValue, NULL};
    
    addObserver(&subject, &observer1);
    addObserver(&subject, &observer2);
    
    while (1) {
        subject.value = rand() % 100;
        notify(&subject);
        sleep(1);
    }
    
    return 0;
}