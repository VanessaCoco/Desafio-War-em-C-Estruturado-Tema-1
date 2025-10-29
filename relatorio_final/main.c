/*
 ============================================================================
 ARQUIVO PRINCIPAL - JOGO WAR
 Ponto de entrada simplificado para compilacao
 Desenvolvido por: Vanessa Coco
 Matricula: 202302001301
 Disciplina: Estrutura de Dados em C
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

// ==================== VARIAVEIS GLOBAIS ====================

Territorio territorios[MAX_TERRITORIOS];
Jogador jogadores[MAX_JOGADORES];
Carta* baralho = NULL;
NoHistorico* historico = NULL;
int jogador_atual = 0;
int qtd_jogadores = 0;
int turno = 1;

// ==================== FUNCOES DO JOGO ====================

void inicializarTerritorios() {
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
    printf("Baralho criado com %d cartas!\n", MAX_TERRITORIOS);
}

void distribuirTerritorios() {
    printf("\n=== DISTRIBUINDO TERRITORIOS ===\n");
    
    for (int i = 0; i < MAX_TERRITORIOS; i++) {
        int jogador = i % qtd_jogadores;
        territorios[i].jogador_dono = jogador;
        territorios[i].exercitos = 1;
        
        jogadores[jogador].territorios[jogadores[jogador].qtd_territorios] = &territorios[i];
        jogadores[jogador].qtd_territorios++;
    }
    printf("Territorios distribuidos para %d jogadores!\n", qtd_jogadores);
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
    printf("\n=== MAPA DO JOGO WAR - Turno %d ===\n", turno);
    
    for (int i = 0; i < qtd_jogadores; i++) {
        printf("\n%s (%d exercitos, %d territorios):\n", 
               jogadores[i].nome, jogadores[i].exercitos, jogadores[i].qtd_territorios);
        
        for (int j = 0; j < jogadores[i].qtd_territorios; j++) {
            if (jogadores[i].territorios[j] != NULL) {
                printf("  %s (%d exercitos) [%s]", 
                       jogadores[i].territorios[j]->nome, 
                       jogadores[i].territorios[j]->exercitos,
                       jogadores[i].territorios[j]->continente);
                
                if (jogadores[i].territorios[j]->fortificacao > 0) {
                    printf(" <Fortificacao nivel %d>", jogadores[i].territorios[j]->fortificacao);
                }
                printf("\n");
            }
        }
    }
}

void mostrarEstadoJogador() {
    printf("\n=== ESTADO DE %s ===\n", jogadores[jogador_atual].nome);
    printf("Exercitos disponiveis: %d\n", jogadores[jogador_atual].exercitos);
    printf("Territorios conquistados: %d\n", jogadores[jogador_atual].qtd_territorios);
    printf("Cartas na mao: %d", jogadores[jogador_atual].qtd_cartas);
    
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
    
    printf("Missao: %s\n", jogadores[jogador_atual].missao);
    
    if (jogadores[jogador_atual].qtd_cartas >= 3) {
        printf("*** PODE TROCAR CARTAS POR EXERCITOS! ***\n");
    }
}

// ==================== FUNCOES DE COMBATE ====================

int rolarDado() {
    return (rand() % 6) + 1;
}

void combaterTerritorios(int origem_idx, int destino_idx) {
    if (origem_idx < 0 || origem_idx >= jogadores[jogador_atual].qtd_territorios) {
        printf("Territorio de origem invalido!\n");
        return;
    }
    
    Territorio* origem = jogadores[jogador_atual].territorios[origem_idx];
    Territorio* destino = &territorios[destino_idx];
    
    if (origem->exercitos < 2) {
        printf("Precisa de pelo menos 2 exercitos para atacar!\n");
        return;
    }
    
    printf("\n=== COMBATE ===\n");
    printf("%s (%d exercitos) ataca %s (%d exercitos)\n", 
           origem->nome, origem->exercitos, destino->nome, destino->exercitos);
    
    // Simulacao de dados
    int dados_ataque[3], dados_defesa[2];
    int qtd_ataque = (origem->exercitos - 1 > 3) ? 3 : origem->exercitos - 1;
    int qtd_defesa = (destino->exercitos > 2) ? 2 : destino->exercitos;
    
    printf("Dados de ataque (%d): ", qtd_ataque);
    for (int i = 0; i < qtd_ataque; i++) {
        dados_ataque[i] = rolarDado();
        printf("%d ", dados_ataque[i]);
    }
    
    printf("\nDados de defesa (%d): ", qtd_defesa);
    for (int i = 0; i < qtd_defesa; i++) {
        dados_defesa[i] = rolarDado();
        printf("%d ", dados_defesa[i]);
    }
    printf("\n");
    
    // Simulacao simplificada do resultado
    int forca_ataque = 0, forca_defesa = 0;
    for (int i = 0; i < qtd_ataque; i++) forca_ataque += dados_ataque[i];
    for (int i = 0; i < qtd_defesa; i++) forca_defesa += dados_defesa[i];
    
    if (forca_ataque > forca_defesa) {
        printf("VITORIA! %s conquistou %s!\n", jogadores[jogador_atual].nome, destino->nome);
        
        // Transferir territorio
        int antigo_dono = destino->jogador_dono;
        destino->jogador_dono = jogador_atual;
        destino->exercitos = origem->exercitos - 1;
        
        // Atualizar listas
        jogadores[jogador_atual].territorios[jogadores[jogador_atual].qtd_territorios++] = destino;
        
        // Remover do antigo dono
        for (int i = 0; i < jogadores[antigo_dono].qtd_territorios; i++) {
            if (jogadores[antigo_dono].territorios[i] == destino) {
                for (int j = i; j < jogadores[antigo_dono].qtd_territorios - 1; j++) {
                    jogadores[antigo_dono].territorios[j] = jogadores[antigo_dono].territorios[j + 1];
                }
                jogadores[antigo_dono].qtd_territorios--;
                break;
            }
        }
        
        printf("Exercitos movidos: %d -> %s\n", destino->exercitos, destino->nome);
        
    } else {
        printf("Derrota! Nao foi possivel conquistar %s.\n", destino->nome);
        origem->exercitos -= 1; // Perde 1 exercito no ataque
    }
}

// ==================== FUNCOES DE CARTA ====================

void distribuirCarta(int jogador) {
    if (jogadores[jogador].qtd_cartas >= 3) {
        return;
    }
    
    // Encontrar primeira carta nao usada
    Carta* atual = baralho;
    while (atual != NULL && atual->usada) {
        atual = atual->proxima;
    }
    
    if (atual != NULL) {
        jogadores[jogador].cartas[jogadores[jogador].qtd_cartas] = atual->id;
        jogadores[jogador].qtd_cartas++;
        atual->usada = 1;
        printf("%s recebeu uma carta: %s [%c]\n", 
               jogadores[jogador].nome, atual->territorio, atual->simbolo);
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
    
    // Liberar cartas
    for (int i = 0; i < 3; i++) {
        Carta* c = baralho;
        while (c != NULL && c->id != jogadores[jogador].cartas[i]) {
            c = c->proxima;
        }
        if (c) c->usada = 0;
    }
    
    jogadores[jogador].qtd_cartas = 0;
    printf("Novo total de exercitos: %d\n", jogadores[jogador].exercitos);
}

// ==================== FUNCOES DE HISTORICO ====================

void empilharHistorico(char* jogada) {
    NoHistorico* novo = (NoHistorico*)malloc(sizeof(NoHistorico));
    strcpy(novo->jogada, jogada);
    novo->anterior = historico;
    historico = novo;
}

void mostrarHistorico() {
    printf("\n=== HISTORICO DE JOGADAS ===\n");
    
    if (historico == NULL) {
        printf("Nenhuma jogada registrada ainda.\n");
        return;
    }
    
    NoHistorico* atual = historico;
    int count = 0;
    while (atual != NULL && count < 10) { // Mostrar ultimas 10 jogadas
        printf("- %s\n", atual->jogada);
        atual = atual->anterior;
        count++;
    }
}

// ==================== FUNCOES DE IA ====================

void executarTurnoIA(int jogador_idx) {
    printf("\n=== TURNO DA IA (%s) ===\n", jogadores[jogador_idx].nome);
    
    Jogador* ia = &jogadores[jogador_idx];
    
    // IA basica: ataca aleatoriamente se tiver vantagem
    if (ia->qtd_territorios > 0) {
        int origem = rand() % ia->qtd_territorios;
        Territorio* terr_origem = ia->territorios[origem];
        
        if (terr_origem->exercitos > 1) {
            // Procurar territorio inimigo para atacar
            for (int i = 0; i < MAX_TERRITORIOS; i++) {
                if (territorios[i].jogador_dono != jogador_idx && territorios[i].jogador_dono != -1) {
                    if (terr_origem->exercitos > territorios[i].exercitos) {
                        printf("IA ataca %s de %s!\n", territorios[i].nome, terr_origem->nome);
                        
                        // Simular combate simplificado
                        if (terr_origem->exercitos > territorios[i].exercitos + 1) {
                            printf("IA conquistou %s!\n", territorios[i].nome);
                            territorios[i].jogador_dono = jogador_idx;
                            territorios[i].exercitos = terr_origem->exercitos - 1;
                        }
                        break;
                    }
                }
            }
        }
    }
    
    // IA sempre troca cartas se puder
    if (podeTrocarCartas(jogador_idx)) {
        printf("IA troca cartas por exercitos!\n");
        trocarCartas(jogador_idx);
    }
    
    // Reforcos da IA (distribui aleatoriamente)
    if (ia->exercitos > 0) {
        int terr_alvo = rand() % ia->qtd_territorios;
        ia->territorios[terr_alvo]->exercitos += ia->exercitos;
        printf("IA colocou %d exercitos em %s\n", ia->exercitos, ia->territorios[terr_alvo]->nome);
        ia->exercitos = 0;
    }
    
    printf("IA concluiu seu turno.\n");
}

// ==================== FUNCOES PRINCIPAIS DO JOGO ====================

void atacarTerritorio() {
    printf("\n=== ATAQUE - %s ===\n", jogadores[jogador_atual].nome);
    
    if (jogadores[jogador_atual].qtd_territorios == 0) {
        printf("Voce nao tem territorios para atacar!\n");
        return;
    }
    
    // Mostrar territorios do jogador
    printf("Seus territorios:\n");
    for (int i = 0; i < jogadores[jogador_atual].qtd_territorios; i++) {
        printf("%d. %s (%d exercitos)\n", 
               i + 1, 
               jogadores[jogador_atual].territorios[i]->nome,
               jogadores[jogador_atual].territorios[i]->exercitos);
    }
    
    int origem;
    printf("\nEscolha territorio de ORIGEM (numero): ");
    scanf("%d", &origem);
    origem--;
    
    if (origem < 0 || origem >= jogadores[jogador_atual].qtd_territorios) {
        printf("Territorio invalido!\n");
        return;
    }
    
    if (jogadores[jogador_atual].territorios[origem]->exercitos < 2) {
        printf("Este territorio precisa de pelo menos 2 exercitos para atacar!\n");
        return;
    }
    
    // Mostrar territorios que podem ser atacados
    printf("\nTerritorios disponiveis para ataque:\n");
    int alvos[MAX_TERRITORIOS];
    int count = 0;
    
    for (int i = 0; i < MAX_TERRITORIOS; i++) {
        if (territorios[i].jogador_dono != jogador_atual && territorios[i].jogador_dono != -1) {
            printf("%d. %s (dono: %s, exercitos: %d)\n", 
                   count + 1, 
                   territorios[i].nome,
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
    printf("\nEscolha territorio para ATACAR (numero): ");
    scanf("%d", &escolha);
    
    if (escolha < 1 || escolha > count) {
        printf("Escolha invalida!\n");
        return;
    }
    
    int destino_idx = alvos[escolha - 1];
    combaterTerritorios(origem, destino_idx);
    
    // Distribuir carta apos combate (se houve conquista)
    distribuirCarta(jogador_atual);
    
    // Registrar no historico
    char buffer[100];
    sprintf(buffer, "%s atacou %s", 
            jogadores[jogador_atual].territorios[origem]->nome,
            territorios[destino_idx].nome);
    empilharHistorico(buffer);
}

void reforcarExercitos() {
    printf("\n=== REFORCOS - %s ===\n", jogadores[jogador_atual].nome);
    
    // Calcular reforcos base
    int reforcos = jogadores[jogador_atual].qtd_territorios / 3;
    if (reforcos < 3) reforcos = 3;
    
    // Bonus por continentes (simplificado)
    int america_norte = 0, europa = 0, asia = 0, america_sul = 0, africa = 0, oceania = 0;
    
    for (int i = 0; i < jogadores[jogador_atual].qtd_territorios; i++) {
        char* continente = jogadores[jogador_atual].territorios[i]->continente;
        if (strcmp(continente, "America Norte") == 0) america_norte++;
        else if (strcmp(continente, "Europa") == 0) europa++;
        else if (strcmp(continente, "Asia") == 0) asia++;
        else if (strcmp(continente, "America Sul") == 0) america_sul++;
        else if (strcmp(continente, "Africa") == 0) africa++;
        else if (strcmp(continente, "Oceania") == 0) oceania++;
    }
    
    // Verificar bonus de continente
    if (america_norte >= 9) { printf("Bonus America Norte: +5 exercitos\n"); reforcos += 5; }
    if (europa >= 7) { printf("Bonus Europa: +5 exercitos\n"); reforcos += 5; }
    if (asia >= 12) { printf("Bonus Asia: +7 exercitos\n"); reforcos += 7; }
    if (america_sul >= 4) { printf("Bonus America Sul: +2 exercitos\n"); reforcos += 2; }
    if (africa >= 6) { printf("Bonus Africa: +3 exercitos\n"); reforcos += 3; }
    if (oceania >= 4) { printf("Bonus Oceania: +2 exercitos\n"); reforcos += 2; }
    
    printf("%s recebe %d exercitos de reforco!\n", jogadores[jogador_atual].nome, reforcos);
    jogadores[jogador_atual].exercitos += reforcos;
    
    // Distribuir exercitos
    printf("\nDistribua seus exercitos:\n");
    int exercitos_restantes = jogadores[jogador_atual].exercitos;
    
    for (int i = 0; i < jogadores[jogador_atual].qtd_territorios && exercitos_restantes > 0; i++) {
        printf("%s tem %d exercitos. Adicionar quantos? (Restam: %d): ", 
               jogadores[jogador_atual].territorios[i]->nome,
               jogadores[jogador_atual].territorios[i]->exercitos,
               exercitos_restantes);
        
        int add;
        scanf("%d", &add);
        
        if (add >= 0 && add <= exercitos_restantes) {
            jogadores[jogador_atual].territorios[i]->exercitos += add;
            exercitos_restantes -= add;
        } else {
            printf("Numero invalido! Tente novamente.\n");
            i--; // Repetir este territorio
        }
    }
    
    jogadores[jogador_atual].exercitos = exercitos_restantes;
    
    // Registrar no historico
    char buffer[100];
    sprintf(buffer, "%s recebeu %d reforcos", jogadores[jogador_atual].nome, reforcos);
    empilharHistorico(buffer);
}

void fortificarTerritorio() {
    printf("\n=== FORTIFICACAO - %s ===\n", jogadores[jogador_atual].nome);
    
    if (jogadores[jogador_atual].exercitos < 3) {
        printf("Precisa de 3 exercitos para fortificar um territorio!\n");
        return;
    }
    
    printf("Seus territorios:\n");
    for (int i = 0; i < jogadores[jogador_atual].qtd_territorios; i++) {
        printf("%d. %s (nivel fortificacao: %d)\n", 
               i + 1,
               jogadores[jogador_atual].territorios[i]->nome,
               jogadores[jogador_atual].territorios[i]->fortificacao);
    }
    
    int escolha;
    printf("Escolha territorio para fortificar: ");
    scanf("%d", &escolha);
    escolha--;
    
    if (escolha < 0 || escolha >= jogadores[jogador_atual].qtd_territorios) {
        printf("Territorio invalido!\n");
        return;
    }
    
    if (jogadores[jogador_atual].territorios[escolha]->fortificacao >= 3) {
        printf("Este territorio ja esta maximamente fortificado!\n");
        return;
    }
    
    jogadores[jogador_atual].territorios[escolha]->fortificacao++;
    jogadores[jogador_atual].exercitos -= 3;
    
    printf("%s fortificado para nivel %d! (-3 exercitos)\n",
           jogadores[jogador_atual].territorios[escolha]->nome,
           jogadores[jogador_atual].territorios[escolha]->fortificacao);
    
    empilharHistorico("Fortificacao de territorio");
}

int verificarVitoria() {
    // Verificar se algum jogador tem 24+ territorios
    for (int i = 0; i < qtd_jogadores; i++) {
        if (jogadores[i].qtd_territorios >= 24) {
            printf("\n");
            printf("**************************************************\n");
            printf("*                 VITORIA!                       *\n");
            printf("*                                                *\n");
            printf("*    %s conquistou o mundo!              *\n", jogadores[i].nome);
            printf("*    Territorios: %d/42                      *\n", jogadores[i].qtd_territorios);
            printf("*                                                *\n");
            printf("**************************************************\n");
            return 1;
        }
    }
    
    // Verificar se sobrou apenas 1 jogador
    int jogadores_ativos = 0;
    int ultimo_jogador = -1;
    
    for (int i = 0; i < qtd_jogadores; i++) {
        if (jogadores[i].qtd_territorios > 0) {
            jogadores_ativos++;
            ultimo_jogador = i;
        }
    }
    
    if (jogadores_ativos == 1) {
        printf("\n");
        printf("**************************************************\n");
        printf("*                 VITORIA!                       *\n");
        printf("*                                                *\n");
        printf("*    %s eliminou todos os oponentes!    *\n", jogadores[ultimo_jogador].nome);
        printf("*                                                *\n");
        printf("**************************************************\n");
        return 1;
    }
    
    return 0;
}

// ==================== FUNCAO PRINCIPAL ====================

int main() {
    printf("=== JOGO WAR - IMPLEMENTACAO EM C ===\n");
    printf("Desenvolvido por: Vanessa Coco\n");
    printf("Matricula: 202302001301\n");
    printf("Disciplina: Estrutura de Dados em C\n");
    printf("======================================\n\n");
    
    int opcao;
    srand(time(NULL));
    
    // Menu de configuracao inicial
    printf("=== CONFIGURACAO DO JOGO ===\n");
    printf("1 - Jogo Rapido (4 jogadores, 2 IA)\n");
    printf("2 - Configuracao Personalizada\n");
    printf("Escolha: ");
    scanf("%d", &opcao);
    
    if (opcao == 1) {
        // Configuracao rapida
        qtd_jogadores = 4;
        
        strcpy(jogadores[0].nome, "Jogador1");
        strcpy(jogadores[1].nome, "Jogador2");
        strcpy(jogadores[2].nome, "IA_Facil");
        strcpy(jogadores[3].nome, "IA_Media");
        
        jogadores[2].eh_ia = 1;
        jogadores[3].eh_ia = 1;
        
        printf("Configuracao rapida selecionada: 2 humanos + 2 IA\n");
        
    } else {
        // Configuracao personalizada
        printf("Quantos jogadores no total? (2-6): ");
        scanf("%d", &qtd_jogadores);
        
        if (qtd_jogadores < 2 || qtd_jogadores > 6) {
            printf("Numero invalido! Usando 4 jogadores.\n");
            qtd_jogadores = 4;
        }
        
        int qtd_humanos;
        printf("Quantos jogadores humanos? (0-%d): ", qtd_jogadores);
        scanf("%d", &qtd_humanos);
        
        if (qtd_humanos < 0 || qtd_humanos > qtd_jogadores) {
            printf("Numero invalido! Usando 2 humanos.\n");
            qtd_humanos = 2;
        }
        
        // Configurar jogadores humanos
        for (int i = 0; i < qtd_humanos; i++) {
            printf("Nome do jogador humano %d: ", i + 1);
            scanf("%s", jogadores[i].nome);
            jogadores[i].eh_ia = 0;
        }
        
        // Configurar IAs
        char* nomes_ia[] = {"IA_Facil", "IA_Media", "IA_Dificil", "IA_Mestre"};
        for (int i = qtd_humanos; i < qtd_jogadores; i++) {
            strcpy(jogadores[i].nome, nomes_ia[i - qtd_humanos]);
            jogadores[i].eh_ia = 1;
            jogadores[i].dificuldade_ia = (i - qtd_humanos) % 3 + 1;
        }
    }
    
    // Inicializar todos os jogadores
    for (int i = 0; i < qtd_jogadores; i++) {
        jogadores[i].id = i + 1;
        jogadores[i].exercitos = 30;
        jogadores[i].qtd_territorios = 0;
        jogadores[i].qtd_cartas = 0;
        jogadores[i].objetivo_cumprido = 0;
    }
    
    // Inicializar o jogo
    inicializarTerritorios();
    distribuirTerritorios();
    criarBaralho();
    atribuirMissoes();
    
    printf("\n=== JOGO INICIADO! ===\n");
    printf("%d jogadores configurados\n", qtd_jogadores);
    printf("Boa sorte!\n");
    
    // Loop principal do jogo
    int jogo_ativo = 1;
    while (jogo_ativo) {
        printf("\n======================================\n");
        printf("TURNO %d - VEZ DE: %s\n", turno, jogadores[jogador_atual].nome);
        printf("======================================\n");
        
        if (jogadores[jogador_atual].eh_ia) {
            // Turno da IA
            executarTurnoIA(jogador_atual);
            
        } else {
            // Turno do jogador humano
            int acao_valida = 0;
            while (!acao_valida) {
                printf("\n=== MENU DE ACÕES ===\n");
                printf("1 - Mostrar Mapa Completo\n");
                printf("2 - Atacar Territorio\n");
                printf("3 - Reforcar Exercitos\n");
                printf("4 - Ver Meu Estado\n");
                printf("5 - Trocar Cartas\n");
                printf("6 - Fortificar Territorio\n");
                printf("7 - Ver Historico\n");
                printf("8 - Verificar Condicao de Vitoria\n");
                printf("0 - Passar Turno\n");
                printf("\nEscolha uma acao: ");
                
                scanf("%d", &opcao);
                
                switch(opcao) {
                    case 1:
                        mostrarMapa();
                        break;
                    case 2:
                        atacarTerritorio();
                        acao_valida = 1;
                        break;
                    case 3:
                        reforcarExercitos();
                        acao_valida = 1;
                        break;
                    case 4:
                        mostrarEstadoJogador();
                        break;
                    case 5:
                        trocarCartas(jogador_atual);
                        acao_valida = 1;
                        break;
                    case 6:
                        fortificarTerritorio();
                        acao_valida = 1;
                        break;
                    case 7:
                        mostrarHistorico();
                        break;
                    case 8:
                        if (verificarVitoria()) {
                            jogo_ativo = 0;
                            acao_valida = 1;
                        }
                        break;
                    case 0:
                        printf("Passando turno...\n");
                        acao_valida = 1;
                        break;
                    default:
                        printf("Opcao invalida! Tente novamente.\n");
                }
            }
        }
        
        // Verificar condicoes de vitoria apos cada turno
        if (verificarVitoria()) {
            jogo_ativo = 0;
        }
        
        // Avancar para o proximo jogador
        if (jogo_ativo) {
            jogador_atual = (jogador_atual + 1) % qtd_jogadores;
            
            // Se voltou ao jogador 0, incrementar turno
            if (jogador_atual == 0) {
                turno++;
                
                // Distribuir carta extra no inicio de cada rodada completa
                for (int i = 0; i < qtd_jogadores; i++) {
                    if (jogadores[i].qtd_territorios > 0) {
                        distribuirCarta(i);
                    }
                }
            }
        }
    }
    
    // Fim do jogo
    printf("\n=== FIM DO JOGO ===\n");
    printf("Total de turnos: %d\n", turno);
    printf("Obrigado por jogar War!\n");
    
    // Liberar memoria alocada
    Carta* atual_carta = baralho;
    while (atual_carta != NULL) {
        Carta* proxima = atual_carta->proxima;
        free(atual_carta);
        atual_carta = proxima;
    }
    
    NoHistorico* atual_hist = historico;
    while (atual_hist != NULL) {
        NoHistorico* anterior = atual_hist->anterior;
        free(atual_hist);
        atual_hist = anterior;
    }
    
    return 0;
}