#include <stdio.h>

#define FRAMES 3     // Quantidade de quadros de memória
#define REF_SIZE 12  // Quantidade de referências a páginas

int main() {
    int pages[REF_SIZE] = {7, 0, 1, 2, 0, 3, 0, 4, 2, 3, 0, 3};
    int frames[FRAMES]; // Quadros de memória
    int count[FRAMES];  // Vetor auxiliar para LRU
    int i, j, k, faults, pos;

    // ==========================
    // Algoritmo FIFO (First In, First Out)
    // ==========================
    for (i = 0; i < FRAMES; i++) frames[i] = -1; // Inicializa os quadros vazios
    faults = 0;
    pos = 0; // Controla qual quadro será substituído

    for (i = 0; i < REF_SIZE; i++) {
        int found = 0;
        // Verifica se a página já está nos quadros
        for (j = 0; j < FRAMES; j++) {
            if (frames[j] == pages[i]) {
                found = 1;
                break;
            }
        }
        // Se não estiver, gera page fault e substitui a mais antiga
        if (!found) {
            frames[pos] = pages[i];
            pos = (pos + 1) % FRAMES; // Avança circularmente
            faults++;
        }
    }

    printf("Page faults (FIFO): %d\n", faults);

    // ==========================
    // Algoritmo LRU (Least Recently Used)
    // ==========================
    for (i = 0; i < FRAMES; i++) {
        frames[i] = -1; // Limpa os quadros
        count[i] = 0;   // Inicializa contadores
    }
    faults = 0;

    for (i = 0; i < REF_SIZE; i++) {
        int found = 0;

        // Verifica se a página já está em memória
        for (j = 0; j < FRAMES; j++) {
            if (frames[j] == pages[i]) {
                found = 1;
                count[j] = i; // Atualiza o tempo de uso
                break;
            }
        }

        // Se não estiver, substitui a menos usada recentemente
        if (!found) {
            int lru = 0;
            for (k = 1; k < FRAMES; k++) {
                if (count[k] < count[lru]) lru = k;
            }
            frames[lru] = pages[i];
            count[lru] = i;
            faults++;
        }
    }

    printf("Page faults (LRU): %d\n", faults);

    return 0;
}
