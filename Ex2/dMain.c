#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include "editDistance.h"

#define MAX_LEN 100

// Converte tutto in minuscolo e rimuove la punteggiatura
void to_lowercase_and_strip_punctuation(char *str) {
    char *src = str, *dst = str;
    while (*src) {
        if (!ispunct((unsigned char)*src)) {
            *dst = tolower((unsigned char)*src);
            dst++;
        }
        src++;
    }
    *dst = '\0';
}

// Trova le parole più vicine in base alla distanza
void find_closest_words(const char *word, char dictionary[][MAX_LEN], int dict_size, 
                        char closest_words[][MAX_LEN], int *min_distance) {
    *min_distance = MAX_LEN; 
    char word_lower[MAX_LEN];
    strcpy(word_lower, word);
    to_lowercase_and_strip_punctuation(word_lower);
    int word_len = strlen(word_lower);

    int left = 0, right = dict_size - 1, start = -1, end = -1;

    // Cerca il primo match
    while (left <= right) {
        int mid = (left + right) / 2;
        char mid_word[MAX_LEN];
        strcpy(mid_word, dictionary[mid]);
        to_lowercase_and_strip_punctuation(mid_word);

        if (mid_word[0] == word_lower[0]) {
            start = mid;
            right = mid - 1;
        } else if (mid_word[0] < word_lower[0]) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    if (start == -1) return;

    // Cerca l'ultimo match
    left = start, right = dict_size - 1;
    while (left <= right) {
        int mid = (left + right) / 2;
        char mid_word[MAX_LEN];
        strcpy(mid_word, dictionary[mid]);
        to_lowercase_and_strip_punctuation(mid_word);

        if (mid_word[0] == word_lower[0]) {
            end = mid;
            left = mid + 1;
        } else if (mid_word[0] < word_lower[0]) {
            left = mid + 1;
        } else {
            right = mid - 1;
        }
    }

    if (end == -1) return;

    for (int i = start; i <= end; i++) {
        char dict_word_lower[MAX_LEN];
        strcpy(dict_word_lower, dictionary[i]);
        to_lowercase_and_strip_punctuation(dict_word_lower);

        int dict_word_len = strlen(dict_word_lower);
        if (dict_word_len < word_len - 1 || dict_word_len > word_len + 1) continue;

        if (dict_word_lower[0] != word_lower[0] || 
            (dict_word_lower[1] != word_lower[1] && 
             dict_word_lower[dict_word_len - 1] != word_lower[word_len - 1]) || 
            dict_word_lower[dict_word_len - 2] != word_lower[word_len - 2]) {
            continue;
        }

        int distance = edit_distance(word_lower, dict_word_lower);
        if (distance < *min_distance) {
            *min_distance = distance;
            strcpy(closest_words[0], dictionary[i]);
            closest_words[1][0] = '\0';
        } else if (distance == *min_distance) {
            if (closest_words[1][0] != '\0') {
                strcat(closest_words[1], ", ");
            }
            strcat(closest_words[1], dictionary[i]);
        }

        if (*min_distance == 0) break;
    }
}

int main() {
    // Apre i file
    FILE *correctme = fopen("../correctme.txt", "r");
    FILE *dictionary = fopen("../dictionary.txt", "r");

    if (!correctme || !dictionary) {
        perror("Errore nell'apertura del file");
        return 1;
    }

    // Alloca memoria per le parole
    char (*correct_words)[MAX_LEN] = malloc(100 * sizeof(*correct_words));
    char (*dictionary_words)[MAX_LEN] = malloc(661562 * sizeof(*dictionary_words));

    if (!correct_words || !dictionary_words) {
        fprintf(stderr, "Errore nella memoria\n");
        return 1;
    }

    // Legge le parole dai file
    int correct_count = 0, dictionary_count = 0;
    while (fscanf(correctme, "%99s", correct_words[correct_count]) != EOF) {
        correct_count++;
    }
    while (fscanf(dictionary, "%99s", dictionary_words[dictionary_count]) != EOF) {
        dictionary_count++;
    }

    fclose(correctme);
    fclose(dictionary);

    // Trova le parole più vicine
    for (int i = 0; i < correct_count; i++) {
        char closest_words[2][MAX_LEN] = {{'\0'}, {'\0'}};
        int min_distance;
        find_closest_words(correct_words[i], dictionary_words, dictionary_count, closest_words, &min_distance);

        printf("Parole più vicine a \"%s\": %s con distanza %d\n", correct_words[i], closest_words[0], min_distance);
        if (closest_words[1][0] != '\0') {
            printf("Altre parole con la stessa distanza: %s\n", closest_words[1]);
        }
    }

    // Calcola la distanza di editing
    char s1[MAX_LEN], s2[MAX_LEN];
    printf("Inserisci la prima stringa: ");
    scanf("%99s", s1);
    printf("Inserisci la seconda stringa: ");
    scanf("%99s", s2);

    int distance = edit_distance(s1, s2);
    printf("Distanza di editing tra \"%s\" e \"%s\": %d\n", s1, s2, distance);

    free(correct_words);
    free(dictionary_words);

    return 0;
}
