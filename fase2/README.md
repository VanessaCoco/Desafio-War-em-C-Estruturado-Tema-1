## 📄 **FASE 2/README.md**

```markdown
# Fase 2: Mecânicas Avançadas do War

## 🎯 Objetivo
Expandir o jogo com sistema de cartas, missões, combate com dados e economia de jogo.

## 🎮 Novas Funcionalidades
- ✅ Sistema de cartas de território
- ✅ Missões secretas por jogador
- ✅ Combate realístico com dados (1-3)
- ✅ Economia e troca de cartas por exércitos
- ✅ Histórico de jogadas com pilha
- ✅ Verificação de objetivos de vitória

## 🏗 Novas Estruturas de Dados
```c

typedef struct Carta {
    char territorio[50];
    char simbolo;
    struct Carta* proxima;
} Carta;

typedef struct {
    char descricao[200];
    int jogador_alvo;
    int tipo_missao;
} Missao;

typedef struct NoHistorico {
    char jogada[100];
    struct NoHistorico* anterior;
} NoHistorico;