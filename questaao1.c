#include <stdio.h>;
#include <string.h>;

struct bloco {
    char estado;
    int i;
    int f;
    struct bloco *prox;
    struct bloco *ant;
};
typedef struct bloco Bloco;

//espacos da memoria 1 a 20; 
int espacos[20] = {
    1, 2, 3, 4, 5, 6, 7, 8, 9, 10,
    11, 12, 13, 14, 15, 16, 17, 18, 19, 20
};

void imprimirEspacos(){
    for (int i = 0; i < 20; i++){
        printf("%d ;", espacos[i]);
    }
    printf("\n");
}
void imprimirBlocos(Bloco **lb) {
    if (*lb == NULL) {
        printf("Lista vazia!\n");
        return;
    }
    Bloco *aux = *lb;
    while (aux != NULL) {
        printf("\nBloco: \n");
        printf("Inicio: %d\n", aux->i);
        printf("Fim: %d\n", aux->f);
        printf("Estado: %c\n", aux->estado);
        printf("-------------------\n");
        aux = aux->prox;
    }
}
int validacao(int i, int f) {
    int c = 0;
    int cv = 0;
    for (int endereco = i; endereco <= f; endereco++) {
        for (int e = 0; e < 20; e++) {
            if (espacos[e] == endereco) {
                cv++;
            }
        }
        c++;
    }
    if (c != cv) {
        return 0;
    }
    return 1;
}
int util(int i, int f){
    int c = 0;
    int cv = 0;
    for(i; i <= f; i++){
        for(int e = 0; e < 20; e++){
            if(espacos[e] == i){
                cv++;
            }
        }
        c ++;

    }
    if(cv != 0) return 0;
    return 1;
}
int dividir(Bloco *aux, int v) {
    if (v <= aux->i || v > aux->f) {
        return 1; // Não precisa dividir
    }
    Bloco *novo = malloc(sizeof(*novo));
    if (novo == NULL) {
        return 0;
    }
    novo->estado = aux->estado;
    novo->i = v;
    novo->f = aux->f;
    novo->prox = aux->prox;
    novo->ant = aux;
    if (aux->prox != NULL) {
        aux->prox->ant = novo;
    }
    aux->prox = novo;
    aux->f = v - 1;
    return 1;
}

void verificarEstado(Bloco **lb) {
    Bloco *aux = *lb;
    while (aux != NULL && aux->prox != NULL) {
        if (aux->estado == aux->prox->estado) {
            Bloco *remover = aux->prox;
            aux->f = remover->f;
            aux->prox = remover->prox;
            if (remover->prox != NULL) {
                remover->prox->ant = aux;
            }

            free(remover);
        } else {
            aux = aux->prox;
        }
    }
}
Bloco *buscar(Bloco *lb, int e) {
    Bloco *aux = lb;
    while (aux != NULL) {
        if (aux->i <= e && e <= aux->f) {
            return aux;
        }
        aux = aux->prox;
    }
    return NULL;
}
void editar(Bloco **lb, int max) {
    int i, f;
    char estado;
    printf("Digite o endereco inicial:\n");
    scanf("%d", &i);
    printf("Digite o endereco final:\n");
    scanf("%d", &f);
    if (!(i >= 1 && i <= f && f <= max)) {
        printf("Valores invalidos!\n");
        return;
    }
    printf("Digite o estado do bloco (L ou O):\n");
    scanf(" %c", &estado);
    if (estado != 'O' && estado != 'L') {
        printf("Estado invalido!\n");
        return;
    }
    Bloco *aux = buscar(*lb, i);
    if (aux == NULL) {
        printf("Endereco nao encontrado!\n");
        return;}
    if (!dividir(aux, i)) {
        printf("Erro ao dividir bloco!\n");
        return;}
    if (f < max) {
        aux = buscar(*lb, f + 1);
        if (aux == NULL) {
            printf("Endereco nao encontrado!\n");
            return;
        }
        if (!dividir(aux, f + 1)) {
            printf("Erro ao dividir bloco!\n");
            return;
        }
    }
    aux = buscar(*lb, i);
    while (aux != NULL && aux->i <= f) {
        aux->estado = estado;
        aux = aux->prox;
    }
    verificarEstado(lb);
    printf("Alteracao realizada!\n");
    imprimirBlocos(lb);
}
void adicionarBloco(Bloco **lb, int max) {
    int i, f;
    char estado;
    printf("Digite o endereco inicial:\n");
    scanf("%d", &i);
    printf("Digite o endereco final:\n");
    scanf("%d", &f);
    if (i > f || i < 1 || f > max) {
        printf("Intervalo invalido!\n");
        return;
    }
    if (validacao(i, f) == 0) {
        printf("Enderecos nao disponiveis!\n");
        return;
    }
    if(*lb != NULL){
        if((*lb)->estado == 'L' ){
            estado = 'O';
        }else{
            estado = 'L';
        }
    }else{
        printf("Digite o estado do bloco (L ou O):\n");
        scanf(" %c", &estado);
    }
    if (estado != 'L' && estado != 'O') {
        printf("Estado invalido!\n");
        return;
    }
    Bloco *novo = malloc(sizeof(*novo));
    if (novo == NULL) {
        printf("Erro ao alocar memoria!\n");
        return;
    }
    novo->i = i;
    novo->f = f;
    novo->estado = estado;
    novo->prox = NULL;
    novo->ant = NULL;
    if (*lb == NULL) {
        *lb = novo;
    } else {
        Bloco *aux = *lb;
        while (aux->prox != NULL) {
            aux = aux->prox;
        }
        aux->prox = novo;
        novo->ant = aux;
    }
}

int main() {
    Bloco *blocos = NULL;
    int sair = 0;
    int op;
    while (sair != 1) {
        printf("\nMENU\n");
        printf("1 - Adicionar\n");
        printf("2 - Imprimir blocos\n");
        printf("3 - Imprimir espacos livres\n");
        printf("4 - Editar\n");
        printf("0 - Sair\n");
        scanf("%d", &op);
        printf("\n");
        if (op == 0) {break;}
        if (op == 1) {
            printf("Adicionando...\n");
            adicionarBloco(&blocos, 20);}
        if (op == 2) {
            printf("imprimindo... \n");
            imprimirBlocos(&blocos);}
        if (op == 3) {
            printf("imprimindo espacos...\n");
            imprimirEspacos();}
        if (op == 4) {
            printf("editando...\n");
            editar(&blocos, 20);}
    }

    return 0;
}
