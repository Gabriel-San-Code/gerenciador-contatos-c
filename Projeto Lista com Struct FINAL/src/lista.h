#ifndef LISTA_H
#define LISTA_H

#include "contato.h"

typedef struct nodo {
    Contato dados;
    struct nodo *ant;
    struct nodo *prox;
} Nodo;

typedef struct lista {
    Nodo *primeiro;
    Nodo *ultimo;
    int tamanho;
} Lista;

Lista* criarLista();
int listaVazia(const Lista *lista);
int inserirOrdenado(Lista *lista, Contato novoC);
int removerPorNomeCpf(Lista *lista, const char *nome, const char *cpf);
void listarContatos(const Lista *lista);
void liberarLista(Lista *lista);
void buscarPorNome(const Lista *lista, const char *nome);

#endif
