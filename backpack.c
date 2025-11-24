#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Definições de constantes
#define MAX_ITENS 10
#define MAX_COMPONENTES 20

// Estruturas para todos os níveis
typedef struct {
    char nome[30];
    char tipo[20];
    int quantidade;
} Item;

typedef struct No {
    Item dados;
    struct No* proximo;
} No;

typedef struct {
    char nome[30];
    char tipo[20];
    int prioridade;
} Componente;

// Variáveis globais
Item mochila[MAX_ITENS];
Componente componentes[MAX_COMPONENTES];
No* lista = NULL;
int totalItens = 0;
int totalComponentes = 0;
int comparacoes = 0;
int comparacoesOrdenacao = 0;
clock_t inicio, fim;

// Protótipos de funções
void limparBuffer();
void exibirMenuPrincipal();

// Nível 1
void exibirMenuNivel1();
void inserirItem();
void removerItem();
void listarItens();
void buscarItem();

// Nível 2
void exibirMenuNivel2();
void inserirItemVetor();
void removerItemVetor();
void ordenarVetor();
int buscarSequencialVetor(char nome[]);
int buscarBinariaVetor(char nome[]);
void inserirListaEncadeada();
void removerListaEncadeada();
No* buscarListaEncadeada(char nome[]);
void listarListaEncadeada();
void liberarLista();
void bubbleSort(Item vetor[], int n);

// Nível 3
void exibirMenuNivel3();
void cadastrarComponente();
void bubbleSortNome(Componente arr[], int n);
void insertionSortTipo(Componente arr[], int n);
void selectionSortPrioridade(Componente arr[], int n);
int buscaBinariaPorNome(Componente arr[], int n, char nome[]);
void mostrarComponentes();
double medirTempo(void (*algoritmo)(Componente[], int), Componente arr[], int n);

/**
 * Limpa o buffer de entrada
 */
void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// ==================== IMPLEMENTAÇÃO DO NÍVEL 1 ====================

void inserirItem() {
    if (totalItens >= MAX_ITENS) {
        printf("\nERRO: Mochila cheia! Nao e possivel adicionar mais itens.\n");
        return;
    }
    
    printf("\n=== ADICIONAR NOVO ITEM ===\n");
    
    printf("Nome do item (max 29 caracteres): ");
    fgets(mochila[totalItens].nome, 30, stdin);
    mochila[totalItens].nome[strcspn(mochila[totalItens].nome, "\n")] = '\0';
    
    printf("Tipo (arma, municao, cura, ferramenta): ");
    fgets(mochila[totalItens].tipo, 20, stdin);
    mochila[totalItens].tipo[strcspn(mochila[totalItens].tipo, "\n")] = '\0';
    
    printf("Quantidade: ");
    scanf("%d", &mochila[totalItens].quantidade);
    limparBuffer();
    
    totalItens++;
    printf("SUCESSO: Item adicionado com sucesso!\n");
}

void removerItem() {
    if (totalItens == 0) {
        printf("\nERRO: Mochila vazia! Nao ha itens para remover.\n");
        return;
    }
    
    char nomeBusca[30];
    printf("\n=== REMOVER ITEM ===\n");
    printf("Nome do item a remover: ");
    fgets(nomeBusca, 30, stdin);
    nomeBusca[strcspn(nomeBusca, "\n")] = '\0';
    
    int encontrado = 0;
    for (int i = 0; i < totalItens; i++) {
        if (strcmp(mochila[i].nome, nomeBusca) == 0) {
            for (int j = i; j < totalItens - 1; j++) {
                mochila[j] = mochila[j + 1];
            }
            totalItens--;
            encontrado = 1;
            printf("SUCESSO: Item '%s' removido com sucesso!\n", nomeBusca);
            break;
        }
    }
    
    if (!encontrado) {
        printf("ERRO: Item '%s' nao encontrado na mochila.\n", nomeBusca);
    }
}

void listarItens() {
    if (totalItens == 0) {
        printf("\nMochila vazia!\n");
        return;
    }
    
    printf("\n=== ITENS NA MOCHILA (%d/%d) ===\n", totalItens, MAX_ITENS);
    printf("%-30s %-20s %-10s\n", "NOME", "TIPO", "QUANTIDADE");
    printf("------------------------------------------------------------\n");
    
    for (int i = 0; i < totalItens; i++) {
        printf("%-30s %-20s %-10d\n", 
               mochila[i].nome, mochila[i].tipo, mochila[i].quantidade);
    }
}

void buscarItem() {
    if (totalItens == 0) {
        printf("\nERRO: Mochila vazia! Nao ha itens para buscar.\n");
        return;
    }
    
    char nomeBusca[30];
    printf("\n=== BUSCAR ITEM ===\n");
    printf("Nome do item a buscar: ");
    fgets(nomeBusca, 30, stdin);
    nomeBusca[strcspn(nomeBusca, "\n")] = '\0';
    
    int encontrado = 0;
    for (int i = 0; i < totalItens; i++) {
        if (strcmp(mochila[i].nome, nomeBusca) == 0) {
            printf("\nSUCESSO: Item encontrado:\n");
            printf("Nome: %s\n", mochila[i].nome);
            printf("Tipo: %s\n", mochila[i].tipo);
            printf("Quantidade: %d\n", mochila[i].quantidade);
            encontrado = 1;
            break;
        }
    }
    
    if (!encontrado) {
        printf("ERRO: Item '%s' nao encontrado na mochila.\n", nomeBusca);
    }
}

void exibirMenuNivel1() {
    int opcao;
    
    do {
        printf("\nSISTEMA DE INVENTARIO - NIVEL 1\n");
        printf("=====================================\n");
        printf("1. Adicionar item\n");
        printf("2. Remover item\n");
        printf("3. Listar todos os itens\n");
        printf("4. Buscar item\n");
        printf("5. Voltar ao menu principal\n");
        printf("=====================================\n");
        printf("Escolha uma opcao (1-5): ");
        
        scanf("%d", &opcao);
        limparBuffer();
        
        switch (opcao) {
            case 1: inserirItem(); break;
            case 2: removerItem(); break;
            case 3: listarItens(); break;
            case 4: buscarItem(); break;
            case 5: printf("\nVoltando ao menu principal...\n"); break;
            default: printf("\nERRO: Opcao invalida! Tente novamente.\n");
        }
        
        if (opcao != 5) {
            printf("\nPressione Enter para continuar...");
            getchar();
        }
    } while (opcao != 5);
}

// ==================== IMPLEMENTAÇÃO DO NÍVEL 2 ====================

void bubbleSort(Item vetor[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (strcmp(vetor[j].nome, vetor[j + 1].nome) > 0) {
                Item temp = vetor[j];
                vetor[j] = vetor[j + 1];
                vetor[j + 1] = temp;
            }
        }
    }
}

int buscarSequencialVetor(char nome[]) {
    comparacoes = 0;
    for (int i = 0; i < totalItens; i++) {
        comparacoes++;
        if (strcmp(mochila[i].nome, nome) == 0) {
            return i;
        }
    }
    return -1;
}

int buscarBinariaVetor(char nome[]) {
    comparacoes = 0;
    int esquerda = 0, direita = totalItens - 1;
    
    while (esquerda <= direita) {
        int meio = (esquerda + direita) / 2;
        comparacoes++;
        
        int cmp = strcmp(mochila[meio].nome, nome);
        
        if (cmp == 0) return meio;
        if (cmp < 0) esquerda = meio + 1;
        else direita = meio - 1;
    }
    return -1;
}

void inserirListaEncadeada() {
    if (totalItens >= MAX_ITENS) {
        printf("\nERRO: Mochila cheia!\n");
        return;
    }
    
    No* novoNo = (No*)malloc(sizeof(No));
    if (!novoNo) {
        printf("\nERRO: Erro de alocacao de memoria!\n");
        return;
    }
    
    printf("\n=== ADICIONAR ITEM (LISTA ENCADEADA) ===\n");
    
    printf("Nome do item: ");
    fgets(novoNo->dados.nome, 30, stdin);
    novoNo->dados.nome[strcspn(novoNo->dados.nome, "\n")] = '\0';
    
    printf("Tipo: ");
    fgets(novoNo->dados.tipo, 20, stdin);
    novoNo->dados.tipo[strcspn(novoNo->dados.tipo, "\n")] = '\0';
    
    printf("Quantidade: ");
    scanf("%d", &novoNo->dados.quantidade);
    limparBuffer();
    
    novoNo->proximo = lista;
    lista = novoNo;
    totalItens++;
    
    printf("SUCESSO: Item adicionado com sucesso!\n");
}

No* buscarListaEncadeada(char nome[]) {
    comparacoes = 0;
    No* atual = lista;
    
    while (atual != NULL) {
        comparacoes++;
        if (strcmp(atual->dados.nome, nome) == 0) {
            return atual;
        }
        atual = atual->proximo;
    }
    return NULL;
}

void removerListaEncadeada() {
    if (lista == NULL) {
        printf("\nERRO: Lista vazia!\n");
        return;
    }
    
    char nomeBusca[30];
    printf("\n=== REMOVER ITEM (LISTA ENCADEADA) ===\n");
    printf("Nome do item a remover: ");
    fgets(nomeBusca, 30, stdin);
    nomeBusca[strcspn(nomeBusca, "\n")] = '\0';
    
    No* atual = lista;
    No* anterior = NULL;
    
    while (atual != NULL) {
        if (strcmp(atual->dados.nome, nomeBusca) == 0) {
            if (anterior == NULL) {
                lista = atual->proximo;
            } else {
                anterior->proximo = atual->proximo;
            }
            free(atual);
            totalItens--;
            printf("SUCESSO: Item removido com sucesso!\n");
            return;
        }
        anterior = atual;
        atual = atual->proximo;
    }
    
    printf("ERRO: Item nao encontrado!\n");
}

void listarListaEncadeada() {
    if (lista == NULL) {
        printf("\nLista vazia!\n");
        return;
    }
    
    printf("\n=== ITENS NA LISTA ENCADEADA ===\n");
    No* atual = lista;
    int pos = 1;
    
    while (atual != NULL) {
        printf("%d. %s (%s) - Quantidade: %d\n", 
               pos++, atual->dados.nome, atual->dados.tipo, atual->dados.quantidade);
        atual = atual->proximo;
    }
}

void liberarLista() {
    No* atual = lista;
    while (atual != NULL) {
        No* proximo = atual->proximo;
        free(atual);
        atual = proximo;
    }
    lista = NULL;
}

void exibirMenuNivel2() {
    int opcao, subOpcao;
    char nomeBusca[30];
    
    do {
        printf("\nCOMPARACAO DE ESTRUTURAS - NIVEL 2\n");
        printf("========================================\n");
        printf("1. Trabalhar com VETOR\n");
        printf("2. Trabalhar com LISTA ENCADEADA\n");
        printf("3. Comparar desempenho de busca\n");
        printf("4. Voltar ao menu principal\n");
        printf("========================================\n");
        printf("Escolha uma opcao (1-4): ");
        
        scanf("%d", &opcao);
        limparBuffer();
        
        switch (opcao) {
            case 1:
                printf("\nTRABALHANDO COM VETOR\n");
                printf("1. Adicionar item\n");
                printf("2. Remover item\n");
                printf("3. Listar itens\n");
                printf("4. Ordenar itens (Bubble Sort)\n");
                printf("5. Busca sequencial\n");
                printf("6. Busca binaria (apos ordenar)\n");
                printf("Escolha: ");
                scanf("%d", &subOpcao);
                limparBuffer();
                
                switch (subOpcao) {
                    case 1: inserirItem(); break;
                    case 2: removerItem(); break;
                    case 3: listarItens(); break;
                    case 4: 
                        bubbleSort(mochila, totalItens);
                        printf("SUCESSO: Vetor ordenado com Bubble Sort!\n");
                        break;
                    case 5:
                        printf("Nome para busca: ");
                        fgets(nomeBusca, 30, stdin);
                        nomeBusca[strcspn(nomeBusca, "\n")] = '\0';
                        int pos = buscarSequencialVetor(nomeBusca);
                        if (pos != -1) {
                            printf("SUCESSO: Item encontrado na posicao %d (%d comparacoes)\n", pos, comparacoes);
                        } else {
                            printf("ERRO: Item nao encontrado (%d comparacoes)\n", comparacoes);
                        }
                        break;
                    case 6:
                        printf("Nome para busca: ");
                        fgets(nomeBusca, 30, stdin);
                        nomeBusca[strcspn(nomeBusca, "\n")] = '\0';
                        pos = buscarBinariaVetor(nomeBusca);
                        if (pos != -1) {
                            printf("SUCESSO: Item encontrado na posicao %d (%d comparacoes)\n", pos, comparacoes);
                        } else {
                            printf("ERRO: Item nao encontrado (%d comparacoes)\n", comparacoes);
                        }
                        break;
                    default: printf("ERRO: Opcao invalida!\n");
                }
                break;
                
            case 2:
                printf("\nTRABALHANDO COM LISTA ENCADEADA\n");
                printf("1. Adicionar item\n");
                printf("2. Remover item\n");
                printf("3. Listar itens\n");
                printf("4. Buscar item\n");
                printf("Escolha: ");
                scanf("%d", &subOpcao);
                limparBuffer();
                
                switch (subOpcao) {
                    case 1: inserirListaEncadeada(); break;
                    case 2: removerListaEncadeada(); break;
                    case 3: listarListaEncadeada(); break;
                    case 4:
                        printf("Nome para busca: ");
                        fgets(nomeBusca, 30, stdin);
                        nomeBusca[strcspn(nomeBusca, "\n")] = '\0';
                        No* encontrado = buscarListaEncadeada(nomeBusca);
                        if (encontrado) {
                            printf("SUCESSO: Item encontrado (%d comparacoes)\n", comparacoes);
                        } else {
                            printf("ERRO: Item nao encontrado (%d comparacoes)\n", comparacoes);
                        }
                        break;
                    default: printf("ERRO: Opcao invalida!\n");
                }
                break;
                
            case 3:
                if (totalItens > 0) {
                    printf("\nCOMPARACAO DE DESEMPENHO\n");
                    
                    printf("Busca sequencial no vetor: ");
                    int posSeq = buscarSequencialVetor(mochila[0].nome);
                    printf("%d comparacoes\n", comparacoes);
                    
                    bubbleSort(mochila, totalItens);
                    printf("Busca binaria no vetor (ordenado): ");
                    int posBin = buscarBinariaVetor(mochila[0].nome);
                    printf("%d comparacoes\n", comparacoes);
                    
                    printf("Busca na lista encadeada: ");
                    No* encontradoLista = buscarListaEncadeada(mochila[0].nome);
                    printf("%d comparacoes\n", comparacoes);
                } else {
                    printf("ERRO: Nao ha itens para comparar!\n");
                }
                break;
                
            case 4: 
                liberarLista();
                printf("\nVoltando ao menu principal...\n");
                break;
                
            default: printf("ERRO: Opcao invalida!\n");
        }
        
        if (opcao != 4) {
            printf("\nPressione Enter para continuar...");
            getchar();
        }
    } while (opcao != 4);
}

// ==================== IMPLEMENTAÇÃO DO NÍVEL 3 ====================

void cadastrarComponente() {
    if (totalComponentes >= MAX_COMPONENTES) {
        printf("\nERRO: Limite de componentes atingido!\n");
        return;
    }
    
    printf("\n=== CADASTRAR COMPONENTE ===\n");
    
    printf("Nome do componente: ");
    fgets(componentes[totalComponentes].nome, 30, stdin);
    componentes[totalComponentes].nome[strcspn(componentes[totalComponentes].nome, "\n")] = '\0';
    
    printf("Tipo (controle, suporte, propulsao): ");
    fgets(componentes[totalComponentes].tipo, 20, stdin);
    componentes[totalComponentes].tipo[strcspn(componentes[totalComponentes].tipo, "\n")] = '\0';
    
    printf("Prioridade (1-10): ");
    scanf("%d", &componentes[totalComponentes].prioridade);
    limparBuffer();
    
    totalComponentes++;
    printf("SUCESSO: Componente cadastrado com sucesso!\n");
}

void bubbleSortNome(Componente arr[], int n) {
    comparacoesOrdenacao = 0;
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            comparacoesOrdenacao++;
            if (strcmp(arr[j].nome, arr[j + 1].nome) > 0) {
                Componente temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void insertionSortTipo(Componente arr[], int n) {
    comparacoesOrdenacao = 0;
    for (int i = 1; i < n; i++) {
        Componente key = arr[i];
        int j = i - 1;
        
        while (j >= 0 && strcmp(arr[j].tipo, key.tipo) > 0) {
            comparacoesOrdenacao++;
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}

void selectionSortPrioridade(Componente arr[], int n) {
    comparacoesOrdenacao = 0;
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++) {
            comparacoesOrdenacao++;
            if (arr[j].prioridade < arr[minIdx].prioridade) {
                minIdx = j;
            }
        }
        Componente temp = arr[minIdx];
        arr[minIdx] = arr[i];
        arr[i] = temp;
    }
}

int buscaBinariaPorNome(Componente arr[], int n, char nome[]) {
    int esquerda = 0, direita = n - 1;
    comparacoes = 0;
    
    while (esquerda <= direita) {
        int meio = esquerda + (direita - esquerda) / 2;
        comparacoes++;
        
        int cmp = strcmp(arr[meio].nome, nome);
        
        if (cmp == 0) return meio;
        if (cmp < 0) esquerda = meio + 1;
        else direita = meio - 1;
    }
    return -1;
}

void mostrarComponentes() {
    if (totalComponentes == 0) {
        printf("\nNenhum componente cadastrado!\n");
        return;
    }
    
    printf("\n=== COMPONENTES CADASTRADOS (%d/%d) ===\n", totalComponentes, MAX_COMPONENTES);
    printf("%-30s %-20s %-10s\n", "NOME", "TIPO", "PRIORIDADE");
    printf("------------------------------------------------------------\n");
    
    for (int i = 0; i < totalComponentes; i++) {
        printf("%-30s %-20s %-10d\n", 
               componentes[i].nome, componentes[i].tipo, componentes[i].prioridade);
    }
}

double medirTempo(void (*algoritmo)(Componente[], int), Componente arr[], int n) {
    inicio = clock();
    algoritmo(arr, n);
    fim = clock();
    return ((double)(fim - inicio)) / CLOCKS_PER_SEC;
}

void exibirMenuNivel3() {
    int opcao;
    char nomeBusca[30];
    
    do {
        printf("\nSISTEMA DE MONTAGEM DA TORRE - NIVEL 3\n");
        printf("============================================\n");
        printf("1. Cadastrar componente\n");
        printf("2. Mostrar componentes\n");
        printf("3. Ordenar por NOME (Bubble Sort)\n");
        printf("4. Ordenar por TIPO (Insertion Sort)\n");
        printf("5. Ordenar por PRIORIDADE (Selection Sort)\n");
        printf("6. Buscar componente por nome (Busca Binaria)\n");
        printf("7. Voltar ao menu principal\n");
        printf("============================================\n");
        printf("Escolha uma opcao (1-7): ");
        
        scanf("%d", &opcao);
        limparBuffer();
        
        switch (opcao) {
            case 1: cadastrarComponente(); break;
            case 2: mostrarComponentes(); break;
            case 3: 
                printf("\nOrdenando por NOME (Bubble Sort)...\n");
                comparacoesOrdenacao = 0;
                double tempo = medirTempo(bubbleSortNome, componentes, totalComponentes);
                printf("SUCESSO: Ordenacao concluida!\n");
                printf("ESTATISTICAS: Comparacoes: %d | Tempo: %.6f segundos\n", comparacoesOrdenacao, tempo);
                break;
            case 4:
                printf("\nOrdenando por TIPO (Insertion Sort)...\n");
                comparacoesOrdenacao = 0;
                tempo = medirTempo(insertionSortTipo, componentes, totalComponentes);
                printf("SUCESSO: Ordenacao concluida!\n");
                printf("ESTATISTICAS: Comparacoes: %d | Tempo: %.6f segundos\n", comparacoesOrdenacao, tempo);
                break;
            case 5:
                printf("\nOrdenando por PRIORIDADE (Selection Sort)...\n");
                comparacoesOrdenacao = 0;
                tempo = medirTempo(selectionSortPrioridade, componentes, totalComponentes);
                printf("SUCESSO: Ordenacao concluida!\n");
                printf("ESTATISTICAS: Comparacoes: %d | Tempo: %.6f segundos\n", comparacoesOrdenacao, tempo);
                break;
            case 6:
                if (totalComponentes == 0) {
                    printf("ERRO: Nenhum componente para buscar!\n");
                    break;
                }
                printf("Nome do componente a buscar: ");
                fgets(nomeBusca, 30, stdin);
                nomeBusca[strcspn(nomeBusca, "\n")] = '\0';
                
                bubbleSortNome(componentes, totalComponentes);
                int pos = buscaBinariaPorNome(componentes, totalComponentes, nomeBusca);
                
                if (pos != -1) {
                    printf("SUCESSO: Componente encontrado na posicao %d!\n", pos);
                    printf("ESTATISTICAS: Comparacoes na busca: %d\n", comparacoes);
                } else {
                    printf("ERRO: Componente nao encontrado!\n");
                }
                break;
            case 7: printf("\nVoltando ao menu principal...\n"); break;
            default: printf("ERRO: Opcao invalida!\n");
        }
        
        if (opcao != 7) {
            printf("\nPressione Enter para continuar...");
            getchar();
        }
    } while (opcao != 7);
}

// ==================== FUNÇÃO PRINCIPAL ====================

void exibirMenuPrincipal() {
    int opcao;
    
    do {
        printf("\nSISTEMA DE INVENTARIO - PROJETO COMPLETO\n");
        printf("=============================================\n");
        printf("1. Nivel 1: Sistema Basico de Inventario\n");
        printf("2. Nivel 2: Comparacao Vetor vs Lista Encadeada\n");
        printf("3. Nivel 3: Sistema Avancado com Multiplos Algoritmos\n");
        printf("4. Sair\n");
        printf("=============================================\n");
        printf("Escolha uma opcao (1-4): ");
        
        if (scanf("%d", &opcao) != 1) {
            printf("ERRO: Entrada invalida!\n");
            limparBuffer();
            continue;
        }
        limparBuffer();
        
        switch (opcao) {
            case 1: exibirMenuNivel1(); break;
            case 2: exibirMenuNivel2(); break;
            case 3: exibirMenuNivel3(); break;
            case 4: 
                liberarLista();
                printf("\nObrigado por usar o sistema! Encerrando...\n");
                break;
            default: printf("ERRO: Opcao invalida! Tente novamente.\n");
        }
    } while (opcao != 4);
}

int main() {
    printf("Bem-vindo ao Sistema de Inventario para Jogos de Sobrevivencia!\n");
    printf("Desenvolvido por: Especialista em C\n");
    printf("==============================================================\n");
    
    exibirMenuPrincipal();
    
    return 0;
}
