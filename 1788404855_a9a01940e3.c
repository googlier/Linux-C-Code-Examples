#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer Pattern
#define MAX_OBSERVERS 10

typedef struct Observer {
    void (*update)(int);
    struct Observer *next;
} Observer;

typedef struct Subject {
    int data;
    Observer *observers[MAX_OBSERVERS];
    int count;
} Subject;

void addObserver(Subject *subject, Observer *observer) {
    if (subject->count < MAX_OBSERVERS) {
        subject->observers[subject->count++] = observer;
    }
}

void notifyObservers(Subject *subject) {
    for (int i = 0; i < subject->count; i++) {
        subject->observers[i]->update(subject->data);
    }
}

void updateObserver(Observer *observer, int data) {
    printf("Observer updated with data: %d\n", data);
}

// Problem: Implement a simple temperature monitoring system
// Subject: TemperatureSensor
// Observers: Display, Logger

typedef struct TemperatureSensor {
    Subject subject;
} TemperatureSensor;

void setTemperature(TemperatureSensor *sensor, int temperature) {
    sensor->subject.data = temperature;
    notifyObservers(&sensor->subject);
}

int main() {
    srand(time(NULL));

    TemperatureSensor sensor;
    Observer display = {updateObserver, NULL};
    Observer logger = {updateObserver, NULL};

    addObserver(&sensor.subject, &display);
    addObserver(&sensor.subject, &logger);

    for (int i = 0; i < 5; i++) {
        setTemperature(&sensor, rand() % 100);
        sleep(1);
    }

    return 0;
}