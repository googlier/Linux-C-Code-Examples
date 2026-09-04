#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
} Person;

typedef struct {
    void (*display)(Person*);
} Observer;

typedef struct {
    Person person;
    Observer observer;
} Subject;

void displayPerson(Person *p) {
    printf("Name: %s, Age: %d\n", p->name, p->age);
}

void updatePerson(Subject *s) {
    s->observer.display(&s->person);
}

int main() {
    Subject personSubject;
    strcpy(personSubject.person.name, "Alice");
    personSubject.person.age = 30;
    personSubject.observer.display = displayPerson;

    updatePerson(&personSubject);

    return 0;
}