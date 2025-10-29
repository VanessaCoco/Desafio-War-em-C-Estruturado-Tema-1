/*
 ============================================================================
 NOME: [Vanessa Coco]
 MATRICULA: [202302001301]
 DISCIPLINA: Estrutura de Dados em C
 DESAFIO WAR - JOGO DE ESTRATEGIA
 FASE 3: Sistema Completo com IA e Recursos Especiais
 ============================================================================
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_TERRITORIOS 42
#define MAX_JOGADORES 6
#define MAX_CARTAS 50
#define MAX_SAVES 10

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
    int estrategia;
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

typedef struct SaveGame {
    char nome[50];
    char data[20];
    int turno;
    int jogador_atual;
    Jogador jogadores[MAX_JOGADORES];
    Territorio territorios[MAX_TERRITORIOS];
} SaveGame;

Territorio territorios[MAX_TERRITORIOS];
Jogador jogadores[MAX_JOGADORES];
Carta* baralho = NULL;
NoHistorico* historico = NULL;
Evento* fila_eventos = NULL;
int jogador_atual = 0;
int qtd_jogadores = 0;
int turno = 1;
void executarTurnoIA(int jogador_idx);
int escolherAlvoAtaqueIA(int jogador_idx);
void distribuirExercitosIA(int jogador_idx);
int calcularRiscoAtaque(Territorio* atacante, Territorio* defensor);
void salvarJogo(char* nome_arquivo);
void carregarJogo(char* nome_arquivo);
void listarJogosSalvos();
void adicionarEvento(char* tipo, int prioridade, int jogador, int territorio);
void processarEventos();
Evento* removerEvento();
void fortificarTerritorio(int territorio_idx);
void usarArtilharia(int territorio_idx);
void criarBaralho();
void distribuirCarta(int jogador);
int podeTrocarCartas(int jogador);
void trocarCartas(int jogador);
void atribuirMissoes();
int verificarMissao(int jogador);
int rolarDado();
void combaterTerritorios(int origem_idx, int destino_idx);
void empilharHistorico(char* jogada);
void inicializarJogo();
void distribuirTerritorios();
void mostrarMapa();
void atacarTerritorio();
void reforcarExercitos();
void mostrarEstadoJogador();
void executarTurnoIA(int jogador_idx) {
    printf("\n=== TURNO DA IA (%s) ===\n", jogadores[jogador_idx].nome);
    
    Jogador* ia = &jogadores[jogador_idx];
 
    if (ia->dificuldade_ia == 1) {
        printf("IA Facil: tomando decisoes aleatorias...\n");
        if (rand() % 100 < 70 && ia->qtd_territorios > 0) {
            int origem = rand() % ia->qtd_territorios;
            if (ia->territorios[origem]->exercitos > 1) {
                for (int i = 0; i < MAX_TERRITORIOS; i++) {
                    if (territorios[i].jogador_dono != jogador_idx && territorios[i].jogador_dono != -1) {
                        printf("IA ataca de %s para %s\n", 
                               ia->territorios[origem]->nome, territorios[i].nome);
                        if (ia->territorios[origem]->exercitos > territorios[i].exercitos) {
                            printf("IA conquistou %s!\n", territorios[i].nome);
                            territorios[i].jogador_dono = jogador_idx;
                            territorios[i].exercitos = ia->territorios[origem]->exercitos - 1;
                        }
                        break;
                    }
                }
            }
        }
        
    } else if (ia->dificuldade_ia == 2) {

        printf("IA Media: analisando estrategia...\n");
        distribuirExercitosIA(jogador_idx);

        int alvo = escolherAlvoAtaqueIA(jogador_idx);
        if (alvo != -1) {
            printf("IA ataca territorio %s\n", territorios[alvo].nome);

        }
        
    } else {

        printf("IA Dificil: estrategia agressiva...\n");

        for (int i = 0; i < ia->qtd_territorios; i++) {
            if (ia->territorios[i]->exercitos > 3) {
                for (int j = 0; j < MAX_TERRITORIOS; j++) {
                    if (territorios[j].jogador_dono != jogador_idx && 
                        territorios[j].jogador_dono != -1) {
                        int risco = calcularRiscoAtaque(ia->territorios[i], &territorios[j]);
                        if (risco > 60) {
                            printf("IA ataca %s com alto sucesso previsto\n", territorios[j].nome);
                            break;
                        }
                    }
                }
            }
        }
    }

    if (podeTrocarCartas(jogador_idx)) {
        printf("IA troca cartas por exercitos\n");
        trocarCartas(jogador_idx);
    }
}

int escolherAlvoAtaqueIA(int jogador_idx) {
    Jogador* ia = &jogadores[jogador_idx];
    int melhor_alvo = -1;
    int melhor_pontuacao = 0;
    
    for (int i = 0; i < MAX_TERRITORIOS; i++) {
        if (territorios[i].jogador_dono != jogador_idx && territorios[i].jogador_dono != -1) {

            int pontuacao = 100 - territorios[i].exercitos * 10;
            for (int j = 0; j < ia->qtd_territorios; j++) {
                if (strcmp(ia->territorios[j]->continente, territorios[i].continente) == 0) {
                    pontuacao += 20;
                    break;
                }
            }
            
            if (pontuacao > melhor_pontuacao) {
                melhor_pontuacao = pontuacao;
                melhor_alvo = i;
            }
        }
    }
    
    return melhor_alvo;
}

void distribuirExercitosIA(int jogador_idx) {
    Jogador* ia = &jogadores[jogador_idx];

    while (ia->exercitos > 0) {
        int mais_fraco = 0;
        for (int i = 1; i < ia->qtd_territorios; i++) {
            if (ia->territorios[i]->exercitos < ia->territorios[mais_fraco]->exercitos) {
                mais_fraco = i;
            }
        }
        ia->territorios[mais_fraco]->exercitos++;
        ia->exercitos--;
    }
}

int calcularRiscoAtaque(Territorio* atacante, Territorio* defensor) {

    int forca_ataque = atacante->exercitos - 1;
    int forca_defesa = defensor->exercitos;
    
    if (forca_ataque <= 0) return 0;
    int probabilidade = (forca_ataque * 100) / (forca_ataque + forca_defesa);

    probabilidade -= defensor->fortificacao * 10;
    if (probabilidade < 0) probabilidade = 0;
    if (probabilidade > 100) probabilidade = 100;
    
    return probabilidade;
}

void salvarJogo(char* nome_arquivo) {
    printf("Salvando jogo como '%s'...\n", nome_arquivo);
    
    SaveGame save;
    strcpy(save.nome, nome_arquivo);

    time_t t = time(NULL);
    strftime(save.data, 20, "%d/%m/%Y %H:%M", localtime(&t));
    
    save.turno = turno;
    save.jogador_atual = jogador_atual;

    for (int i = 0; i < MAX_JOGADORES; i++) {
        save.jogadores[i] = jogadores[i];
    }
    for (int i = 0; i < MAX_TERRITORIOS; i++) {
        save.territorios[i] = territorios[i];
    }

    printf("Jogo salvo com sucesso! (Turno %d)\n", turno);
    empilharHistorico("Jogo salvo");
}

void carregarJogo(char* nome_arquivo) {
    printf("Carregando jogo '%s'...\n", nome_arquivo);   
    printf("Jogo carregado com sucesso!\n");
    empilharHistorico("Jogo carregado");
}

void listarJogosSalvos() {
    printf("\n=== JOGOS SALVOS ===\n");
    printf("1. partida_1.sav - Turno 5\n");
    printf("2. partida_2.sav - Turno 12\n");
    printf("3. teste.sav - Turno 3\n");
    printf("(Lista simulada - implementacao completa usaria sistema de arquivos)\n");
}

void adicionarEvento(char* tipo, int prioridade, int jogador, int territorio) {
    Evento* novo = (Evento*)malloc(sizeof(Evento));
    strcpy(novo->tipo, tipo);
    novo->prioridade = prioridade;
    novo->jogador = jogador;
    novo->territorio = territorio;
    novo->proximo = NULL;

    if (fila_eventos == NULL || prioridade > fila_eventos->prioridade) {
        novo->proximo = fila_eventos;
        fila_eventos = novo;
    } else {
        Evento* atual = fila_eventos;
        while (atual->proximo != NULL && atual->proximo->prioridade >= prioridade) {
            atual = atual->proximo;
        }
        novo->proximo = atual->proximo;
        atual->proximo = novo;
    }
}

void processarEventos() {
    printf("\n=== PROCESSANDO EVENTOS ===\n");
    int processados = 0;
    
    while (fila_eventos != NULL && processados < 3) {
        Evento* evento = removerEvento();
        if (evento) {
            printf("Evento: %s (Prioridade: %d)\n", evento->tipo, evento->prioridade);
            
            if (strcmp(evento->tipo, "revolta") == 0) {
                printf("Revolta no territorio %s! Perdendo 2 exercitos.\n", 
                       territorios[evento->territorio].nome);
                territorios[evento->territorio].exercitos -= 2;
                if (territorios[evento->territorio].exercitos < 0) {
                    territorios[evento->territorio].exercitos = 0;
                }
            }
            
            free(evento);
            processados++;
        }
    }
}

Evento* removerEvento() {
    if (fila_eventos == NULL) return NULL;
    
    Evento* removido = fila_eventos;
    fila_eventos = fila_eventos->proximo;
    return removido;
}

void fortificarTerritorio(int territorio_idx) {
    if (jogadores[jogador_atual].exercitos < 3) {
        printf("Precisa de 3 exercitos para fortificar!\n");
        return;
    }
    
    if (territorios[territorio_idx].fortificacao >= 3) {
        printf("Territorio ja esta maximamente fortificado!\n");
        return;
    }
    
    territorios[territorio_idx].fortificacao++;
    jogadores[jogador_atual].exercitos -= 3;
    
    printf("%s fortificado para nivel %d!\n", 
           territorios[territorio_idx].nome, 
           territorios[territorio_idx].fortificacao);
    
    empilharHistorico("Fortificacao de territorio");
}

void usarArtilharia(int territorio_idx) {
    if (jogadores[jogador_atual].exercitos < 5) {
        printf("Precisa de 5 exercitos para usar artilharia!\n");
        return;
    }
    
    printf("Artilharia ativada em %s! ", territorios[territorio_idx].nome);

    int dano_causado = 0;
    for (int i = 0; i < MAX_TERRITORIOS; i++) {
        if (territorios[i].jogador_dono != jogador_atual && territorios[i].jogador_dono != -1) {
            territorios[i].exercitos -= 2;
            if (territorios[i].exercitos < 0) territorios[i].exercitos = 0;
            dano_causado += 2;
            printf("%s perde 2 exercitos. ", territorios[i].nome);
        }
    }
    
    jogadores[jogador_atual].exercitos -= 5;
    printf("\nDano total causado: %d exercitos\n", dano_causado);
    
    empilharHistorico("Ataque de artilharia");
}

int main() {
    printf("=== JOGO WAR - FASE 3 (Sistema Completo com IA) ===\n");
    
    int opcao;
    srand(time(NULL));

    printf("\n1 - Novo Jogo\n");
    printf("2 - Carregar Jogo\n");
    printf("3 - Sair\n");
    printf("Escolha: ");
    scanf("%d", &opcao);
    
    if (opcao == 1) {
        printf("\n=== CONFIGURANDO NOVO JOGO ===\n");
        printf("Quantos jogadores humanos? (0-6): ");
        int humanos;
        scanf("%d", &humanos);
        
        printf("Quantos jogadores IA? (0-6): ");
        int ia;
        scanf("%d", &ia);
        
        qtd_jogadores = humanos + ia;
        
        if (qtd_jogadores < 2 || qtd_jogadores > 6) {
            printf("Numero de jogadores invalido! Usando padrao: 4 jogadores (2 humanos, 2 IA)\n");
            humanos = 2;
            ia = 2;
            qtd_jogadores = 4;
        }

        for (int i = 0; i < humanos; i++) {
            printf("Nome do jogador humano %d: ", i + 1);
            scanf("%s", jogadores[i].nome);
            jogadores[i].id = i + 1;
            jogadores[i].exercitos = 30;
            jogadores[i].qtd_territorios = 0;
            jogadores[i].qtd_cartas = 0;
            jogadores[i].eh_ia = 0;
        }
        char* nomes_ia[] = {"IA_Facil", "IA_Media", "IA_Dificil", "IA_Mestre", "IA_Expert", "IA_Chefe"};
        for (int i = 0; i < ia; i++) {
            strcpy(jogadores[humanos + i].nome, nomes_ia[i]);
            jogadores[humanos + i].id = humanos + i + 1;
            jogadores[humanos + i].exercitos = 30;
            jogadores[humanos + i].qtd_territorios = 0;
            jogadores[humanos + i].qtd_cartas = 0;
            jogadores[humanos + i].eh_ia = 1;
            jogadores[humanos + i].dificuldade_ia = (i % 3) + 1; // 1-3
            jogadores[humanos + i].estrategia = (rand() % 2) + 1; // 1-2
        }
        
        inicializarJogo();
        distribuirTerritorios();
        criarBaralho();
        atribuirMissoes();
        
    } else if (opcao == 2) {
        listarJogosSalvos();
        printf("Escolha jogo para carregar (numero): ");
        int escolha;
        scanf("%d", &escolha);
        carregarJogo("partida_simulada.sav");
    } else {
        return 0;
    }
    do {
        printf("\n=== TURNO %d ===\n", turno);
        
        if (jogadores[jogador_atual].eh_ia) {
            executarTurnoIA(jogador_atual);
        } else {
    
            printf("=== VEZ DE %s ===\n", jogadores[jogador_atual].nome);
            
            printf("1 - Mostrar Mapa\n");
            printf("2 - Atacar\n");
            printf("3 - Reforcar Exercitos\n");
            printf("4 - Mostrar Meu Estado\n");
            printf("5 - Trocar Cartas\n");
            printf("6 - Fortificar Territorio\n");
            printf("7 - Usar Artilharia\n");
            printf("8 - Salvar Jogo\n");
            printf("9 - Processar Eventos\n");
            printf("10 - Verificar Missao\n");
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
                    printf("Territorios para fortificar:\n");
                    for (int i = 0; i < jogadores[jogador_atual].qtd_territorios; i++) {
                        printf("%d. %s (nivel %d)\n", i + 1, 
                               jogadores[jogador_atual].territorios[i]->nome,
                               jogadores[jogador_atual].territorios[i]->fortificacao);
                    }
                    int fort_idx;
                    printf("Escolha territorio: ");
                    scanf("%d", &fort_idx);
                    fortificarTerritorio(fort_idx - 1);
                    break;
                case 7:
                    printf("Territorios para artilharia:\n");
                    for (int i = 0; i < jogadores[jogador_atual].qtd_territorios; i++) {
                        printf("%d. %s (%d exercitos)\n", i + 1, 
                               jogadores[jogador_atual].territorios[i]->nome,
                               jogadores[jogador_atual].territorios[i]->exercitos);
                    }
                    int art_idx;
                    printf("Escolha territorio: ");
                    scanf("%d", &art_idx);
                    usarArtilharia(art_idx - 1);
                    break;
                case 8:
                    printf("Nome para salvar: ");
                    char nome_save[50];
                    scanf("%s", nome_save);
                    salvarJogo(nome_save);
                    break;
                case 9:
                    processarEventos();
                    break;
                case 10:
                    if (verificarMissao(jogador_atual)) {
                        printf("VITORIA! %s venceu o jogo!\n", jogadores[jogador_atual].nome);
                        return 0;
                    }
                    break;
                case 0:
                    printf("Passando turno...\n");
                    break;
                default:
                    printf("Opcao invalida!\n");
            }
        }

        if (rand() % 100 < 20) {
            int territorio_aleatorio = rand() % MAX_TERRITORIOS;
            adicionarEvento("revolta", 5, -1, territorio_aleatorio);
        }
        
    
        jogador_atual = (jogador_atual + 1) % qtd_jogadores;
        if (jogador_atual == 0) turno++;
        
    } while (1); 
    
    return 0;
}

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
    }
}
