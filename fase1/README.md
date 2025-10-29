## 📄 **FASE 1/README.md**

```markdown
# Fase 1: Sistema Básico do Jogo War

## 🎯 Objetivo
Implementar a estrutura básica do jogo War com mapa, territórios, jogadores e mecânicas fundamentais.

## 🎮 Funcionalidades Implementadas
- ✅ Sistema de inicialização do jogo
- ✅ Distribuição automática de territórios
- ✅ Mapa interativo com visualização
- ✅ Sistema de ataque entre territórios
- ✅ Sistema de reforço de exércitos
- ✅ Controle de turnos entre jogadores

## 🏗 Estruturas de Dados Principais
```c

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