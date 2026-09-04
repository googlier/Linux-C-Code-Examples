#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

void* factory(const char* type) {
    if (strcmp(type, "Shape") == 0) {
        int choice = rand() % 2;
        if (choice == 0) {
            return (void*)malloc(sizeof(int));
        } else {
            return (void*)malloc(sizeof(double));
        }
    } else if (strcmp(type, "Algorithm") == 0) {
        int choice = rand() % 2;
        if (choice == 0) {
            return (void*)malloc(sizeof(int));
        } else {
            return (void*)malloc(sizeof(double));
        }
    }
    return NULL;
}

void usage() {
    printf("Usage: %s <type>\n", argv[0]);
    printf("Type: Shape, Algorithm\n");
    exit(1);
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        usage();
    }

    srand(time(NULL));
    void* obj = factory(argv[1]);

    if (obj != NULL) {
        printf("Object created of type %s\n", argv[1]);
        free(obj);
    } else {
        printf("Failed to create object of type %s\n", argv[1]);
    }

    return 0;
}