/*
 ============================================================================
 NOME: [Vanessa Coco]
 MATRICULA: [202302001301]
 DISCIPLINA: Estrutura de Dados em C
 DESAFIO WAR - JOGO DE ESTRATEGIA
 FASE 1: Sistema Basico do Jogo War
 ============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_TERRITORIOS 42
#define MAX_JOGADORES 6

typedef struct {
    int id;
    char nome[50];
    int exercitos;
    int jogador_dono;
} Territorio;

typedef struct {
    int id;
    char nome[50];
    int exercitos;
    Territorio* territorios[MAX_TERRITORIOS];
    int qtd_territorios;
} Jogador;

typedef struct NoJogada {
    char descricao[100];
    struct NoJogada* proximo;
} NoJogada;

void inicializarJogo();
void distribuirTerritorios();
void mostrarMapa();
void atacarTerritorio();
void reforcarExercitos();

Territorio territorios[MAX_TERRITORIOS];
Jogador jogadores[MAX_JOGADORES];
int jogador_atual = 0;
int qtd_jogadores = 0;
NoJogada* historico = NULL;

void inicializarJogo() {
    printf("=== INICIALIZANDO JOGO WAR ===\n");

    char* nomes_territorios[] = {
        "Alaska", "Mackenzie", "Groenlandia", "Vancouver", "Ottawa",
        "Labrador", "California", "Texas", "Nova York", "Mexico",
        "Brasil", "Argentina", "Peru", "Venezuela",
        "Islandia", "Inglaterra", "Suecia", "Moscou", "Franca", "Espanha",
        "Italia", "Alemanha", "Polonia", "Egito", "Argelia", "Congo",
        "Africa do Sul", "Madagascar", "Oriente Medio", "India",
        "China", "Mongolia", "Japao", "Siberia", "Aral", "Omsk",
        "Dudinka", "Tchita", "Vietna", "Indonesia", "Nova Guine",
        "Australia Ocidental"
    };

    for (int i = 0; i < MAX_TERRITORIOS; i++) {
        territorios[i].id = i + 1;
        strcpy(territorios[i].nome, nomes_territorios[i]);
        territorios[i].exercitos = 0;
        territorios[i].jogador_dono = -1;
    }
    
    printf("Quantos jogadores? (2-6): ");
    scanf("%d", &qtd_jogadores);
    
    for (int i = 0; i < qtd_jogadores; i++) {
        printf("Nome do jogador %d: ", i + 1);
        scanf("%s", jogadores[i].nome);
        jogadores[i].id = i + 1;
        jogadores[i].exercitos = 30;
        jogadores[i].qtd_territorios = 0;
    }
    
    printf("\nJogo inicializado com %d jogadores!\n", qtd_jogadores);
}

void distribuirTerritorios() {
    printf("\n=== DISTRIBUINDO TERRITORIOS ===\n");
    srand(time(NULL));
    
    for (int i = 0; i < MAX_TERRITORIOS; i++) {
        int jogador = i % qtd_jogadores;
        territorios[i].jogador_dono = jogador;
        territorios[i].exercitos = 1;
        jogadores[jogador].territorios[jogadores[jogador].qtd_territorios] = &territorios[i];
        jogadores[jogador].qtd_territorios++;
        
        printf("%s -> %s\n", territorios[i].nome, jogadores[jogador].nome);
    }
}

void mostrarMapa() {
    printf("\n=== MAPA DO JOGO WAR ===\n");
    for (int i = 0; i < qtd_jogadores; i++) {
        printf("\n%s (%d exercitos):\n", jogadores[i].nome, jogadores[i].exercitos);
        for (int j = 0; j < jogadores[i].qtd_territorios; j++) {
            if (jogadores[i].territorios[j] != NULL) {
                printf("  %s (%d exercitos)\n", 
                       jogadores[i].territorios[j]->nome, 
                       jogadores[i].territorios[j]->exercitos);
            }
        }
    }
}

void atacarTerritorio() {
    printf("\n=== ATAQUE ===\n");
    printf("Seus territorios (%s):\n", jogadores[jogador_atual].nome);
    for (int i = 0; i < jogadores[jogador_atual].qtd_territorios; i++) {
        printf("%d. %s (%d exercitos)\n", 
               i + 1, 
               jogadores[jogador_atual].territorios[i]->nome,
               jogadores[jogador_atual].territorios[i]->exercitos);
    }
    
    int origem, destino;
    printf("\nEscolha territorio de origem (numero): ");
    scanf("%d", &origem);
    origem--;
    
    if (origem < 0 || origem >= jogadores[jogador_atual].qtd_territorios) {
        printf("Territorio invalido!\n");
        return;
    }

    printf("Atacando de %s...\n", jogadores[jogador_atual].territorios[origem]->nome);
    for (int i = 0; i < MAX_TERRITORIOS; i++) 
    {
        if (territorios[i].jogador_dono != jogador_atual && territorios[i].jogador_dono != -1) {
            printf("Atacando %s (dono: %s)\n", 
                   territorios[i].nome, 
                   jogadores[territorios[i].jogador_dono].nome);

            int exercitos_ataque = jogadores[jogador_atual].territorios[origem]->exercitos - 1;
            int exercitos_defesa = territorios[i].exercitos;
            
            if (exercitos_ataque > exercitos_defesa) {
                printf("VITORIA! Conquistou %s!\n", territorios[i].nome);
                territorios[i].jogador_dono = jogador_atual;
                territorios[i].exercitos = exercitos_ataque;
            } else {
                printf("Derrota! Nao conquistou o territorio.\n");
            }
            break;
        }
    }
}

void reforcarExercitos() {
    printf("\n=== REFORCOS ===\n");

    int reforcos = jogadores[jogador_atual].qtd_territorios / 3;
    if (reforcos < 3) reforcos = 3;
    
    printf("%s recebe %d exercitos de reforco!\n", jogadores[jogador_atual].nome, reforcos);
    jogadores[jogador_atual].exercitos += reforcos;

    printf("Distribua seus exercitos:\n");
    for (int i = 0; i < jogadores[jogador_atual].qtd_territorios; i++) {
        printf("%s tem %d exercitos. Adicionar quantos? ", 
               jogadores[jogador_atual].territorios[i]->nome,
               jogadores[jogador_atual].territorios[i]->exercitos);
        int add;
        scanf("%d", &add);
        
        if (add <= jogadores[jogador_atual].exercitos && add >= 0) {
            jogadores[jogador_atual].territorios[i]->exercitos += add;
            jogadores[jogador_atual].exercitos -= add;
        } else {
            printf("Numero invalido!\n");
        }
    }
}

int main() {
    printf("=== JOGO WAR - FASE 1 ===\n");
    
    int opcao;
    
    do {
        printf("\n=== MENU PRINCIPAL ===\n");
        printf("1 - Inicializar Jogo\n");
        printf("2 - Distribuir Territorios\n");
        printf("3 - Mostrar Mapa\n");
        printf("4 - Atacar\n");
        printf("5 - Reforcar Exercitos\n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);
        
        switch(opcao) {
            case 1:
                inicializarJogo();
                break;
            case 2:
                distribuirTerritorios();
                break;
            case 3:
                mostrarMapa();
                break;
            case 4:
                atacarTerritorio();
                break;
            case 5:
                reforcarExercitos();
                break;
            case 0:
                printf("Saindo do jogo...\n");
                break;
            default:
                printf("Opcao invalida!\n");
        }

        jogador_atual = (jogador_atual + 1) % qtd_jogadores;
        
    } while (opcao != 0);
    
    return 0;
}