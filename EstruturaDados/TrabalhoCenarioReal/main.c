#include <stdio.h>
#include <stdlib.h>

#define MAX 100

typedef struct {
    int id;
    char cliente[50];
    char descricao[100];
    int prioridade;
    int ordem;
} Chamado;

typedef struct {
    Chamado itens[MAX];
    int inicio;
    int fim;
    int total;
} FilaCircular;

typedef struct NoLista {
    Chamado chamado;
    struct NoLista *proximo;
} NoLista;

typedef struct {
    NoLista *inicio;
    int total;
} ListaOrdenada;

typedef struct {
    Chamado itens[MAX];
    int total;
} MaxHeap;

static void limpar_resto_linha(void) {
    int caractere;
    while ((caractere = getchar()) != '\n' && caractere != EOF) {}
}

static void imprimir_chamado(Chamado chamado) {
    const char *prioridade = "Baixa";
    if (chamado.prioridade == 2) prioridade = "Media";
    if (chamado.prioridade == 3) prioridade = "Alta";

    printf("[%s] ID: %d | Chegada: #%d | Cliente: %s | %s\n",
           prioridade, chamado.id, chamado.ordem, chamado.cliente, chamado.descricao);
}

static void fila_inicializar(FilaCircular *fila) {
    fila->inicio = 0;
    fila->fim = 0;
    fila->total = 0;
}

static int fila_enfileirar(FilaCircular *fila, Chamado chamado) {
    if (fila->total == MAX) return 0;

    fila->itens[fila->fim] = chamado;
    fila->fim = (fila->fim + 1) % MAX;
    fila->total++;
    return 1;
}

static int fila_desenfileirar(FilaCircular *fila, Chamado *chamado) {
    if (fila->total == 0) return 0;

    *chamado = fila->itens[fila->inicio];
    fila->inicio = (fila->inicio + 1) % MAX;
    fila->total--;
    return 1;
}

static void fila_imprimir(FilaCircular *fila) {
    if (fila->total == 0) {
        printf("Fila vazia.\n");
        return;
    }

    int posicao = fila->inicio;
    for (int i = 0; i < fila->total; i++) {
        imprimir_chamado(fila->itens[posicao]);
        posicao = (posicao + 1) % MAX;
    }
}

static void lista_inicializar(ListaOrdenada *lista) {
    lista->inicio = NULL;
    lista->total = 0;
}

static int lista_inserir(ListaOrdenada *lista, Chamado chamado) {
    NoLista *novo = malloc(sizeof(NoLista));
    if (novo == NULL) return 0;

    novo->chamado = chamado;
    novo->proximo = NULL;

    if (lista->inicio == NULL || chamado.prioridade > lista->inicio->chamado.prioridade) {
        novo->proximo = lista->inicio;
        lista->inicio = novo;
    } else {
        NoLista *atual = lista->inicio;
        while (atual->proximo != NULL &&
               atual->proximo->chamado.prioridade >= chamado.prioridade) {
            atual = atual->proximo;
        }
        novo->proximo = atual->proximo;
        atual->proximo = novo;
    }

    lista->total++;
    return 1;
}

static int lista_remover_inicio(ListaOrdenada *lista, Chamado *chamado) {
    if (lista->inicio == NULL) return 0;

    NoLista *removido = lista->inicio;
    *chamado = removido->chamado;
    lista->inicio = removido->proximo;
    free(removido);
    lista->total--;
    return 1;
}

static void lista_imprimir(ListaOrdenada *lista) {
    if (lista->inicio == NULL) {
        printf("Lista vazia.\n");
        return;
    }

    NoLista *atual = lista->inicio;
    while (atual != NULL) {
        imprimir_chamado(atual->chamado);
        atual = atual->proximo;
    }
}

static void lista_liberar(ListaOrdenada *lista) {
    NoLista *atual = lista->inicio;
    while (atual != NULL) {
        NoLista *removido = atual;
        atual = atual->proximo;
        free(removido);
    }
    lista->inicio = NULL;
    lista->total = 0;
}

static int maior_prioridade(Chamado primeiro, Chamado segundo) {
    if (primeiro.prioridade > segundo.prioridade) return 1;
    if (primeiro.prioridade < segundo.prioridade) return 0;
    return primeiro.ordem < segundo.ordem;
}

static void trocar(Chamado *primeiro, Chamado *segundo) {
    Chamado temporario = *primeiro;
    *primeiro = *segundo;
    *segundo = temporario;
}

static void heap_inicializar(MaxHeap *heap) {
    heap->total = 0;
}

static int heap_inserir(MaxHeap *heap, Chamado chamado) {
    if (heap->total == MAX) return 0;

    int posicao = heap->total;
    heap->itens[posicao] = chamado;
    heap->total++;

    while (posicao > 0) {
        int pai = (posicao - 1) / 2;
        if (!maior_prioridade(heap->itens[posicao], heap->itens[pai])) break;
        trocar(&heap->itens[posicao], &heap->itens[pai]);
        posicao = pai;
    }

    return 1;
}

static int heap_extrair_max(MaxHeap *heap, Chamado *chamado) {
    if (heap->total == 0) return 0;

    *chamado = heap->itens[0];
    heap->total--;

    if (heap->total > 0) {
        heap->itens[0] = heap->itens[heap->total];
        int posicao = 0;

        while (1) {
            int esquerda = 2 * posicao + 1;
            int direita = 2 * posicao + 2;
            int maior = posicao;

            if (esquerda < heap->total &&
                maior_prioridade(heap->itens[esquerda], heap->itens[maior])) {
                maior = esquerda;
            }
            if (direita < heap->total &&
                maior_prioridade(heap->itens[direita], heap->itens[maior])) {
                maior = direita;
            }
            if (maior == posicao) break;

            trocar(&heap->itens[posicao], &heap->itens[maior]);
            posicao = maior;
        }
    }

    return 1;
}

static void heap_imprimir(MaxHeap *heap) {
    if (heap->total == 0) {
        printf("Heap vazio.\n");
        return;
    }

    printf("Chamado mais urgente na raiz: ");
    imprimir_chamado(heap->itens[0]);
    for (int i = 0; i < heap->total; i++) {
        printf("Indice %d: ", i);
        imprimir_chamado(heap->itens[i]);
    }
}

static void simular_comparacao(void) {
    Chamado exemplos[5] = {
        {101, "Carlos", "Mouse com defeito", 1, 1},
        {102, "Mariana", "Monitor sem imagem", 2, 2},
        {103, "Roberto", "Servidor principal fora do ar", 3, 3},
        {104, "Fernanda", "Acesso ao sistema", 1, 4},
        {105, "Lucas", "Falha de seguranca no firewall", 3, 5}
    };

    FilaCircular fila;
    ListaOrdenada lista;
    MaxHeap heap;
    fila_inicializar(&fila);
    lista_inicializar(&lista);
    heap_inicializar(&heap);

    for (int i = 0; i < 5; i++) {
        fila_enfileirar(&fila, exemplos[i]);
        lista_inserir(&lista, exemplos[i]);
        heap_inserir(&heap, exemplos[i]);
    }

    Chamado atendido;
    printf("\nATENDIMENTO NA FILA CIRCULAR\n");
    while (fila_desenfileirar(&fila, &atendido)) imprimir_chamado(atendido);

    printf("\nATENDIMENTO NA LISTA ORDENADA\n");
    while (lista_remover_inicio(&lista, &atendido)) imprimir_chamado(atendido);

    printf("\nATENDIMENTO NO MAX-HEAP\n");
    while (heap_extrair_max(&heap, &atendido)) imprimir_chamado(atendido);

    lista_liberar(&lista);
}

int main(void) {
    FilaCircular fila;
    ListaOrdenada lista;
    MaxHeap heap;
    int proximo_id = 1;
    int ordem = 1;
    int opcao;

    fila_inicializar(&fila);
    lista_inicializar(&lista);
    heap_inicializar(&heap);

    do {
        printf("\nSISTEMA DE ATENDIMENTO DE CHAMADOS\n");
        printf("1. Cadastrar chamado\n");
        printf("2. Atender na fila circular\n");
        printf("3. Atender na lista ordenada\n");
        printf("4. Atender no Max-Heap\n");
        printf("5. Mostrar as estruturas\n");
        printf("6. Comparar um exemplo\n");
        printf("0. Sair\n");
        printf("Opcao: ");

        if (scanf("%d", &opcao) != 1) break;

        switch (opcao) {
            case 1: {
                Chamado novo;
                novo.id = proximo_id++;
                novo.ordem = ordem++;

                printf("Nome do cliente: ");
                if (scanf(" %49[^\n]", novo.cliente) != 1) break;
                limpar_resto_linha();

                printf("Descricao do chamado: ");
                if (scanf(" %99[^\n]", novo.descricao) != 1) break;
                limpar_resto_linha();

                printf("Prioridade (1 baixa, 2 media, 3 alta): ");
                if (scanf("%d", &novo.prioridade) != 1) {
                    printf("Prioridade invalida.\n");
                    limpar_resto_linha();
                    break;
                }
                limpar_resto_linha();

                if (novo.prioridade < 1 || novo.prioridade > 3) {
                    printf("Digite uma prioridade de 1 a 3.\n");
                } else if (fila.total == MAX || heap.total == MAX) {
                    printf("Limite de 100 chamados atingido.\n");
                } else if (!lista_inserir(&lista, novo)) {
                    printf("Nao foi possivel cadastrar o chamado.\n");
                } else {
                    fila_enfileirar(&fila, novo);
                    heap_inserir(&heap, novo);
                    printf("Chamado cadastrado nas tres estruturas.\n");
                }
                break;
            }
            case 2: {
                Chamado atendido;
                if (fila_desenfileirar(&fila, &atendido)) imprimir_chamado(atendido);
                else printf("Fila vazia.\n");
                break;
            }
            case 3: {
                Chamado atendido;
                if (lista_remover_inicio(&lista, &atendido)) imprimir_chamado(atendido);
                else printf("Lista vazia.\n");
                break;
            }
            case 4: {
                Chamado atendido;
                if (heap_extrair_max(&heap, &atendido)) imprimir_chamado(atendido);
                else printf("Heap vazio.\n");
                break;
            }
            case 5:
                printf("\nFILA CIRCULAR\n");
                fila_imprimir(&fila);
                printf("\nLISTA ORDENADA\n");
                lista_imprimir(&lista);
                printf("\nMAX-HEAP\n");
                heap_imprimir(&heap);
                break;
            case 6:
                simular_comparacao();
                break;
            case 0:
                break;
            default:
                printf("Opcao invalida.\n");
        }
    } while (opcao != 0);

    lista_liberar(&lista);
    return 0;
}
