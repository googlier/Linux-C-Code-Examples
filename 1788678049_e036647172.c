#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LEN 100

typedef struct {
    char name[MAX_LEN];
    int age;
} Person;

typedef struct {
    Person *people;
    int count;
} PeopleContainer;

void addPerson(PeopleContainer *container, Person *person) {
    container->people = realloc(container->people, (container->count + 1) * sizeof(Person));
    if (container->people == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(1);
    }
    container->people[container->count] = *person;
    container->count++;
}

void printPeople(PeopleContainer *container) {
    for (int i = 0; i < container->count; i++) {
        printf("Name: %s, Age: %d\n", container->people[i].name, container->people[i].age);
    }
}

int main() {
    srand(time(0));
    PeopleContainer container;
    container.people = NULL;
    container.count = 0;

    for (int i = 0; i < 5; i++) {
        Person person;
        snprintf(person.name, MAX_LEN, "Person%d", i);
        person.age = rand() % 100;
        addPerson(&container, &person);
    }

    printPeople(&container);

    free(container.people);
    return 0;
}