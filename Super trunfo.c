
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_CARDS 52
#define INITIAL_DECK_SIZE 20
#define MAX_NAME_LEN 64
#define MAX_ROUNDS 1000

typedef struct {
    char name[MAX_NAME_LEN];
    int force;      
    int speed;      
    int intel;     
    int stamina;    
} Card;


typedef struct {
    Card cards[MAX_CARDS];
    int head; 
    int tail; 
    int size;
} Deck;

void deck_init(Deck *d) {
    d->head = 0;
    d->tail = 0;
    d->size = 0;
}

int deck_is_empty(Deck *d) { return d->size == 0; }
int deck_is_full(Deck *d) { return d->size == MAX_CARDS; }

void deck_push_back(Deck *d, Card c) {
    if (deck_is_full(d)) return;
    d->cards[d->tail] = c;
    d->tail = (d->tail + 1) % MAX_CARDS;
    d->size++;
}

Card deck_pop_front(Deck *d) {
    Card empty = {"<empty>",0,0,0,0};
    if (deck_is_empty(d)) return empty;
    Card c = d->cards[d->head];
    d->head = (d->head + 1) % MAX_CARDS;
    d->size--;
    return c;
}


Card deck_peek(Deck *d) {
    Card empty = {"<empty>",0,0,0,0};
    if (deck_is_empty(d)) return empty;
    return d->cards[d->head];
}


void swap_cards(Card *a, Card *b) {
    Card tmp = *a;
    *a = *b;
    *b = tmp;
}


void build_default_deck(Card *deck, int *n) {
    Card list[] = {
        {"Falcao Vermelho", 85, 70, 60, 75},
        {"Tigre de Aco", 90, 55, 65, 88},
        {"Pantera Noturna", 75, 88, 70, 60},
        {"Guerreiro Solar", 80, 60, 82, 70},
        {"Sentinela Azul", 68, 72, 78, 66},
        {"Dragao Antigo", 95, 50, 90, 92},
        {"Cavaleiro X", 78, 64, 69, 80},
        {"Robo T-900", 88, 52, 58, 85},
        {"Sombra Veloz", 62, 94, 75, 55},
        {"Mago Arcano", 50, 48, 98, 60},
        {"Gladiador", 82, 66, 50, 78},
        {"Caçador das Montanhas", 70, 68, 66, 72},
        {"Ninja Fantasma", 65, 92, 80, 58},
        {"Colosso", 93, 40, 45, 95},
        {"Corsario", 74, 70, 63, 68},
        {"Arqueiro Lendario", 60, 80, 74, 60},
        {"Cientista Louco", 48, 54, 95, 50},
        {"Samurai", 77, 73, 71, 74},
        {"Piloto Cibernético", 69, 79, 67, 65},
        {"Titã Glacial", 91, 42, 52, 89}
    };
    int m = sizeof(list) / sizeof(list[0]);
    for (int i = 0; i < m; ++i) deck[i] = list[i];
    *n = m;
}


void shuffle_deck(Card *deck, int n) {
    for (int i = n - 1; i > 0; --i) {
        int j = rand() % (i + 1);
        swap_cards(&deck[i], &deck[j]);
    }
}


void deal(Card *deck, int n, Deck *p1, Deck *p2) {
    deck_init(p1);
    deck_init(p2);
    for (int i = 0; i < n; ++i) {
        if (i % 2 == 0) deck_push_back(p1, deck[i]);
        else deck_push_back(p2, deck[i]);
    }
}


void print_card(Card c) {
    printf("%s\n", c.name);
    printf("  1) Força: %d\n", c.force);
    printf("  2) Velocidade: %d\n", c.speed);
    printf("  3) Inteligência: %d\n", c.intel);
    printf("  4) Resistência: %d\n", c.stamina);
}


int cpu_choose_attribute(Card c) {
    
    int vals[4] = {c.force, c.speed, c.intel, c.stamina};
    int best = 0;
    for (int i = 1; i < 4; ++i) if (vals[i] > vals[best]) best = i;
    return best + 1; 
}


int compare_attribute(Card a, Card b, int attr) {
    int va, vb;
    switch (attr) {
        case 1: va = a.force; vb = b.force; break;
        case 2: va = a.speed; vb = b.speed; break;
        case 3: va = a.intel; vb = b.intel; break;
        case 4: va = a.stamina; vb = b.stamina; break;
        default: va = vb = 0; break;
    }
    if (va > vb) return 1;
    if (va < vb) return -1;
    return 0;
}

void show_scores(Deck *p1, Deck *p2) {
    printf("\nCartas - Jogador: %d | CPU: %d\n", p1->size, p2->size);
}

int main() {
    srand((unsigned) time(NULL));

    Card base_deck[MAX_CARDS];
    int n_cards;
    build_default_deck(base_deck, &n_cards);
    shuffle_deck(base_deck, n_cards);

    Deck player, cpu;
    deal(base_deck, n_cards, &player, &cpu);

    printf("=== Super Trunfo - Trabalho de Engenharia de Software ===\n");
    printf("Você: Jogador humano | Oponente: CPU\n");
    printf("Cartas iniciais: %d (cada)\n", player.size);
    printf("Regras: escolha um atributo da sua carta no topo; maior valor ganha as duas cartas.\n");
    printf("Digite 0 a qualquer momento para desistir.\n\n");

    int round = 0;
    while (!deck_is_empty(&player) && !deck_is_empty(&cpu) && round < MAX_ROUNDS) {
        round++;
        printf("\n--- Rodada %d ---\n", round);
        Card pc = deck_peek(&player);
        Card cc = deck_peek(&cpu);

        printf("Sua carta (topo):\n");
        print_card(pc);

        int escolha = -1;
        while (1) {
            printf("Escolha o atributo (1-4) que deseja disputar (0 para desistir): ");
            if (scanf("%d", &escolha) != 1) {

                int ch;
                while ((ch = getchar()) != '\n' && ch != EOF);
                printf("Entrada inválida. Tente novamente.\n");
                continue;
            }
            if (escolha == 0) {
                printf("Você desistiu. Fim do jogo.\n");
                return 0;
            }
            if (escolha >=1 && escolha <=4) break;
            printf("Número inválido. Escolha entre 1 e 4.\n");
        }


    
        Card pcard = deck_pop_front(&player);
        Card ccard = deck_pop_front(&cpu);

        printf("CPU tem a carta: %s\n", ccard.name);
        int cmp = compare_attribute(pcard, ccard, escolha);
        if (cmp > 0) {
            printf("Você ganhou a rodada! (%d) > (%d)\n", 
                (escolha==1?pcard.force: (escolha==2?pcard.speed:(escolha==3?pcard.intel:pcard.stamina))),
                (escolha==1?ccard.force: (escolha==2?ccard.speed:(escolha==3?ccard.intel:ccard.stamina))));
            deck_push_back(&player, pcard);
            deck_push_back(&player, ccard);
        } else if (cmp < 0) {
            printf("CPU ganhou a rodada! (%d) > (%d)\n",
                (escolha==1?ccard.force: (escolha==2?ccard.speed:(escolha==3?ccard.intel:ccard.stamina))),
                (escolha==1?pcard.force: (escolha==2?pcard.speed:(escolha==3?pcard.intel:pcard.stamina))));
            deck_push_back(&cpu, ccard);
            deck_push_back(&cpu, pcard);
        } else {
            printf("Empate! As cartas retornam aos donos.\n");
            deck_push_back(&player, pcard);
            deck_push_back(&cpu, ccard);
        }

        show_scores(&player, &cpu);
    }

    printf("\n=== Fim do jogo ===\n");
    if (player.size > cpu.size) printf("Parabéns! Você venceu com %d cartas contra %d.\n", player.size, cpu.size);
    else if (player.size < cpu.size) printf("CPU venceu com %d cartas contra %d.\n", cpu.size, player.size);
    else printf("Empate final: %d - %d\n", player.size, cpu.size);

    if (round >= MAX_ROUNDS) printf("Limite de rodadas (%d) atingido.\n", MAX_ROUNDS);

    return 0;
}
