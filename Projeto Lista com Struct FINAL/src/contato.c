#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "contato.h"

static void lerLinha(char *destino, int tamanho) {
    if (fgets(destino, tamanho, stdin) != NULL) {
        destino[strcspn(destino, "\n")] = '\0';// strcspn percorre a string a procura do '\n'.
    }                                          // conta quantos caracteres até o limitador e devolve dentro do index de destino
}                                              // por final troca o '\n' por '\0' preservando a string para as structs e/ou comparações

void lerContato(Contato *c) {
    printf("Nome completo: ");
    lerLinha(c->nome, sizeof(c->nome)); // sizeof pega o tamanho do campo nome dentro da struct

    printf("E-mail: ");
    lerLinha(c->email, sizeof(c->email));

    printf("Telefone: ");
    lerLinha(c->telefone, sizeof(c->telefone));

    printf("CPF: ");
    lerLinha(c->cpf, sizeof(c->cpf));
}

void exibirContato(const Contato *c) {
    printf("Nome: %s | E-mail: %s | Tel: %s | CPF: %s\n",
            c->nome, c->email, c->telefone, c->cpf);
}

int compararNomes(const char *a, const char *b) {
    while (*a != '\0' && *b != '\0') {
        char ca = tolower(*a); // transforma os caracteres em lowercase
        char cb = tolower(*b); 

        if(ca<cb) return -1; // -1 caso ca (caracter presente no *a) seja menor que cb (caracter presente no *b). Ex.: ca = 'a', cb = 'b'; 'a' numericamente vem antes de 'b'.
        if(ca>cb) return 1; // 1 caso contrário do descrito acima

        a++; // incrementa ambos caso sejam iguais.
        b++;
    }

    if(*a == '\0' & *b == '\0') return 0; // Se string possuir exatamente os mesmos caracteres, retorna 0
    return (*a == '\0') ? -1 : 1; // caso uma das strings terminou antes da outra, vai estar primeiro
}
