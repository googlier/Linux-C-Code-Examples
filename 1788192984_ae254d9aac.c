#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Observer pattern implementation
typedef struct Observer {
    void (*update)(void*);
    struct Observer* next;
} Observer;

typedef struct Subject {
    Observer* observers;
} Subject;

void attach(Subject* s, Observer* o) {
    o->next = s->observers;
    s->observers = o;
}

void detach(Subject* s, Observer* o) {
    Observer* current = s->observers;
    Observer* prev = NULL;
    while (current != NULL) {
        if (current == o) {
            if (prev == NULL) {
                s->observers = current->next;
            } else {
                prev->next = current->next;
            }
            break;
        }
        prev = current;
        current = current->next;
    }
}

void notify(Subject* s) {
    Observer* current = s->observers;
    while (current != NULL) {
        current->update(s);
        current = current->next;
    }
}

// Subject class for temperature readings
typedef struct TemperatureSensor {
    Subject subject;
    int temperature;
} TemperatureSensor;

void updateTemperature(TemperatureSensor* ts, int temp) {
    ts->temperature = temp;
    notify(&ts->subject);
}

// Observer class to display temperature
void displayTemperature(void* arg) {
    TemperatureSensor* ts = (TemperatureSensor*)arg;
    printf("Current Temperature: %d\n", ts->temperature);
}

int main() {
    srand(time(0));

    TemperatureSensor ts;
    ts.subject.observers = NULL;

    Observer o1 = { displayTemperature, NULL };
    Observer o2 = { displayTemperature, NULL };

    attach(&ts.subject, &o1);
    attach(&ts.subject, &o2);

    for (int i = 0; i < 5; i++) {
        int temp = rand() % 100;
        updateTemperature(&ts, temp);
        sleep(1);
    }

    detach(&ts.subject, &o1);
    detach(&ts.subject, &o2);

    return 0;
}