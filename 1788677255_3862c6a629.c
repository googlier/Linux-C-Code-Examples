#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    int age;
    char name[50];
} Person;

Person* create_person(int age, const char* name) {
    Person* person = (Person*)malloc(sizeof(Person));
    if (person == NULL) {
        return NULL;
    }
    person->age = age;
    strncpy(person->name, name, sizeof(person->name) - 1);
    person->name[sizeof(person->name) - 1] = '\0';
    return person;
}

void destroy_person(Person* person) {
    if (person != NULL) {
        free(person);
    }
}

void print_person(const Person* person) {
    if (person != NULL) {
        printf("Name: %s, Age: %d\n", person->name, person->age);
    }
}

int main() {
    srand(time(NULL));
    int age = rand() % 100;
    char name[50];
    snprintf(name, sizeof(name), "Person%d", rand() % 1000);

    Person* person = create_person(age, name);
    if (person != NULL) {
        print_person(person);
        destroy_person(person);
    }

    return 0;
}