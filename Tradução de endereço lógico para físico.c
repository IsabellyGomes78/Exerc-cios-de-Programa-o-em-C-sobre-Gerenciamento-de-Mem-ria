#include <stdio.h>

int main() {
    // Tabela de páginas simulada (8 páginas, cada uma de 1KB)
    // Se o valor for -1, significa "page fault"
    int pagetable[8] = {2, -1, 5, 0, -1, 3, -1, 1};

    int logical_address, page_number, offset, frame_number, physical_address;

    // Entrada do endereço lógico
    printf("Digite o endereco logico (em decimal): ");
    scanf("%d", &logical_address);

    // Cada página tem 1KB = 1024 bytes
    page_number = logical_address / 1024;  // Calcula o número da página
    offset = logical_address % 1024;       // Calcula o deslocamento dentro da página

    // Verifica se a página existe na tabela
    if (page_number < 0 || page_number >= 8) {
        printf("Endereco invalido!\n");
        return 0;
    }

    // Obtém o número do quadro (frame)
    frame_number = pagetable[page_number];

    // Se for -1, houve page fault
    if (frame_number == -1) {
        printf("Page fault!\n");
    } else {
        // Calcula o endereço físico: frame * tamanho_da_pagina + deslocamento
        physical_address = frame_number * 1024 + offset;
        printf("Endereco fisico: %d\n", physical_address);
    }

    return 0;
}
