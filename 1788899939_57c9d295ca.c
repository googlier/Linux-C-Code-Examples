#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LENGTH 100

typedef struct {
    int age;
    char name[MAX_LENGTH];
} Person;

typedef struct {
    Person *people;
    int size;
} People;

void addPerson(People *people, Person *person) {
    people->people = realloc(people->people, (people->size + 1) * sizeof(Person));
    if (people->people == NULL) {
        fprintf(stderr, "Memory allocation failed\n");
        exit(EXIT_FAILURE);
    }
    people->people[people->size++] = *person;
}

void printPeople(People *people) {
    for (int i = 0; i < people->size; i++) {
        printf("Name: %s, Age: %d\n", people->people[i].name, people->people[i].age);
    }
}

int main() {
    People people = {0};
    Person person;

    printf("Enter name and age (or 'exit' to finish):\n");
    while (1) {
        scanf("%s", person.name);
        if (strcmp(person.name, "exit") == 0) break;
        scanf("%d", &person.age);
        addPerson(&people, &person);
    }

    printPeople(&people);

    free(people.people);
    return 0;
}