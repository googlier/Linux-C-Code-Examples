#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int value;
} Box;

typedef struct {
    Box *boxes;
    int size;
} Container;

typedef struct {
    Container *containers;
    int size;
} Facility;

void initializeContainer(Container *container, int size) {
    container->boxes = (Box *)malloc(size * sizeof(Box));
    container->size = size;
}

void initializeFacility(Facility *facility, int size) {
    facility->containers = (Container *)malloc(size * sizeof(Container));
    facility->size = size;
    for (int i = 0; i < size; i++) {
        initializeContainer(&facility->containers[i], rand() % 10 + 1);
        for (int j = 0; j < facility->containers[i].size; j++) {
            facility->containers[i].boxes[j].value = rand() % 100;
        }
    }
}

void printFacility(Facility *facility) {
    for (int i = 0; i < facility->size; i++) {
        printf("Container %d:\n", i + 1);
        for (int j = 0; j < facility->containers[i].size; j++) {
            printf("Box %d: %d\n", j + 1, facility->containers[i].boxes[j].value);
        }
    }
}

void cleanup(Facility *facility) {
    for (int i = 0; i < facility->size; i++) {
        free(facility->containers[i].boxes);
    }
    free(facility->containers);
}

int main() {
    srand(time(NULL));
    Facility facility;
    initializeFacility(&facility, rand() % 5 + 1);
    printFacility(&facility);
    cleanup(&facility);
    return 0;
}