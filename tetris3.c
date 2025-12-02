#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define QUEUE_SIZE 5
#define STACK_CAP 3

typedef struct {
    char nome; /* tipo da peca: 'I','O','T','L' */
    int id;    /* id único da peca */
} Peca;

/* fila circular */
typedef struct {
    Peca data[QUEUE_SIZE];
    int front;
    int count;
} Fila;

/* pilha simples */
typedef struct {
    Peca data[STACK_CAP];
    int top; /* índice do topo (-1 quando vazia) */
} Pilha;

int nextId = 0;

char tipos[] = {'I','O','T','L'};

Peca gerarPeca() {
    Peca p;
    p.nome = tipos[rand() % 4];
    p.id = nextId++;
    return p;
}

/* operacões fila */
void inicializaFila(Fila *f) {
    f->front = 0;
    f->count = 0;
}

int filaCheia(Fila *f) { return f->count == QUEUE_SIZE; }
int filaVazia(Fila *f) { return f->count == 0; }

void enqueue(Fila *f, Peca p) {
    if (filaCheia(f)) return;
    int pos = (f->front + f->count) % QUEUE_SIZE;
    f->data[pos] = p;
    f->count++;
}

Peca dequeue(Fila *f) {
    Peca dummy = {'X', -1};
    if (filaVazia(f)) return dummy;
    Peca r = f->data[f->front];
    f->front = (f->front + 1) % QUEUE_SIZE;
    f->count--;
    return r;
}

/* operacões pilha */
void inicializaPilha(Pilha *p) { p->top = -1; }
int pilhaCheia(Pilha *p) { return p->top == STACK_CAP - 1; }
int pilhaVazia(Pilha *p) { return p->top == -1; }

void push(Pilha *p, Peca x) {
    if (pilhaCheia(p)) return;
    p->data[++(p->top)] = x;
}

Peca pop(Pilha *p) {
    Peca dummy = {'X', -1};
    if (pilhaVazia(p)) return dummy;
    return p->data[(p->top)--];
}

/* exibe estado atual */
void mostrarEstado(Fila *f, Pilha *p) {
    printf("\nEstado atual:\n\n");
    printf("Fila de pecas\t");
    for (int i = 0; i < f->count; i++) {
        int idx = (f->front + i) % QUEUE_SIZE;
        printf("[%c %d] ", f->data[idx].nome, f->data[idx].id);
    }
    printf("\n");
    printf("Pilha de reserva\t(Topo -> base): ");
    for (int i = p->top; i >= 0; i--) {
        printf("[%c %d] ", p->data[i].nome, p->data[i].id);
    }
    printf("\n");
}

/* troca peca da frente da fila com o topo da pilha */
void trocarFrenteTopo(Fila *f, Pilha *p) {
    if (filaVazia(f) || pilhaVazia(p)) {
        printf("Operacao invalida: verifique se fila e pilha possuem pecas.\n");
        return;
    }
    int idxFront = f->front;
    Peca tmp = f->data[idxFront];
    f->data[idxFront] = p->data[p->top];
    p->data[p->top] = tmp;
    printf("Troca realizada entre frente da fila e topo da pilha.\n");
}

/* troca os 3 primeiros da fila com as 3 do topo da pilha */
void trocaTres(Fila *f, Pilha *p) {
    if (f->count < 3 || p->top + 1 < 3) {
        printf("Operacao invalida: ambas as estruturas devem ter pelo menos 3 pecas.\n");
        return;
    }
    for (int i = 0; i < 3; i++) {
        int idxFila = (f->front + i) % QUEUE_SIZE;
        int idxPilha = p->top - i;
        Peca tmp = f->data[idxFila];
        f->data[idxFila] = p->data[idxPilha];
        p->data[idxPilha] = tmp;
    }
    printf("Troca realizada entre os 3 primeiros da fila e os 3 do topo da pilha.\n");
}

int main() {
    srand((unsigned)time(NULL));
    Fila fila;
    Pilha pilha;
    inicializaFila(&fila);
    inicializaPilha(&pilha);

    /* inicializa fila com 5 pecas */
    for (int i = 0; i < QUEUE_SIZE; i++) enqueue(&fila, gerarPeca());

    int opcao;
    do {
        mostrarEstado(&fila, &pilha);
        printf("\nOpcoes disponiveis:\n");
        printf("1\tJogar peca da frente da fila\n");
        printf("2\tEnviar peca da fila para a pilha de reserva\n");
        printf("3\tUsar peca da pilha de reserva\n");
        printf("4\tTrocar peca da frente da fila com o topo da pilha\n");
        printf("5\tTrocar os 3 primeiros da fila com as 3 da pilha\n");
        printf("0\tSair\n");
        printf("\nOpcao escolhida: ");
        if (scanf("%d", &opcao) != 1) break;
        getchar();

        if (opcao == 1) {
            if (filaVazia(&fila)) {
                printf("Fila vazia. Nada para jogar.\n");
            } else {
                Peca jogada = dequeue(&fila);
                printf("Peca jogada: [%c %d]\n", jogada.nome, jogada.id);
                /* gerar nova peca para manter fila cheia, se possível */
                enqueue(&fila, gerarPeca());
            }
        } else if (opcao == 2) {
            if (filaVazia(&fila)) {
                printf("Fila vazia. Nada para reservar.\n");
            } else if (pilhaCheia(&pilha)) {
                printf("Pilha cheia. Nao e possivel reservar.\n");
            } else {
                Peca r = dequeue(&fila);
                push(&pilha, r);
                printf("Peca enviada para reserva: [%c %d]\n", r.nome, r.id);
                enqueue(&fila, gerarPeca());
            }
        } else if (opcao == 3) {
            if (pilhaVazia(&pilha)) {
                printf("Pilha vazia. Nada para usar.\n");
            } else {
                Peca u = pop(&pilha);
                printf("Peca usada da reserva: [%c %d]\n", u.nome, u.id);
            }
        } else if (opcao == 4) {
            trocarFrenteTopo(&fila, &pilha);
        } else if (opcao == 5) {
            trocaTres(&fila, &pilha);
        } else if (opcao == 0) {
            printf("Encerrando programa.\n");
        } else {
            printf("Opcao invalida.\n");
        }

    } while (opcao != 0);

    return 0;
}
