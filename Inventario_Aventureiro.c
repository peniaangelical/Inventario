#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_ITENS 10

// ==============================
// Estrutura que representa um item
// ==============================
typedef struct {
    char nome[30];
    char tipo[20];
    int quantidade;
} Item;

// ==============================
// Protótipos das funções
// ==============================
void inserirItem(Item mochila[], int *total);
void removerItem(Item mochila[], int *total);
void listarItens(Item mochila[], int total);
void buscarItem(Item mochila[], int total);
int encontrarItemPorNome(Item mochila[], int total, char nome[]);

// ==============================
// Função principal
// ==============================
int main() {
    Item mochila[MAX_ITENS];
    int total = 0;
    int opcao;

    do {
        printf("\n======= MOCHILA DE LOOT =======\n");
        printf("1. Cadastrar item\n");
        printf("2. Remover item\n");
        printf("3. Listar itens\n");
        printf("4. Buscar item por nome\n");
        printf("0. Sair\n");
        printf("Escolha uma opcao: ");
        scanf("%d", &opcao);
        getchar(); // limpar buffer

        switch(opcao) {
            case 1:
                inserirItem(mochila, &total);
                break;
            case 2:
                removerItem(mochila, &total);
                break;
            case 3:
                listarItens(mochila, total);
                break;
            case 4:
                buscarItem(mochila, total);
                break;
            case 0:
                printf("Saindo do sistema de inventario...\n");
                break;
            default:
                printf("Opcao invalida! Tente novamente.\n");
        }
    } while(opcao != 0);

    return 0;
}

// ==============================
// Função: Inserir novo item
// ==============================
void inserirItem(Item mochila[], int *total) {
    if (*total >= MAX_ITENS) {
        printf("A mochila esta cheia! Nao e possivel adicionar mais itens.\n");
        return;
    }

    Item novo;
    printf("\nDigite o nome do item: ");
    fgets(novo.nome, sizeof(novo.nome), stdin);
    novo.nome[strcspn(novo.nome, "\n")] = '\0'; // remove '\n'

    printf("Digite o tipo do item (arma, municao, cura, etc.): ");
    fgets(novo.tipo, sizeof(novo.tipo), stdin);
    novo.tipo[strcspn(novo.tipo, "\n")] = '\0';

    printf("Digite a quantidade: ");
    scanf("%d", &novo.quantidade);
    getchar();

    mochila[*total] = novo;
    (*total)++;

    printf("Item adicionado com sucesso!\n");
    listarItens(mochila, *total);
}

// ==============================
// Função: Remover item
// ==============================
void removerItem(Item mochila[], int *total) {
    if (*total == 0) {
        printf("A mochila esta vazia! Nada a remover.\n");
        return;
    }

    char nomeRemover[30];
    printf("\nDigite o nome do item que deseja remover: ");
    fgets(nomeRemover, sizeof(nomeRemover), stdin);
    nomeRemover[strcspn(nomeRemover, "\n")] = '\0';

    int pos = encontrarItemPorNome(mochila, *total, nomeRemover);
    if (pos == -1) {
        printf("Item nao encontrado!\n");
        return;
    }

    // desloca os itens à esquerda
    for (int i = pos; i < *total - 1; i++) {
        mochila[i] = mochila[i + 1];
    }
    (*total)--;

    printf("Item removido com sucesso!\n");
    listarItens(mochila, *total);
}

// ==============================
// Função: Listar itens
// ==============================
void listarItens(Item mochila[], int total) {
    printf("\n======= ITENS NA MOCHILA =======\n");
    if (total == 0) {
        printf("Nenhum item cadastrado.\n");
        return;
    }

    for (int i = 0; i < total; i++) {
        printf("%d) Nome: %s | Tipo: %s | Quantidade: %d\n",
               i + 1, mochila[i].nome, mochila[i].tipo, mochila[i].quantidade);
    }
    printf("================================\n");
}

// ==============================
// Função: Buscar item
// ==============================
void buscarItem(Item mochila[], int total) {
    if (total == 0) {
        printf("A mochila esta vazia!\n");
        return;
    }

    char nomeBusca[30];
    printf("\nDigite o nome do item que deseja buscar: ");
    fgets(nomeBusca, sizeof(nomeBusca), stdin);
    nomeBusca[strcspn(nomeBusca, "\n")] = '\0';

    int pos = encontrarItemPorNome(mochila, total, nomeBusca);
    if (pos == -1) {
        printf("Item nao encontrado!\n");
    } else {
        printf("Item encontrado!\n");
        printf("Nome: %s | Tipo: %s | Quantidade: %d\n",
               mochila[pos].nome, mochila[pos].tipo, mochila[pos].quantidade);
    }
}

// ==============================
// Função auxiliar: Busca sequencial
// ==============================
int encontrarItemPorNome(Item mochila[], int total, char nome[]) {
    for (int i = 0; i < total; i++) {
        if (strcmp(mochila[i].nome, nome) == 0) {
            return i;
        }
    }
    return -1;
}
