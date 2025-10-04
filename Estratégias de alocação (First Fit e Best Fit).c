#include <stdio.h>

#define N 5  // Número de buracos (espaços livres na memória)
#define M 4  // Número de pedidos de alocação

int main() {
    int holes[N] = {100, 500, 200, 300, 600};   // Tamanhos dos buracos
    int requests[M] = {212, 417, 112, 426};     // Tamanhos dos blocos pedidos
    int i, j;

    // ---------------------------
    // Estratégia FIRST FIT
    // ---------------------------
    printf("=== FIRST FIT ===\n");
    int holes_ff[N] = {100, 500, 200, 300, 600}; // Cópia dos buracos

    for (i = 0; i < M; i++) {
        for (j = 0; j < N; j++) {
            // Verifica se o buraco atual cabe o bloco
            if (holes_ff[j] >= requests[i]) {
                printf("Bloco %d (%d) alocado em buraco %d (%d)\n",
                       i + 1, requests[i], j + 1, holes_ff[j]);
                holes_ff[j] -= requests[i]; // Atualiza o espaço restante
                break;
            }
        }
        // Caso não tenha sido possível alocar
        if (j == N)
            printf("Bloco %d (%d) nao pode ser alocado.\n", i + 1, requests[i]);
    }

    // ---------------------------
    // Estratégia BEST FIT
    // ---------------------------
    printf("\n=== BEST FIT ===\n");
    int holes_bf[N] = {100, 500, 200, 300, 600}; // Cópia dos buracos

    for (i = 0; i < M; i++) {
        int best = -1; // Índice do melhor buraco encontrado
        for (j = 0; j < N; j++) {
            // Procura o menor buraco que caiba o bloco
            if (holes_bf[j] >= requests[i]) {
                if (best == -1 || holes_bf[j] < holes_bf[best])
                    best = j;
            }
        }
        // Se encontrou um buraco adequado
        if (best != -1) {
            printf("Bloco %d (%d) alocado em buraco %d (%d)\n",
                   i + 1, requests[i], best + 1, holes_bf[best]);
            holes_bf[best] -= requests[i]; // Atualiza espaço restante
        } else {
            printf("Bloco %d (%d) nao pode ser alocado.\n", i + 1, requests[i]);
        }
    }

    return 0;
}
