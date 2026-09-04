#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_LEN 100

typedef struct {
    int length;
    char *data;
} String;

String *create_string(const char *init_data) {
    String *str = (String *)malloc(sizeof(String));
    str->length = strlen(init_data);
    str->data = (char *)malloc((str->length + 1) * sizeof(char));
    strcpy(str->data, init_data);
    return str;
}

void destroy_string(String *str) {
    free(str->data);
    free(str);
}

void reverse_string(String *str) {
    for (int i = 0; i < str->length / 2; i++) {
        char temp = str->data[i];
        str->data[i] = str->data[str->length - i - 1];
        str->data[str->length - i - 1] = temp;
    }
}

int main() {
    srand(time(NULL));
    int len = rand() % MAX_LEN + 1;
    char *data = (char *)malloc((len + 1) * sizeof(char));
    for (int i = 0; i < len; i++) {
        data[i] = 'a' + rand() % 26;
    }
    data[len] = '\0';

    String *str = create_string(data);
    reverse_string(str);

    printf("Original String: %s\n", str->data);
    printf("Reversed String: %s\n", str->data);

    destroy_string(str);
    free(data);

    return 0;
}