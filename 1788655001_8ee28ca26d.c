#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_STR_LEN 100

typedef struct {
    char *name;
    int age;
} Person;

Person* createPerson(const char *name, int age) {
    Person *p = (Person*)malloc(sizeof(Person));
    p->name = strdup(name);
    p->age = age;
    return p;
}

void destroyPerson(Person *p) {
    free(p->name);
    free(p);
}

void printPerson(const Person *p) {
    printf("Name: %s, Age: %d\n", p->name, p->age);
}

int comparePeople(const void *a, const void *b) {
    const Person *personA = *(const Person* const*)a;
    const Person *personB = *(const Person* const*)b;
    return personA->age - personB->age;
}

int main() {
    srand(time(NULL));

    Person *people[5];
    people[0] = createPerson("Alice", rand() % 50);
    people[1] = createPerson("Bob", rand() % 50);
    people[2] = createPerson("Charlie", rand() % 50);
    people[3] = createPerson("David", rand() % 50);
    people[4] = createPerson("Eve", rand() % 50);

    qsort(people, 5, sizeof(Person*), comparePeople);

    for (int i = 0; i < 5; i++) {
        printPerson(people[i]);
    }

    for (int i = 0; i < 5; i++) {
        destroyPerson(people[i]);
    }

    return 0;
}