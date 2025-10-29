#include <stdio.h>
#include <string.h>

#define MAX_ITENS 10

// Estrutura para guardar os dados de cada item
struct Item {
    char nome[30];
    char tipo[20];
    int quantidade;
};

int main() {
    struct Item mochila[MAX_ITENS];
    int total = 0;
    int opcao;

    do {
        printf("\n=== Mochila do Jogador ===\n");
        printf("1 - Adicionar item\n");
        printf("2 - Remover item\n");
        printf("3 - Listar itens\n");
        printf("4 - Buscar item\n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);
        getchar(); // limpar o buffer do teclado

        if (opcao == 1) {
            if (total < MAX_ITENS) {
                printf("Nome do item: ");
                fgets(mochila[total].nome, 30, stdin);
                mochila[total].nome[strcspn(mochila[total].nome, "\n")] = '\0'; // tira o \n

                printf("Tipo (arma, municao, cura...): ");
                fgets(mochila[total].tipo, 20, stdin);
                mochila[total].tipo[strcspn(mochila[total].tipo, "\n")] = '\0';

                printf("Quantidade: ");
                scanf("%d", &mochila[total].quantidade);

                total++;
                printf("Item adicionado com sucesso!\n");
            } else {
                printf("Mochila cheia!\n");
            }

        } else if (opcao == 2) {
            char nome[30];
            int encontrado = 0;

            printf("Digite o nome do item a remover: ");
            fgets(nome, 30, stdin);
            nome[strcspn(nome, "\n")] = '\0';

            for (int i = 0; i < total; i++) {
                if (strcmp(mochila[i].nome, nome) == 0) {
                    for (int j = i; j < total - 1; j++) {
                        mochila[j] = mochila[j + 1];
                    }
                    total--;
                    encontrado = 1;
                    printf("Item removido!\n");
                    break;
                }
            }
            if (!encontrado)
                printf("Item nao encontrado.\n");

        } else if (opcao == 3) {
            if (total == 0) {
                printf("A mochila esta vazia.\n");
            } else {
                printf("\n=== Itens na Mochila ===\n");
                for (int i = 0; i < total; i++) {
                    printf("%d. %s (%s) - %d unidade(s)\n", i + 1,
                           mochila[i].nome, mochila[i].tipo, mochila[i].quantidade);
                }
            }

        } else if (opcao == 4) {
            char nome[30];
            int achou = 0;

            printf("Digite o nome do item a buscar: ");
            fgets(nome, 30, stdin);
            nome[strcspn(nome, "\n")] = '\0';

            for (int i = 0; i < total; i++) {
                if (strcmp(mochila[i].nome, nome) == 0) {
                    printf("Item encontrado: %s (%s) - %d unidade(s)\n",
                           mochila[i].nome, mochila[i].tipo, mochila[i].quantidade);
                    achou = 1;
                    break;
                }
            }

            if (!achou)
                printf("Item nao encontrado.\n");
        }

    } while (opcao != 0);

    printf("Saindo do jogo...\n");
    return 0;
}