#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

void* factory(char* type) {
    if (strcmp(type, "ARRAY") == 0) {
        int* array = (int*)malloc(MAX * sizeof(int));
        for (int i = 0; i < MAX; i++) {
            array[i] = rand() % 100;
        }
        return array;
    } else if (strcmp(type, "LIST") == 0) {
        int* list = (int*)malloc(MAX * sizeof(int));
        for (int i = 0; i < MAX; i++) {
            list[i] = rand() % 100;
        }
        return list;
    } else {
        return NULL;
    }
}

void* observer(void* data, int type) {
    if (type == 1) {
        int* array = (int*)data;
        for (int i = 0; i < MAX; i++) {
            printf("%d ", array[i]);
        }
        printf("\n");
    } else if (type == 2) {
        int* list = (int*)data;
        for (int i = 0; i < MAX; i++) {
            printf("%d ", list[i]);
        }
        printf("\n");
    }
    return NULL;
}

int main() {
    srand(time(NULL));

    char type[10];
    printf("Enter ARRAY or LIST: ");
    scanf("%s", type);

    void* data = factory(type);
    if (data != NULL) {
        observer(data, (type[0] == 'A') ? 1 : 2);
        free(data);
    } else {
        printf("Invalid type\n");
    }

    return 0;
}