#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_NAME_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    int age;
} Person;

typedef struct {
    Person *people;
    int count;
    int capacity;
} PeopleContainer;

void initContainer(PeopleContainer *container, int initialCapacity) {
    container->people = (Person *)malloc(initialCapacity * sizeof(Person));
    container->count = 0;
    container->capacity = initialCapacity;
}

void addPerson(PeopleContainer *container, Person person) {
    if (container->count >= container->capacity) {
        container->capacity *= 2;
        container->people = (Person *)realloc(container->people, container->capacity * sizeof(Person));
    }
    container->people[container->count++] = person;
}

void printPeople(PeopleContainer *container) {
    for (int i = 0; i < container->count; i++) {
        printf("Name: %s, Age: %d\n", container->people[i].name, container->people[i].age);
    }
}

int main() {
    srand(time(0));

    PeopleContainer container;
    initContainer(&container, 5);

    for (int i = 0; i < 10; i++) {
        Person person;
        snprintf(person.name, MAX_NAME_LENGTH, "Person%d", rand() % 100);
        person.age = rand() % 100;
        addPerson(&container, person);
    }

    printPeople(&container);

    free(container.people);

    return 0;
}