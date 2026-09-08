#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Singleton Design Pattern
#define MAX_INSTANCE 1

typedef struct {
    int id;
} Singleton;

static Singleton* instance = NULL;
static int created = 0;

Singleton* get_instance() {
    if(created < MAX_INSTANCE) {
        instance = (Singleton*)malloc(sizeof(Singleton));
        instance->id = rand();
        created++;
    }
    return instance;
}

// Observer Design Pattern
typedef struct Observer {
    struct Observer* next;
    void (*update)(struct Observer*, int);
} Observer;

Observer* head = NULL;

void subscribe(Observer* observer) {
    observer->next = head;
    head = observer;
}

void notify_observers(int value) {
    Observer* current = head;
    while(current != NULL) {
        current->update(current, value);
        current = current->next;
    }
}

// Subject Design Pattern
typedef struct Subject {
    int state;
    void (*attach)(struct Subject*, Observer*);
    void (*detach)(struct Subject*, Observer*);
    void (*notify)(struct Subject*);
} Subject;

void attach(Subject* subject, Observer* observer) {
    subscribe(observer);
}

void detach(Subject* subject, Observer* observer) {
    Observer* current = head;
    Observer* prev = NULL;
    while(current != NULL) {
        if(current == observer) {
            if(prev == NULL) {
                head = current->next;
            } else {
                prev->next = current->next;
            }
            break;
        }
        prev = current;
        current = current->next;
    }
}

void notify(Subject* subject) {
    notify_observers(subject->state);
}

// Problem: Create a program that uses the Singleton, Observer, and Subject design patterns to simulate a weather station. The weather station should update its state and notify all observers about the change.

int main() {
    srand(time(NULL));
    Subject weather_station;
    weather_station.state = 0;
    weather_station.attach = attach;
    weather_station.detach = detach;
    weather_station.notify = notify;

    Observer* observer1 = (Observer*)malloc(sizeof(Observer));
    observer1->update = (void (*)(struct Observer*, int))printf;
    Observer* observer2 = (Observer*)malloc(sizeof(Observer));
    observer2->update = (void (*)(struct Observer*, int))printf;

    subscribe(observer1);
    subscribe(observer2);

    for(int i = 0; i < 5; i++) {
        weather_station.state = rand() % 100;
        weather_station.notify(&weather_station);
        sleep(1);
    }

    detach(&weather_station, observer1);
    detach(&weather_station, observer2);

    free(observer1);
    free(observer2);

    return 0;
}