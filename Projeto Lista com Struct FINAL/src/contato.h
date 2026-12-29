#ifndef CONTATO_H
#define CONTATO_H

typedef struct contato {
	char nome[100]; // nome completo
	char email[80];
	char telefone[20];
	char cpf[15];
} Contato;

void lerContato(Contato *c);
void exibirContato(const Contato *c);
int compararNomes(const char *a, const char *b);

#endif