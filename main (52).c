#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WORDS 1000
#define WORD_LEN 50

typedef struct {
    char word[WORD_LEN];
    int count;
} WordFreq;

int findWord(WordFreq words[], int size, const char *word) {
    for (int i = 0; i < size; i++) {
        if (strcmp(words[i].word, word) == 0) {
            return i;
        }
    }
    return -1;
}

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int main() {
    FILE *file;
    char filename[100];
    char buffer[WORD_LEN];
    WordFreq words[MAX_WORDS];
    int size = 0;

    printf("Enter file name: ");
    scanf("%s", filename);

    file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    while (fscanf(file, "%49s", buffer) == 1) {
        toLowerCase(buffer);

        // Remove punctuation at end
        int len = strlen(buffer);
        if (ispunct(buffer[len - 1])) {
            buffer[len - 1] = '\0';
        }

        int index = findWord(words, size, buffer);
        if (index != -1) {
            words[index].count++;
        } else {
            strcpy(words[size].word, buffer);
            words[size].count = 1;
            size++;
        }
    }

    fclose(file);

    printf("\nWord Frequencies:\n");
    for (int i = 0; i < size; i++) {
        printf("%s: %d\n", words[i].word, words[i].count);
    }

    return 0;
}
