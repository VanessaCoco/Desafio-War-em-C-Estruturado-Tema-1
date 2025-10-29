/*
 ============================================================================
 NOME: [Vanessa Coco]
 MATRICULA: [202302001301]
 DISCIPLINA: Estrutura de Dados em C
 DESAFIO WAR - JOGO DE ESTRATEGIA
 FASE 2: Mecanicas Avancadas do War
 ============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_TERRITORIOS 42
#define MAX_JOGADORES 6
#define MAX_CARTAS 50

typedef struct {
    int id;
    char nome[50];
    int exercitos;
    int jogador_dono;
    char continente[20];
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

Territorio territorios[MAX_TERRITORIOS];
Jogador jogadores[MAX_JOGADORES];
Carta* baralho = NULL;
NoHistorico* historico = NULL;
int jogador_atual = 0;
int qtd_jogadores = 0;
int turno = 1;
void criarBaralho();
void distribuirCarta(int jogador);
int podeTrocarCartas(int jogador);
void trocarCartas(int jogador);
void atribuirMissoes();
int verificarMissao(int jogador);
int rolarDado();
void combaterTerritorios(int origem_idx, int destino_idx);
void empilharHistorico(char* jogada);
void desempilharHistorico();
void inicializarJogo();
void distribuirTerritorios();
void mostrarMapa();
void atacarTerritorio();
void reforcarExercitos();
void mostrarEstadoJogador();

void criarBaralho() {
    printf("=== CRIANDO BARALHO DE CARTAS ===\n");
    
    char* simbolos = "TCQ";
    int carta_id = 0;
    
    for (int i = 0; i < MAX_TERRITORIOS; i++) {
        Carta* nova = (Carta*)malloc(sizeof(Carta));
        nova->id = carta_id++;
        strcpy(nova->territorio, territorios[i].nome);
        nova->simbolo = simbolos[i % 3];
        nova->usada = 0;
        nova->proxima = baralho;
        baralho = nova;
        
        printf("Carta: %s [%c]\n", nova->territorio, nova->simbolo);
    }
}

void distribuirCarta(int jogador) {
    if (jogadores[jogador].qtd_cartas >= 3) {
        printf("%s ja tem 3 cartas! Precisa trocar.\n", jogadores[jogador].nome);
        return;
    }

    Carta* atual = baralho;
    while (atual != NULL && atual->usada) {
        atual = atual->proxima;
    }
    
    if (atual != NULL) {
        jogadores[jogador].cartas[jogadores[jogador].qtd_cartas] = atual->id;
        jogadores[jogador].qtd_cartas++;
        atual->usada = 1;
        printf("%s recebeu carta: %s [%c]\n", 
               jogadores[jogador].nome, atual->territorio, atual->simbolo);
    }
}

int podeTrocarCartas(int jogador) {
    if (jogadores[jogador].qtd_cartas < 3) return 0;
    
    int cartas[3];
    for (int i = 0; i < 3; i++) {
        Carta* c = baralho;
        while (c != NULL && c->id != jogadores[jogador].cartas[i]) {
            c = c->proxima;
        }
        if (c) cartas[i] = c->simbolo;
    }

    int iguais = (cartas[0] == cartas[1] && cartas[1] == cartas[2]);
    int diferentes = (cartas[0] != cartas[1] && cartas[1] != cartas[2] && cartas[0] != cartas[2]);
    
    return iguais || diferentes;
}

void trocarCartas(int jogador) {
    if (!podeTrocarCartas(jogador)) {
        printf("Nao pode trocar cartas! Precisa de 3 iguais ou todas diferentes.\n");
        return;
    }
    
    printf("%s trocou 3 cartas por 5 exercitos!\n", jogadores[jogador].nome);
    jogadores[jogador].exercitos += 5;

    for (int i = 0; i < 3; i++) {
        Carta* c = baralho;
        while (c != NULL && c->id != jogadores[jogador].cartas[i]) {
            c = c->proxima;
        }
        if (c) c->usada = 0;
    }
    
    jogadores[jogador].qtd_cartas = 0;
    empilharHistorico("Troca de cartas por 5 exercitos");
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
        jogadores[i].objetivo_cumprido = 0;
        printf("Missao de %s: %s\n", jogadores[i].nome, jogadores[i].missao);
    }
}

int verificarMissao(int jogador) {

    if (jogadores[jogador].qtd_territorios >= 24) {
        printf("%s cumpriu a missao: Conquistar 24 territorios!\n", jogadores[jogador].nome);
        return 1;
    }

    return 0;
}

int rolarDado() {
    return (rand() % 6) + 1;
}

void combaterTerritorios(int origem_idx, int destino_idx) {
    Territorio* origem = jogadores[jogador_atual].territorios[origem_idx];
    Territorio* destino = &territorios[destino_idx];
    
    printf("\n=== COMBATE ===\n");
    printf("%s (%d exercitos) ataca %s (%d exercitos)\n",
           origem->nome, origem->exercitos,
           destino->nome, destino->exercitos);
    
    int dados_ataque[3], dados_defesa[2];
    int qtd_ataque = (origem->exercitos - 1 > 3) ? 3 : origem->exercitos - 1;
    int qtd_defesa = (destino->exercitos > 2) ? 2 : destino->exercitos;

    printf("Dados de ataque: ");
    for (int i = 0; i < qtd_ataque; i++) {
        dados_ataque[i] = rolarDado();
        printf("%d ", dados_ataque[i]);
    }
    
    printf("\nDados de defesa: ");
    for (int i = 0; i < qtd_defesa; i++) {
        dados_defesa[i] = rolarDado();
        printf("%d ", dados_defesa[i]);
    }
    printf("\n");
    for (int i = 0; i < qtd_ataque - 1; i++) {
        for (int j = i + 1; j < qtd_ataque; j++) {
            if (dados_ataque[i] < dados_ataque[j]) {
                int temp = dados_ataque[i];
                dados_ataque[i] = dados_ataque[j];
                dados_ataque[j] = temp;
            }
        }
    }
    
    for (int i = 0; i < qtd_defesa - 1; i++) {
        for (int j = i + 1; j < qtd_defesa; j++) {
            if (dados_defesa[i] < dados_defesa[j]) {
                int temp = dados_defesa[i];
                dados_defesa[i] = dados_defesa[j];
                dados_defesa[j] = temp;
            }
        }
    }

    int comparacoes = (qtd_ataque < qtd_defesa) ? qtd_ataque : qtd_defesa;
    int perdas_ataque = 0, perdas_defesa = 0;
    
    for (int i = 0; i < comparacoes; i++) {
        if (dados_ataque[i] > dados_defesa[i]) {
            perdas_defesa++;
        } else {
            perdas_ataque++;
        }
    }
    
    printf("Resultado: Ataque perde %d, Defesa perde %d\n", perdas_ataque, perdas_defesa);

    origem->exercitos -= perdas_ataque;
    destino->exercitos -= perdas_defesa;

    if (destino->exercitos <= 0)
     {
        printf("VITORIA! %s conquistou %s!\n", jogadores[jogador_atual].nome, destino->nome);
        int antigo_dono = destino->jogador_dono;
        destino->jogador_dono = jogador_atual;
        destino->exercitos = origem->exercitos - 1;
        jogadores[jogador_atual].territorios[jogadores[jogador_atual].qtd_territorios++] = destino;

        for (int i = 0; i < jogadores[antigo_dono].qtd_territorios; i++) {
            if (jogadores[antigo_dono].territorios[i] == destino) {
                jogadores[antigo_dono].territorios[i] = NULL;
                for (int j = i; j < jogadores[antigo_dono].qtd_territorios - 1; j++) {
                    jogadores[antigo_dono].territorios[j] = jogadores[antigo_dono].territorios[j + 1];
                }
                jogadores[antigo_dono].qtd_territorios--;
                break;
            }
        }
        distribuirCarta(jogador_atual);
        
        char buffer[100];
        sprintf(buffer, "Conquista: %s -> %s", origem->nome, destino->nome);
        empilharHistorico(buffer);
    }
}

void empilharHistorico(char* jogada) {
    NoHistorico* novo = (NoHistorico*)malloc(sizeof(NoHistorico));
    strcpy(novo->jogada, jogada);
    novo->anterior = historico;
    historico = novo;
}

void desempilharHistorico() {
    if (historico == NULL) {
        printf("Historico vazio!\n");
        return;
    }
    
    NoHistorico* temp = historico;
    historico = historico->anterior;
    printf("Removido do historico: %s\n", temp->jogada);
    free(temp);
}

void mostrarEstadoJogador() {
    printf("\n=== ESTADO DE %s ===\n", jogadores[jogador_atual].nome);
    printf("Exercitos disponiveis: %d\n", jogadores[jogador_atual].exercitos);
    printf("Territorios: %d\n", jogadores[jogador_atual].qtd_territorios);
    printf("Cartas: %d", jogadores[jogador_atual].qtd_cartas);
    
    if (jogadores[jogador_atual].qtd_cartas > 0) {
        printf(" (");
        for (int i = 0; i < jogadores[jogador_atual].qtd_cartas; i++) {
            Carta* c = baralho;
            while (c != NULL && c->id != jogadores[jogador_atual].cartas[i]) {
                c = c->proxima;
            }
            if (c) printf("[%c] ", c->simbolo);
        }
        printf(")");
    }
    printf("\n");
    
    if (podeTrocarCartas(jogador_atual)) {
        printf("PODE TROCAR CARTAS!\n");
    }
    
    printf("Missao: %s\n", jogadores[jogador_atual].missao);
}

void inicializarJogo() {
    printf("=== INICIALIZANDO JOGO WAR FASE 2 ===\n");
    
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
    }
    
    criarBaralho();
    atribuirMissoes();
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
    printf("\n=== MAPA DO JOGO WAR - Turno %d ===\n", turno);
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

void atacarTerritorio() {
    printf("\n=== ATAQUE - %s ===\n", jogadores[jogador_atual].nome);
    
    if (jogadores[jogador_atual].qtd_territorios == 0) {
        printf("Voce nao tem territorios para atacar!\n");
        return;
    }
    
    printf("Seus territorios:\n");
    for (int i = 0; i < jogadores[jogador_atual].qtd_territorios; i++) {
        printf("%d. %s (%d exercitos)\n", 
               i + 1, 
               jogadores[jogador_atual].territorios[i]->nome,
               jogadores[jogador_atual].territorios[i]->exercitos);
    }
    
    int origem;
    printf("\nEscolha territorio de origem (numero): ");
    scanf("%d", &origem);
    origem--;
    
    if (origem < 0 || origem >= jogadores[jogador_atual].qtd_territorios) {
        printf("Territorio invalido!\n");
        return;
    }
    
    if (jogadores[jogador_atual].territorios[origem]->exercitos < 2) {
        printf("Territorio precisa de pelo menos 2 exercitos para atacar!\n");
        return;
    }
    
    printf("Territorios disponiveis para ataque:\n");
    int count = 0;
    int alvos[MAX_TERRITORIOS];
    
    for (int i = 0; i < MAX_TERRITORIOS; i++) {
        if (territorios[i].jogador_dono != jogador_atual && territorios[i].jogador_dono != -1) {
            printf("%d. %s (dono: %s, exercitos: %d)\n", 
                   count + 1, territorios[i].nome, 
                   jogadores[territorios[i].jogador_dono].nome,
                   territorios[i].exercitos);
            alvos[count] = i;
            count++;
        }
    }
    
    if (count == 0) {
        printf("Nenhum territorio disponivel para ataque!\n");
        return;
    }
    
    int escolha;
    printf("Escolha territorio para atacar (numero): ");
    scanf("%d", &escolha);
    escolha--;
    
    if (escolha < 0 || escolha >= count) {
        printf("Escolha invalida!\n");
        return;
    }
    
    combaterTerritorios(origem, alvos[escolha]);
}

void reforcarExercitos() {
    printf("\n=== REFORCOS - %s ===\n", jogadores[jogador_atual].nome);

    int reforcos = jogadores[jogador_atual].qtd_territorios / 3;
    if (reforcos < 3) reforcos = 3;

    int america_norte = 0, europa = 0, asia = 0, america_sul = 0, africa = 0, oceania = 0;
    
    for (int i = 0; i < jogadores[jogador_atual].qtd_territorios; i++) {
        if (strcmp(jogadores[jogador_atual].territorios[i]->continente, "America Norte") == 0) america_norte++;
        else if (strcmp(jogadores[jogador_atual].territorios[i]->continente, "Europa") == 0) europa++;
        else if (strcmp(jogadores[jogador_atual].territorios[i]->continente, "Asia") == 0) asia++;
        else if (strcmp(jogadores[jogador_atual].territorios[i]->continente, "America Sul") == 0) america_sul++;
        else if (strcmp(jogadores[jogador_atual].territorios[i]->continente, "Africa") == 0) africa++;
        else if (strcmp(jogadores[jogador_atual].territorios[i]->continente, "Oceania") == 0) oceania++;
    }
    
    if (america_norte >= 6) { printf("Bonus America Norte: +5 exercitos\n"); reforcos += 5; }
    if (europa >= 6) { printf("Bonus Europa: +5 exercitos\n"); reforcos += 5; }
    if (asia >= 10) { printf("Bonus Asia: +7 exercitos\n"); reforcos += 7; }
    if (america_sul >= 3) { printf("Bonus America Sul: +2 exercitos\n"); reforcos += 2; }
    if (africa >= 5) { printf("Bonus Africa: +3 exercitos\n"); reforcos += 3; }
    if (oceania >= 3) { printf("Bonus Oceania: +2 exercitos\n"); reforcos += 2; }
    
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
    printf("=== JOGO WAR - FASE 2 (Mecanicas Avancadas) ===\n");
    
    int opcao;
    srand(time(NULL));
    
    do {
        printf("\n=== TURNO %d - %s ===\n", turno, jogadores[jogador_atual].nome);
        printf("1 - Mostrar Mapa\n");
        printf("2 - Atacar\n");
        printf("3 - Reforcar Exercitos\n");
        printf("4 - Mostrar Meu Estado\n");
        printf("5 - Trocar Cartas\n");
        printf("6 - Ver Historico\n");
        printf("7 - Verificar Missao\n");
        printf("0 - Passar Turno\n");
        printf("Escolha: ");
        scanf("%d", &opcao);
        
        switch(opcao) {
            case 1:
                mostrarMapa();
                break;
            case 2:
                atacarTerritorio();
                break;
            case 3:
                reforcarExercitos();
                break;
            case 4:
                mostrarEstadoJogador();
                break;
            case 5:
                trocarCartas(jogador_atual);
                break;
            case 6:
                printf("\n=== HISTORICO ===\n");
                NoHistorico* atual = historico;
                while (atual != NULL) {
                    printf("- %s\n", atual->jogada);
                    atual = atual->anterior;
                }
                break;
            case 7:
                if (verificarMissao(jogador_atual)) {
                    printf("VITORIA! %s venceu o jogo!\n", jogadores[jogador_atual].nome);
                    return 0;
                }
                break;
            case 0:
                printf("Passando turno...\n");
                jogador_atual = (jogador_atual + 1) % qtd_jogadores;
                if (jogador_atual == 0) turno++;
                break;
            default:
                printf("Opcao invalida!\n");
        }
        
    } while (opcao != 0 || 1);
    
    return 0;
}