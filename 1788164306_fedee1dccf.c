#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STR_LEN 100

typedef struct {
    char name[MAX_STR_LEN];
    int age;
} Person;

typedef struct {
    void (*addPerson)(Person*);
    void (*removePerson)(int);
    Person** people;
    int count;
} PeopleManager;

void addPerson(Person* p, PeopleManager* pm) {
    pm->people[pm->count++] = p;
}

void removePerson(int index, PeopleManager* pm) {
    if (index >= 0 && index < pm->count) {
        for (int i = index; i < pm->count - 1; i++) {
            pm->people[i] = pm->people[i + 1];
        }
        pm->count--;
    }
}

int main() {
    PeopleManager pm;
    pm.people = (Person**)malloc(sizeof(Person*) * 10);
    pm.count = 0;

    Person p1 = {"Alice", 30};
    Person p2 = {"Bob", 25};

    addPerson(&p1, &pm);
    addPerson(&p2, &pm);

    printf("People:\n");
    for (int i = 0; i < pm.count; i++) {
        printf("%s, %d\n", pm.people[i]->name, pm.people[i]->age);
    }

    removePerson(0, &pm);

    printf("\nRemaining people:\n");
    for (int i = 0; i < pm.count; i++) {
        printf("%s, %d\n", pm.people[i]->name, pm.people[i]->age);
    }

    free(pm.people);

    return 0;
}