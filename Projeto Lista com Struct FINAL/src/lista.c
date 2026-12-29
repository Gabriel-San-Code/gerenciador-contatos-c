#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "lista.h"

Lista* criarLista(void) {
    Lista *header = (Lista *)malloc(sizeof(Lista)); // alocado dinamicamente para o guardar a lista
    if(header == NULL) { return NULL; } // retorna null caso ocorra erro

    header->primeiro = NULL;
    header->ultimo = NULL;
    header->tamanho = 0;
    return header; // retorna a lista criada
}


int listaVazia(const Lista *lista) {
    if(lista == NULL) { return 1; }
    return (lista->primeiro == NULL && lista->ultimo == NULL);
}

int inserirOrdenado(Lista *lista, Contato novoC) {
    if(lista == NULL) { return 0; } // verifica lista não criada

    Nodo *novoNodo = (Nodo *)malloc(sizeof(Nodo)); // aloca espaco para o novo item
    if(novoNodo == NULL) { return 0; }

    novoNodo->dados = novoC;
    novoNodo->ant = NULL; // anterior e proximos como NULL
    novoNodo->prox = NULL; // pois o item novo não tem posição inicial definida

    // Verificações
    // lista vazia
    if (listaVazia(lista)) {
        lista->primeiro = novoNodo;
        lista->ultimo = novoNodo;
        lista->tamanho = 1;
        return 1;
    }

    // inserir antes do primeiro
    if(compararNomes(novoNodo->dados.nome, lista->primeiro->dados.nome) < 0) {
        novoNodo->prox = lista->primeiro; // primeiro item da lista vira o proximo do novo item
        lista->primeiro->ant = novoNodo; // anterior do primeiro item vira o novo item
        lista->primeiro = novoNodo; // novo item se torno o primeiro da lista
        lista->tamanho++; // incrementa tamanho da lista
        return 1;
    }

    // inserir no meio
    Nodo *atual = lista->primeiro->prox; // item atual no inicio é o primeiro da lista
    while(atual != NULL && 
    compararNomes(novoNodo->dados.nome, atual->dados.nome) >= 0) { // verificar os char de cada nome; caracter do item novo vem antes do caracter item atual ou são iguais.
        atual = atual->prox; // atual se move para o proximo nodo até condição se tornar falsa.
    }

    if(atual != NULL) {
        novoNodo->prox = atual; // move o item atual para trás do novo
        novoNodo->ant = atual->ant; // anterior do novo se torna o anterior do atual
        atual->ant->prox = novoNodo; // o proximo do anterior do atual se torna o novo
        atual->ant = novoNodo; // anterior do atual se torna o novo
        lista->tamanho++;
        return 1;
    }

    // inserir no fim
    novoNodo->ant = lista->ultimo; // anterior do novo se torna o ultimo
    lista->ultimo->prox = novoNodo; // proximo do ultimo vira o novo
    lista->ultimo = novoNodo; // ultimo se torna o novo
    lista->tamanho++;
    return 1;
}

int removerPorNomeCpf(Lista *lista, const char *nome, const char *cpf){
    if(lista == NULL || listaVazia(lista)) {
        return 0;
    }
    
    Nodo *atual = lista->primeiro;
    int filtrarCpf = (cpf != NULL && cpf[0] != '\0');
    
    while(atual != NULL) {
        int nomeBate = (compararNomes(atual->dados.nome, nome) == 0);
        int cpfBate = (!filtrarCpf || strcmp(atual->dados.cpf, cpf) == 0);
        
        if(nomeBate && cpfBate) {
            if(atual == lista->primeiro && atual == lista->ultimo) { // Unico elemento da lista
                lista->primeiro = NULL;
                lista->ultimo = NULL;
            } else if(atual == lista->primeiro) { // Primeiro elemento
                lista->primeiro = atual->prox;
                lista->primeiro->ant = NULL;
            } else if(atual == lista->ultimo) { // Ultimo da lista
                lista->ultimo = atual->ant;
                lista->ultimo->prox = NULL;
            } else {                            // Por eliminação, neste caso seria o elemento do meio
                atual->ant->prox = atual->prox;
                atual->prox->ant = atual->ant;
            }
            
            free(atual);
            lista->tamanho--;
            return 1;
        }
        
        atual = atual->prox; // Se move sobre os contatos da lista
    }
}

void buscarPorNome(const Lista *lista, const char *nome) {
    if(lista == NULL || listaVazia(lista)) {
        printf("\nLista vazia. Nenhum contato para buscar.\n");
        return;
    }
    
    Nodo *atual = lista->primeiro;
    int encontrados = 0;
    int pos = 1;
    
    printf("\n----- Resultados da busca por \"%s\" -----\n", nome);
    while(atual != NULL) {
        if(compararNomes(atual->dados.nome, nome) == 0) {
            printf("[%d} ", pos);
            exibirContato(&atual->dados);
            encontrados++;
        }
        atual = atual->prox;
        pos++;
    }
    
    if(encontrados == 0) {
        printf("Nenhum contato encontrado com este nome.\n");
    } else {
        printf("Total encontrado(s): %d\n", encontrados);
    }
}

void listarContatos(const Lista *lista) {
    if(listaVazia(lista)) {
        printf("Lista vazia.");
        return;
    }

    printf("\n------- Contatos (%d) -------\n", lista->tamanho);
    Nodo *atual = lista->primeiro;
    int index = 1;
    while(atual != NULL) {
        printf("[%d] ", index++);
        exibirContato(&atual->dados);
        printf("[Nodo: %p | Ant: %p | Prox: %p]\n",
               (void *)atual, (void *)atual->ant, (void *)atual->prox); // Casting para void para evitar erro no printf
        atual = atual->prox;
    }
}

void liberarLista(Lista *lista) {
    if(lista == NULL) { return; }

    Nodo *atual = lista->primeiro;
    while(atual != NULL) {
        Nodo *prox = atual->prox; // endereço do proximo do atual
        free(atual);
        atual = prox; // se move pelos nodos
    }
    free(lista);
}