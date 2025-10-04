#include <stdio.h>
#include <stdlib.h>

// Variável global inicializada → segmento DATA
int global_init = 10;

// Variável global não inicializada → segmento BSS
int global_no_init;

int main() {
    // Variável local → STACK
    int local = 5;

    // Variável alocada dinamicamente → HEAP
    int *heap_var = malloc(sizeof(int));
    *heap_var = 20;

    // Impressão dos endereços de cada tipo de variável
    printf("Endereco de global inicializada (DATA): %p\n", &global_init);
    printf("Endereco de global nao inicializada (BSS): %p\n", &global_no_init);
    printf("Endereco de variavel local (STACK): %p\n", &local);
    printf("Endereco de variavel no heap (HEAP): %p\n", heap_var);

    // Libera a memória alocada no heap
    free(heap_var);

    return 0;
}
