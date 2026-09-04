#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LEN 100

void bubbleSort(char arr[MAX_LEN][MAX_LEN], int n) {
    int i, j;
    for (i = 0; i < n-1; i++) {
        for (j = 0; j < n-i-1; j++) {
            if (strcmp(arr[j], arr[j+1]) > 0) {
                char temp[MAX_LEN];
                strcpy(temp, arr[j]);
                strcpy(arr[j], arr[j+1]);
                strcpy(arr[j+1], temp);
            }
        }
    }
}

int main() {
    srand(time(NULL));
    int n = rand() % 10 + 5;
    char arr[MAX_LEN][MAX_LEN];

    for (int i = 0; i < n; i++) {
        int len = rand() % MAX_LEN;
        for (int j = 0; j < len; j++) {
            arr[i][j] = rand() % 26 + 'a';
        }
        arr[i][len] = '\0';
    }

    bubbleSort(arr, n);

    for (int i = 0; i < n; i++) {
        printf("%s\n", arr[i]);
    }

    return 0;
}