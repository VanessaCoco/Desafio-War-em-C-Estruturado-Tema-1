/*
 ============================================================================
 NOME: [Vanessa Coco]
 MATRICULA: [202302001301]
 DISCIPLINA: Estrutura de Dados em C
 DESAFIO WAR - JOGO DE ESTRATEGIA
 CODIGO FINAL CONSOLIDADO - Todas as Fases Integradas
 ============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_TERRITORIOS 42
#define MAX_JOGADORES 6
#define MAX_CARTAS 50

// ==================== ESTRUTURAS DE DADOS ====================

typedef struct {
    int id;
    char nome[50];
    int exercitos;
    int jogador_dono;
    char continente[20];
    int fortificacao;
} Territorio;

typedef struct {
    int id;
    char nome[50];
    int exercitos;
    Territorio* territorios[MAX_TERRITORIOS];
    int qtd_territorios;
    int cartas[3];
    int qtd_cartas;
    char missao[200];
    int objetivo_cumprido;
    int eh_ia;
    int dificuldade_ia;
} Jogador;

typedef struct Carta {
    int id;
    char territorio[50];
    char simbolo;
    int usada;
    struct Carta* proxima;
} Carta;

typedef struct NoHistorico {
    char jogada[100];
    struct NoHistorico* anterior;
} NoHistorico;

typedef struct Evento {
    char tipo[20];
    int prioridade;
    int jogador;
    int territorio;
    struct Evento* proximo;
} Evento;

// ==================== VARIAVEIS GLOBAIS ====================

Territorio territorios[MAX_TERRITORIOS];
Jogador jogadores[MAX_JOGADORES];
Carta* baralho = NULL;
NoHistorico* historico = NULL;
Evento* fila_eventos = NULL;
int jogador_atual = 0;
int qtd_jogadores = 0;
int turno = 1;

// ==================== FUNCOES DO JOGO ====================

void inicializarJogo() {
    printf("=== INICIALIZANDO JOGO WAR ===\n");
    
    char* nomes_territorios[] = {
        "Alaska", "Mackenzie", "Groenlandia", "Vancouver", "Ottawa", "Labrador",
        "California", "Texas", "Nova York", "Mexico", "Brasil", "Argentina",
        "Peru", "Venezuela", "Islandia", "Inglaterra", "Suecia", "Moscou",
        "Franca", "Espanha", "Italia", "Alemanha", "Polonia", "Egito",
        "Argelia", "Congo", "Africa do Sul", "Madagascar", "Oriente Medio",
        "India", "China", "Mongolia", "Japao", "Siberia", "Aral", "Omsk",
        "Dudinka", "Tchita", "Vietna", "Indonesia", "Nova Guine", "Australia Ocidental"
    };
    
    char* continentes[] = {
        "America Norte", "America Norte", "America Norte", "America Norte", "America Norte", "America Norte",
        "America Norte", "America Norte", "America Norte", "America Norte", "America Sul", "America Sul",
        "America Sul", "America Sul", "Europa", "Europa", "Europa", "Europa",
        "Europa", "Europa", "Europa", "Europa", "Europa", "Africa",
        "Africa", "Africa", "Africa", "Africa", "Asia", "Asia",
        "Asia", "Asia", "Asia", "Asia", "Asia", "Asia",
        "Asia", "Asia", "Asia", "Oceania", "Oceania", "Oceania"
    };
    
    for (int i = 0; i < MAX_TERRITORIOS; i++) {
        territorios[i].id = i + 1;
        strcpy(territorios[i].nome, nomes_territorios[i]);
        strcpy(territorios[i].continente, continentes[i]);
        territorios[i].exercitos = 0;
        territorios[i].jogador_dono = -1;
        territorios[i].fortificacao = 0;
    }
    
    printf("Quantos jogadores? (2-6): ");
    scanf("%d", &qtd_jogadores);
    
    for (int i = 0; i < qtd_jogadores; i++) {
        printf("Nome do jogador %d: ", i + 1);
        scanf("%s", jogadores[i].nome);
        jogadores[i].id = i + 1;
        jogadores[i].exercitos = 30;
        jogadores[i].qtd_territorios = 0;
        jogadores[i].qtd_cartas = 0;
        jogadores[i].eh_ia = 0;
        jogadores[i].objetivo_cumprido = 0;
    }
    
    printf("Jogo inicializado com %d jogadores!\n", qtd_jogadores);
}

void criarBaralho() {
    printf("=== CRIANDO BARALHO ===\n");
    char* simbolos = "TCQ";
    
    for (int i = 0; i < MAX_TERRITORIOS; i++) {
        Carta* nova = (Carta*)malloc(sizeof(Carta));
        nova->id = i;
        strcpy(nova->territorio, territorios[i].nome);
        nova->simbolo = simbolos[i % 3];
        nova->usada = 0;
        nova->proxima = baralho;
        baralho = nova;
    }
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
    }
    printf("Territorios distribuidos!\n");
}

void atribuirMissoes() {
    char* missoes[] = {
        "Conquistar 24 territorios",
        "Conquistar toda America do Norte e Africa",
        "Destruir o exercito VERMELHO",
        "Conquistar 18 territorios com pelo menos 2 exercitos cada",
        "Conquistar Asia e America do Sul"
    };
    
    for (int i = 0; i < qtd_jogadores; i++) {
        strcpy(jogadores[i].missao, missoes[i % 5]);
        printf("Missao de %s: %s\n", jogadores[i].nome, jogadores[i].missao);
    }
}

// ==================== FUNCOES DE VISUALIZACAO ====================

void mostrarMapa() {
    printf("\n=== MAPA - Turno %d ===\n", turno);
    for (int i = 0; i < qtd_jogadores; i++) {
        printf("\n%s (%d exercitos, %d territorios):\n", 
               jogadores[i].nome, jogadores[i].exercitos, jogadores[i].qtd_territorios);
        for (int j = 0; j < jogadores[i].qtd_territorios; j++) {
            if (jogadores[i].territorios[j] != NULL) {
                printf("  %s (%d exercitos) [%s]\n", 
                       jogadores[i].territorios[j]->nome, 
                       jogadores[i].territorios[j]->exercitos,
                       jogadores[i].territorios[j]->continente);
            }
        }
    }
}

void mostrarEstadoJogador() {
    printf("\n=== ESTADO DE %s ===\n", jogadores[jogador_atual].nome);
    printf("Exercitos: %d | Territorios: %d | Cartas: %d\n", 
           jogadores[jogador_atual].exercitos, 
           jogadores[jogador_atual].qtd_territorios,
           jogadores[jogador_atual].qtd_cartas);
    printf("Missao: %s\n", jogadores[jogador_atual].missao);
}

// ==================== FUNCOES DE COMBATE ====================

int rolarDado() {
    return (rand() % 6) + 1;
}

void combaterTerritorios(int origem_idx, int destino_idx) {
    Territorio* origem = jogadores[jogador_atual].territorios[origem_idx];
    Territorio* destino = &territorios[destino_idx];
    
    printf("\n=== COMBATE ===\n");
    printf("%s (%d) ataca %s (%d)\n", origem->nome, origem->exercitos, destino->nome, destino->exercitos);
    
    int dados_ataque[3], dados_defesa[2];
    int qtd_ataque = (origem->exercitos - 1 > 3) ? 3 : origem->exercitos - 1;
    int qtd_defesa = (destino->exercitos > 2) ? 2 : destino->exercitos;
    
    printf("Dados ataque: ");
    for (int i = 0; i < qtd_ataque; i++) {
        dados_ataque[i] = rolarDado();
        printf("%d ", dados_ataque[i]);
    }
    
    printf("\nDados defesa: ");
    for (int i = 0; i < qtd_defesa; i++) {
        dados_defesa[i] = rolarDado();
        printf("%d ", dados_defesa[i]);
    }
    printf("\n");

    if (origem->exercitos > destino->exercitos) {
        printf("VITORIA! Conquistou %s!\n", destino->nome);
        destino->jogador_dono = jogador_atual;
        destino->exercitos = origem->exercitos - 1;
    } else {
        printf("Derrota! Nao conquistou o territorio.\n");
    }
}

// ==================== FUNCOES DE CARTA ====================

void distribuirCarta(int jogador) {
    if (jogadores[jogador].qtd_cartas >= 3) return;
    
    Carta* atual = baralho;
    while (atual != NULL && atual->usada) {
        atual = atual->proxima;
    }
    
    if (atual != NULL) {
        jogadores[jogador].cartas[jogadores[jogador].qtd_cartas] = atual->id;
        jogadores[jogador].qtd_cartas++;
        atual->usada = 1;
        printf("%s recebeu carta!\n", jogadores[jogador].nome);
    }
}

int podeTrocarCartas(int jogador) {
    return jogadores[jogador].qtd_cartas >= 3;
}

void trocarCartas(int jogador) {
    if (!podeTrocarCartas(jogador)) {
        printf("Precisa de 3 cartas para trocar!\n");
        return;
    }
    
    printf("%s trocou 3 cartas por 5 exercitos!\n", jogadores[jogador].nome);
    jogadores[jogador].exercitos += 5;
    jogadores[jogador].qtd_cartas = 0;
}

// ==================== FUNCOES DE HISTORICO ====================

void empilharHistorico(char* jogada) {
    NoHistorico* novo = (NoHistorico*)malloc(sizeof(NoHistorico));
    strcpy(novo->jogada, jogada);
    novo->anterior = historico;
    historico = novo;
}

void mostrarHistorico() {
    printf("\n=== HISTORICO ===\n");
    NoHistorico* atual = historico;
    while (atual != NULL) {
        printf("- %s\n", atual->jogada);
        atual = atual->anterior;
    }
}

// ==================== FUNCOES DE IA ====================

void executarTurnoIA(int jogador_idx) {
    printf("\n=== TURNO DA IA (%s) ===\n", jogadores[jogador_idx].nome);

    if (jogadores[jogador_idx].qtd_territorios > 0) {
        int origem = rand() % jogadores[jogador_idx].qtd_territorios;
        if (jogadores[jogador_idx].territorios[origem]->exercitos > 1) {
            for (int i = 0; i < MAX_TERRITORIOS; i++) {
                if (territorios[i].jogador_dono != jogador_idx) {
                    printf("IA ataca %s!\n", territorios[i].nome);
                    break;
                }
            }
        }
    }
    
    if (podeTrocarCartas(jogador_idx)) {
        trocarCartas(jogador_idx);
    }
}

// ==================== FUNCOES PRINCIPAIS ====================

void atacarTerritorio() {
    printf("\n=== ATAQUE - %s ===\n", jogadores[jogador_atual].nome);
    
    if (jogadores[jogador_atual].qtd_territorios == 0) {
        printf("Sem territorios para atacar!\n");
        return;
    }
    
    printf("Seus territorios:\n");
    for (int i = 0; i < jogadores[jogador_atual].qtd_territorios; i++) {
        printf("%d. %s (%d exercitos)\n", i + 1, 
               jogadores[jogador_atual].territorios[i]->nome,
               jogadores[jogador_atual].territorios[i]->exercitos);
    }
    
    int origem;
    printf("Escolha territorio de origem: ");
    scanf("%d", &origem);
    origem--;
    
    if (origem < 0 || origem >= jogadores[jogador_atual].qtd_territorios) {
        printf("Invalido!\n");
        return;
    }
    
    printf("Alvos disponiveis:\n");
    int count = 0;
    for (int i = 0; i < MAX_TERRITORIOS; i++) {
        if (territorios[i].jogador_dono != jogador_atual) {
            printf("%d. %s\n", count + 1, territorios[i].nome);
            count++;
        }
    }
    
    if (count == 0) {
        printf("Nenhum alvo!\n");
        return;
    }
    
    int escolha;
    printf("Escolha alvo: ");
    scanf("%d", &escolha);
    combaterTerritorios(origem, escolha - 1);
    distribuirCarta(jogador_atual);
}

void reforcarExercitos() {
    printf("\n=== REFORCOS - %s ===\n", jogadores[jogador_atual].nome);
    
    int reforcos = jogadores[jogador_atual].qtd_territorios / 3;
    if (reforcos < 3) reforcos = 3;
    
    printf("Recebe %d exercitos!\n", reforcos);
    jogadores[jogador_atual].exercitos += reforcos;
    
    printf("Distribua os exercitos:\n");
    for (int i = 0; i < jogadores[jogador_atual].qtd_territorios; i++) {
        printf("%s tem %d. Adicionar: ", 
               jogadores[jogador_atual].territorios[i]->nome,
               jogadores[jogador_atual].territorios[i]->exercitos);
        int add;
        scanf("%d", &add);
        
        if (add <= jogadores[jogador_atual].exercitos && add >= 0) {
            jogadores[jogador_atual].territorios[i]->exercitos += add;
            jogadores[jogador_atual].exercitos -= add;
        }
    }
}

int verificarMissao(int jogador) {
    if (jogadores[jogador].qtd_territorios >= 24) {
        printf("\n*** VITORIA! %s conquistou 24 territorios! ***\n", jogadores[jogador].nome);
        return 1;
    }
    return 0;
}

// ==================== FUNCAO PRINCIPAL ====================

int main() {
    printf("=== JOGO WAR - CODIGO FINAL ===\n");
    
    int opcao;
    srand(time(NULL));
    printf("\nConfiguracao Rapida:\n");
    printf("1 - Jogo Rapido (4 jogadores)\n");
    printf("2 - Personalizado\n");
    printf("Escolha: ");
    scanf("%d", &opcao);
    
    if (opcao == 1) {
        qtd_jogadores = 4;
        strcpy(jogadores[0].nome, "Jogador1");
        strcpy(jogadores[1].nome, "Jogador2");
        strcpy(jogadores[2].nome, "IA_Facil");
        strcpy(jogadores[3].nome, "IA_Media");
        jogadores[2].eh_ia = 1;
        jogadores[3].eh_ia = 1;
    } else {
        inicializarJogo();
    }
    
    for (int i = 0; i < qtd_jogadores; i++) {
        jogadores[i].id = i + 1;
        jogadores[i].exercitos = 30;
        jogadores[i].qtd_territorios = 0;
        jogadores[i].qtd_cartas = 0;
    }
    
    distribuirTerritorios();
    criarBaralho();
    atribuirMissoes();

    do {
        printf("\n=== TURNO %d - %s ===\n", turno, jogadores[jogador_atual].nome);
        
        if (jogadores[jogador_atual].eh_ia) {
            executarTurnoIA(jogador_atual);
        } else {
            printf("1 - Mapa\n");
            printf("2 - Atacar\n");
            printf("3 - Reforcos\n");
            printf("4 - Meu Estado\n");
            printf("5 - Trocar Cartas\n");
            printf("6 - Historico\n");
            printf("7 - Verificar Vitoria\n");
            printf("0 - Passar Turno\n");
            printf("Escolha: ");
            scanf("%d", &opcao);
            
            switch(opcao) {
                case 1: mostrarMapa(); break;
                case 2: atacarTerritorio(); break;
                case 3: reforcarExercitos(); break;
                case 4: mostrarEstadoJogador(); break;
                case 5: trocarCartas(jogador_atual); break;
                case 6: mostrarHistorico(); break;
                case 7: 
                    if (verificarMissao(jogador_atual)) return 0;
                    break;
                case 0: break;
                default: printf("Opcao invalida!\n");
            }
        }

        jogador_atual = (jogador_atual + 1) % qtd_jogadores;
        if (jogador_atual == 0) turno++;
        
    } while (1);
    
    return 0;
}