#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define ARRAY_SIZE 10

// Observer Interface
typedef void (*ObserverFunc)(int);

// Subject Class
typedef struct {
    int data;
    ObserverFunc* observers;
    int num_observers;
} Subject;

void SubjectAttach(Subject* subject, ObserverFunc observer) {
    subject->observers[subject->num_observers++] = observer;
}

void SubjectNotify(Subject* subject) {
    for (int i = 0; i < subject->num_observers; i++) {
        subject->observers[i](subject->data);
    }
}

// Concrete Subject
typedef struct {
    Subject subject;
    int numbers[ARRAY_SIZE];
} NumberGenerator;

void NumberGeneratorGenerate(NumberGenerator* generator) {
    srand(time(NULL));
    for (int i = 0; i < ARRAY_SIZE; i++) {
        generator->numbers[i] = rand() % 100;
    }
    generator->subject.data = generator->numbers[0];
    SubjectNotify(&generator->subject);
}

// Concrete Observer
void ObserverPrint(int data) {
    printf("Received data: %d\n", data);
}

int main() {
    NumberGenerator generator = { { NULL, 0, 0 }, { 0 } };
    generator.subject.observers = (ObserverFunc*)malloc(sizeof(ObserverFunc) * ARRAY_SIZE);
    if (generator.subject.observers == NULL) {
        printf("Memory allocation failed\n");
        return 1;
    }

    SubjectAttach(&generator.subject, ObserverPrint);

    NumberGeneratorGenerate(&generator);

    free(generator.subject.observers);

    return 0;
}