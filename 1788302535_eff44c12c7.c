#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    int age;
    char name[50];
} Person;

typedef struct {
    void (*add_person)(Person*);
    void (*print_people)();
} PersonManager;

PersonManager manager = {
    .add_person = NULL,
    .print_people = NULL
};

void add_person(Person *person) {
    static Person people[100];
    static int count = 0;
    if (count >= 100) {
        printf("Cannot add more people\n");
        return;
    }
    people[count++] = *person;
}

void print_people() {
    static Person people[100];
    static int count = 0;
    if (count == 0) {
        printf("No people added yet\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        printf("Person %d: %s, %d\n", i + 1, people[i].name, people[i].age);
    }
}

int main() {
    srand(time(NULL));
    manager.add_person = add_person;
    manager.print_people = print_people;

    Person person;
    person.age = rand() % 100 + 1;
    snprintf(person.name, sizeof(person.name), "Person%d", rand() % 1000 + 1);
    manager.add_person(&person);

    manager.print_people();

    return 0;
}