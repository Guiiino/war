#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef struct {
    char nome[30];
    char cor[20];
    int tropas;
    int dono; // 1 = jogador, 0 = inimigo
} Territorio;

typedef struct {
    char descricao[100];
    int concluida;
} Missao;

// Função de ataque simples
void atacar(Territorio *atacante, Territorio *defensor) {
    if (atacante->tropas < 2) {
        printf("%s nao tem tropas suficientes!\n", atacante->nome);
        return;
    }

    int dadoA = rand() % 6 + 1;
    int dadoD = rand() % 6 + 1;

    printf("\n%s atacou %s!\n", atacante->nome, defensor->nome);
    printf("Dado atacante: %d | Dado defensor: %d\n", dadoA, dadoD);

    if (dadoA > dadoD) {
        defensor->tropas--;
        printf("Ataque bem-sucedido! %s perdeu 1 tropa.\n", defensor->nome);
        if (defensor->tropas <= 0) {
            printf("%s conquistou %s!\n", atacante->nome, defensor->nome);
            defensor->dono = atacante->dono;
            defensor->tropas = 1;
            atacante->tropas--;
        }
    } else {
        atacante->tropas--;
        printf("Ataque falhou! %s perdeu 1 tropa.\n", atacante->nome);
    }
}

// Verifica se a missão foi concluída
void verificarMissao(Missao *m, Territorio *territorios) {
    if (territorios[1].dono == 1) {
        m->concluida = 1;
        printf("\nMissao concluida: %s\n", m->descricao);
    } else {
        printf("\nMissao ainda nao concluida.\n");
    }
}

int main() {
    srand(time(NULL));

    // Aloca dinamicamente dois territórios
    int n = 2;
    Territorio *territorios = malloc(n * sizeof(Territorio));
    if (!territorios) {
        printf("Erro ao alocar memoria.\n");
        return 1;
    }

    // Cadastro inicial
    strcpy(territorios[0].nome, "Brasil");
    strcpy(territorios[0].cor, "Verde");
    territorios[0].tropas = 3;
    territorios[0].dono = 1;

    strcpy(territorios[1].nome, "Argentina");
    strcpy(territorios[1].cor, "Azul");
    territorios[1].tropas = 2;
    territorios[1].dono = 0;

    // Aloca missão
    Missao *missao = malloc(sizeof(Missao));
    strcpy(missao->descricao, "Conquistar a Argentina");
    missao->concluida = 0;

    int opc;
    do {
        printf("\n=== Menu War Simplificado ===\n");
        printf("1 - Atacar\n");
        printf("2 - Verificar Missao\n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opc);

        switch (opc) {
            case 1:
                atacar(&territorios[0], &territorios[1]);
                break;
            case 2:
                verificarMissao(missao, territorios);
                break;
            case 0:
                printf("Encerrando o jogo...\n");
                break;
            default:
                printf("Opcao invalida.\n");
        }

        printf("\nTropas -> %s: %d | %s: %d\n",
               territorios[0].nome, territorios[0].tropas,
               territorios[1].nome, territorios[1].tropas);

    } while (opc != 0);

    // Libera memória
    free(missao);
    free(territorios);

    printf("Memoria liberada. Fim de jogo.\n");
    return 0;
}