#include <stdio.h>
#include <string.h>
#include "lista.h"


static void limparBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
    }
}

static void lerLinhaMenu(char *destino, int tamanho) {
    if (fgets(destino, tamanho, stdin) != NULL) {
        destino[strcspn(destino, "\n")] = '\0';
    }
}

static void exibirMenu(void) {
    printf("\n------ GERENCIADOR DE CONTATOS ------\n");
    printf("1. Inserir contato\n");
    printf("2. Remover contato por nome completo\n");
    printf("3. Buscar contato por nome completo\n");
    printf("4. Listar contatos e ponteiros\n");
    printf("5. Exibir tamanho da lista\n");
    printf("6. Verificar se a lista esta vazia\n");
    printf("0. Sair\n");
    printf("Opcao: ");
}

int main(void) {
    Lista *lista = criarLista();
    if (lista == NULL) {
        printf("Erro ao alocar memoria para a lista.\n");
        return 1;
    }

    int opcao = -1;
    
    do {
        exibirMenu();
        if (scanf("%d", &opcao) != 1) {
            printf("Entrada invalida.\n");
            limparBuffer();
            opcao = -1;
            continue;
        }
        limparBuffer();

        switch (opcao) {
            case 1: {
                Contato c;
                lerContato(&c);
                if (inserirOrdenado(lista, c)) {
                    printf("Contato inserido com sucesso.\n");
                } else {
                    printf("Falha ao inserir contato.\n");
                }
                break;
            }
            case 2: {
                char nome[150];
                char cpf[15];
                printf("Nome completo do contato a remover: ");
                lerLinhaMenu(nome, sizeof(nome));
                printf("CPF para desempate (ou ENTER para remover o primeiro contato com o nome): ");
                lerLinhaMenu(cpf, sizeof(cpf));
                
                if(removerPorNomeCpf(lista, nome, cpf)) {
                    printf("Contato removido com sucesso!\n");
                } else {
                    printf("Contato não encontrado ou lista vazia.\n");
                }
                break;
            }
            case 3: {
                char nome[150];
                printf("Nome completo para a busca: ");
                lerLinhaMenu(nome, sizeof(nome));
                buscarPorNome(lista, nome);
                break;
            }
            case 4: {
                listarContatos(lista);
                break;
            }
            case 5: {
                printf("Tamanho atual da lista de contatos: %d\n", lista->tamanho);
                break;
            }
            case 6: {
                printf("A lista %s vazia.\n", listaVazia(lista) ? "esta" : "nao esta");
                break;
            }
            case 0:
                printf("Encerrando e liberando memoria...\n");
                break;
            default:
                printf("Opcao invalida.\n");
                break;
        }
    } while (opcao != 0);

    liberarLista(lista);
    return 0;
}