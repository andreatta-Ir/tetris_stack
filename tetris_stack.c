#include <stdio.h>
#include <string.h>

#define MAX 5

typedef struct {
    char pecas[MAX][20];
    int inicio, fim, total;
} Fila;

typedef struct {
    char pecas[MAX][20];
    int topo;
} Pilha;

void inicializarFila(Fila *f) {
    f->inicio = f->fim = f->total = 0;
}

int filaVazia(Fila *f) {
    return f->total == 0;
}

int filaCheia(Fila *f) {
    return f->total == MAX;
}

void enfileirar(Fila *f, char *p) {
    if (filaCheia(f)) {
        printf("Fila cheia!\n");
        return;
    }
    strcpy(f->pecas[f->fim], p);
    f->fim = (f->fim + 1) % MAX;
    f->total++;
}

void desenfileirar(Fila *f, char *p) {
    if (filaVazia(f)) {
        printf("Fila vazia!\n");
        return;
    }
    strcpy(p, f->pecas[f->inicio]);
    f->inicio = (f->inicio + 1) % MAX;
    f->total--;
}

void mostrarFila(Fila *f) {
    printf("Fila: ");
    if (filaVazia(f)) {
        printf("vazia\n");
        return;
    }
    int i, j;
    for (i = f->inicio, j = 0; j < f->total; j++, i = (i + 1) % MAX)
        printf("[%s] ", f->pecas[i]);
    printf("\n");
}

void inicializarPilha(Pilha *p) {
    p->topo = -1;
}

int pilhaVazia(Pilha *p) {
    return p->topo == -1;
}

int pilhaCheia(Pilha *p) {
    return p->topo == MAX - 1;
}

void empilhar(Pilha *p, char *peca) {
    if (pilhaCheia(p)) {
        printf("Pilha cheia!\n");
        return;
    }
    strcpy(p->pecas[++p->topo], peca);
}

void desempilhar(Pilha *p, char *peca) {
    if (pilhaVazia(p)) {
        printf("Pilha vazia!\n");
        return;
    }
    strcpy(peca, p->pecas[p->topo--]);
}

void mostrarPilha(Pilha *p) {
    printf("Pilha: ");
    if (pilhaVazia(p)) {
        printf("vazia\n");
        return;
    }
    for (int i = 0; i <= p->topo; i++)
        printf("[%s] ", p->pecas[i]);
    printf("\n");
}

void trocar(Fila *f, Pilha *p) {
    if (filaVazia(f) || pilhaCheia(p)) {
        printf("Não é possível trocar!\n");
        return;
    }
    char temp[20];
    desenfileirar(f, temp);
    empilhar(p, temp);
    printf("Peça %s movida da fila para a pilha!\n", temp);
}

int main() {
    Fila fila;
    Pilha pilha;
    inicializarFila(&fila);
    inicializarPilha(&pilha);

    int opcao;
    char peca[20];

    do {
        printf("\n--- TETRIS STACK ---\n");
        printf("1 - Adicionar peça à fila\n");
        printf("2 - Jogar peça (remover da fila)\n");
        printf("3 - Guardar peça na pilha\n");
        printf("4 - Recuperar peça da pilha\n");
        printf("5 - Mostrar fila\n");
        printf("6 - Mostrar pilha\n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);
        getchar();

        switch (opcao) {
            case 1:
                printf("Nome da peça: ");
                fgets(peca, 20, stdin);
                peca[strcspn(peca, "\n")] = 0;
                enfileirar(&fila, peca);
                break;
            case 2:
                desenfileirar(&fila, peca);
                printf("Peça jogada: %s\n", peca);
                break;
            case 3:
                trocar(&fila, &pilha);
                break;
            case 4:
                desempilhar(&pilha, peca);
                printf("Peça recuperada: %s\n", peca);
                break;
            case 5:
                mostrarFila(&fila);
                break;
            case 6:
                mostrarPilha(&pilha);
                break;
        }
    } while (opcao != 0);

    return 0;
}
