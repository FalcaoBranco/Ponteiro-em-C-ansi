#include <stdio.h>
#include <stdlib.h>

typedef struct Item {
    int valor;
    struct Item *proximo;
} Item;

void inserir(Item **inicio, int num) {
    Item *novo = (Item*)malloc(sizeof(Item));
    if (novo == NULL) return;

    novo->valor = num;

    if (*inicio == NULL) {
        *inicio = novo;
        novo->proximo = *inicio;
    } else {
        Item *aux = *inicio;
        while (aux->proximo != *inicio) {
            aux = aux->proximo;
        }
        aux->proximo = novo;
        novo->proximo = *inicio;
    }
}

void percorrerTresVezes(Item *inicio) {
    if (inicio == NULL) {
        printf("A lista esta vazia.\n");
        return;
    }

    int volta;
    for (volta = 1; volta <= 3; volta++) {
        printf("--- Volta %d ---\n", volta);
        
        Item *atual = inicio;
        do {
            printf("[%d] ", atual->valor);
            atual = atual->proximo;
        } while (atual != inicio);
        
        printf("\n\n");
    }
}

int main() {
    Item *lista = NULL;
    int qtd, i, valor;

    printf("Quantos elementos deseja inserir? ");
    if (scanf("%d", &qtd) != 1) return 1;

    for (i = 0; i < qtd; i++) {
        printf("Digite o valor %d: ", i + 1);
        if (scanf("%d", &valor) == 1) {
            inserir(&lista, valor);
        }
    }

    printf("\nIniciando percurso triplo...\n\n");
    percorrerTresVezes(lista);

    if (lista != NULL) {
        Item *atual = lista;
        Item *proximo_item;
        do {
            proximo_item = atual->proximo;
            free(atual);
            atual = proximo_item;
        } while (atual != lista);
    }

    return 0;
}
