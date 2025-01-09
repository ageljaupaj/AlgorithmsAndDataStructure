#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int min(int a, int b, int c) {
    return (a < b ? (a < c ? a : c) : (b < c ? b : c)); // Trova il minimo tra tre numeri
}

int edit_distance(const char *s1, const char *s2) {
    int m = strlen(s1);
    int n = strlen(s2);

    // Creazione della tabella per salvare i risultati parziali
    int **dp = (int **)malloc((m + 1) * sizeof(int *));
    for (int i = 0; i <= m; i++) {
        dp[i] = (int *)malloc((n + 1) * sizeof(int));
    }

    // Riempimento della tabella
    for (int i = 0; i <= m; i++) {
        for (int j = 0; j <= n; j++) {
            if (i == 0) {
                dp[i][j] = j; // Se s1 e vuota, bisogna aggiungere tutti i caratteri di s2
            } else if (j == 0) {
                dp[i][j] = i; // Se s2 e vuota, bisogna rimuovere tutti i caratteri di s1
            } else if (s1[i - 1] == s2[j - 1]) {
                dp[i][j] = dp[i - 1][j - 1]; // I caratteri sono uguali, non serve fare nulla
            } else {
                dp[i][j] = 1 + min(dp[i][j - 1],   // Inserisci
                                   dp[i - 1][j],   // Rimuovi
                                   dp[i - 1][j - 1]); // Sostituisci
            }
        }
    }

    // Il risultato finale e nell'ultima cella
    int result = dp[m][n];

    // Free memory
    for (int i = 0; i <= m; i++) {
        free(dp[i]);
    }
    free(dp);

    return result;
}
