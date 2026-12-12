#include <stdio.h>
#include <stdlib.h>

struct termo {
    int coeficiente;
    int x;
    int y;
    int z;

    struct termo *prox;
};
typedef struct termo Termo;

struct polinomio {
    Termo *termos;
    int i;
    struct polinomio *prox;
};
typedef struct polinomio Polinomio;
// Adicionar

void inserirTermo(Termo **lista) {
    Termo *novo = malloc(sizeof(*novo));
    if (novo == NULL) {
        printf("Erro ao alocar memoria!\n");
        return;
    }
    printf("Digite o coeficiente: ");
    if (scanf("%d", &novo->coeficiente) != 1) {
        free(novo);
        return;
    }
    printf("Digite o expoente de X: ");
    if (scanf("%d", &novo->x) != 1) {
        free(novo);
        return;
    }
    printf("Digite o expoente de Y: ");
    if (scanf("%d", &novo->y) != 1) {
        free(novo);
        return;
    }
    printf("Digite o expoente de Z: ");
    if (scanf("%d", &novo->z) != 1) {
        free(novo);
        return;
    }


    if (*lista == NULL) {
        novo->prox = novo;
        *lista = novo;
    } else {
        Termo *atual = *lista;
        while (atual->prox != *lista) {
            atual = atual->prox;
        }
        atual->prox = novo;
        novo->prox = *lista;
    }
}


void cadastrarPolinomio(Polinomio **lista, int codigo) {
    Polinomio *novo = malloc(sizeof(*novo));
    if (novo == NULL) {
        printf("Erro ao alocar memoria!\n");
        return;
    }
    novo->termos = NULL;
    novo->i = codigo;
    novo->prox = NULL;
    int quantidade;


    printf("Quantos termos possui o polinomio? ");
    if (scanf("%d", &quantidade) != 1 || quantidade < 0) {
        printf("Quantidade invalida!\n");
        free(novo);
        return;
    }
    for (int i = 0; i < quantidade; i++) {
        printf("\nTermo %d:\n", i + 1);
        inserirTermo(&novo->termos);
    }
    if (*lista == NULL) {
        *lista = novo;
    } else {
        Polinomio *atual = *lista;
        while (atual->prox != NULL) {
            atual = atual->prox;
        }
        atual->prox = novo;
    }
    printf("\nPolinomio cadastrado!\n");
}



// Impressão
void imprimirPolinomio(Polinomio *lista, int codigo) {
    Polinomio *atual = lista;
    while (atual != NULL) {
        if (atual->i == codigo) {
            Termo *termoAtual = atual->termos;

            if (termoAtual == NULL) {
                printf("Polinomio vazio!\n");
                return;
            }
            do {
                printf("%d x^%d y^%d z^%d\n",
                    termoAtual->coeficiente,
                    termoAtual->x,
                    termoAtual->y,
                    termoAtual->z
                );
                termoAtual = termoAtual->prox;
            } while (termoAtual != atual->termos);
            return;
        }
        atual = atual->prox;
    }
    printf("Polinomio nao encontrado!\n");
}

double potencia(double base, int exp) {
    double res = 1.0;
    for (int i = 0; i < exp; i++) {
        res *= base;
    }
    return res;
}

double avaliarPolinomio(Polinomio *lista, int codigo) {
    double resultado = 0;
    if (lista == NULL) {
        printf("Lista vazia!\n");
        return 0;
    }
    Polinomio *atual = lista;
    while (atual != NULL) {
        if (atual->i == codigo) {
            double x, y, z;
            printf("Digite o valor de X: ");
            if (scanf("%lf", &x) != 1) return 0;
            printf("Digite o valor de Y: ");
            if (scanf("%lf", &y) != 1) return 0;
            printf("Digite o valor de Z: ");
            if (scanf("%lf", &z) != 1) return 0;
            Termo *termoAtual = atual->termos;
            if (termoAtual == NULL) {
                return 0;
            }
            do {
                resultado += termoAtual->coeficiente *
                    potencia(x, termoAtual->x) *
                    potencia(y, termoAtual->y) *
                    potencia(z, termoAtual->z);
                termoAtual = termoAtual->prox;
            } while (termoAtual != atual->termos);
            return resultado;
        }
        atual = atual->prox;
    }
    printf("Polinomio nao encontrado!\n");
    return 0;
}

void imprimirTodos(Polinomio *lista) {
    if (lista == NULL) {
        printf("Lista vazia!\n");
        return;
    }
    Polinomio *atual = lista;
    while (atual != NULL) {
        printf("\nPolinomio %d:\n", atual->i);
        imprimirPolinomio(lista, atual->i);
        atual = atual->prox;
    }
}

void adicionarTermo(Termo **lista, int coef, int x, int y, int z) {
    if (coef == 0) {
        return;
    }
    if (*lista != NULL) {
        Termo *atual = *lista;
        do {
            if (atual->x == x &&
                atual->y == y &&
                atual->z == z) {
                atual->coeficiente += coef;
                return;
            }
            atual = atual->prox;
        } while (atual != *lista);
    }
    Termo *novo = malloc(sizeof(*novo));
    if (novo == NULL) {
        return;
    }
    novo->coeficiente = coef;
    novo->x = x;
    novo->y = y;
    novo->z = z;
    if (*lista == NULL) {
        novo->prox = novo;
        *lista = novo;
    } else {
        Termo *atual = *lista;
        while (atual->prox != *lista) {
            atual = atual->prox;
        }
        atual->prox = novo;
        novo->prox = *lista;
    }
}

Termo *somarPolinomios(Termo *p1, Termo *p2) {
    Termo *resultado = NULL;
    if (p1 != NULL) {
        Termo *atual = p1;
        do {
            adicionarTermo(
                &resultado,
                atual->coeficiente,
                atual->x,
                atual->y,
                atual->z
            );
            atual = atual->prox;
        } while (atual != p1);
    }
    if (p2 != NULL) {
        Termo *atual = p2;
        do {
            adicionarTermo(
                &resultado,
                atual->coeficiente,
                atual->x,
                atual->y,
                atual->z
            );
            atual = atual->prox;
        } while (atual != p2);
    }
    return resultado;
}

Termo *multiplicarPolinomios(Termo *p1, Termo *p2) {
    Termo *resultado = NULL;
    if (p1 == NULL || p2 == NULL) {
        return NULL;
    }
    Termo *atual1 = p1;
    do {
        Termo *atual2 = p2;
        do {
            int coef = atual1->coeficiente * atual2->coeficiente;
            int x = atual1->x + atual2->x;
            int y = atual1->y + atual2->y;
            int z = atual1->z + atual2->z;
            adicionarTermo(&resultado, coef, x, y, z);
            atual2 = atual2->prox;
        } while (atual2 != p2);
        atual1 = atual1->prox;
    } while (atual1 != p1);
    return resultado;
}

Polinomio *buscarPolinomio(Polinomio *lista, int codigo) {
    while (lista != NULL) {
        if (lista->i == codigo) {
            return lista;
        }
        lista = lista->prox;
    }
    return NULL;
}
void cadastrarResultado(Polinomio **lista, Termo *termos, int codigo) {
    Polinomio *novo = malloc(sizeof(*novo));
    if (novo == NULL) {
        return;
    }
    novo->termos = termos;
    novo->i = codigo;
    novo->prox = NULL;
    if (*lista == NULL) {
        *lista = novo;
    } else {
        Polinomio *atual = *lista;
        while (atual->prox != NULL) {
            atual = atual->prox;
        }
        atual->prox = novo;
    }
    printf("Resultado cadastrado como polinomio %d!\n", codigo);
}

int main() {
    Polinomio *lista = NULL;
    int codigo = 1;
    int opcao;
    do {
        printf("\n===== POLINOMIOS =====\n");
        printf("1 - Cadastrar polinomio\n");
        printf("2 - Imprimir polinomio\n");
        printf("3 - Imprimir todos\n");
        printf("4 - Avaliar polinomio\n");
        printf("5 - Somar polinomios\n");
        printf("6 - Multiplicar polinomios\n");
        printf("0 - Sair\n");
        printf("Opcao: ");

        if (scanf("%d", &opcao) != 1) {
            printf("Entrada invalida! Encerrando...\n");
            break;
        }
        switch (opcao) {
            case 1:
                cadastrarPolinomio(&lista, codigo);
                codigo++;
                break;
            case 2: {
                int identificador;
                printf("Digite o codigo do polinomio: ");
                scanf("%d", &identificador);
                imprimirPolinomio(lista, identificador);
                break;
            }

            case 3:
                imprimirTodos(lista);
                break;
            case 4: {
                int codigo;

                printf("Digite o codigo do polinomio: ");
                scanf("%d", &codigo);
                double resultado = avaliarPolinomio(lista, codigo);
                printf("Resultado: %.2lf\n", resultado);
                break;
            }
            case 5: {
                int cod1, cod2;

                printf("Codigo do primeiro polinomio: ");
                scanf("%d", &cod1);
                printf("Codigo do segundo polinomio: ");
                scanf("%d", &cod2);
                Polinomio *p1 = buscarPolinomio(lista, cod1);
                Polinomio *p2 = buscarPolinomio(lista, cod2);

                if (p1 == NULL || p2 == NULL) {
                    printf("Polinomio nao encontrado!\n");
                    break;
                }
                Termo *resultado = somarPolinomios(p1->termos, p2->termos);

                cadastrarResultado(&lista, resultado, codigo++);
                break;
            }
            case 6: {
                int cod1, cod2;
                printf("Codigo do primeiro polinomio: ");
                scanf("%d", &cod1);

                printf("Codigo do segundo polinomio: ");
                scanf("%d", &cod2);
                Polinomio *p1 = buscarPolinomio(lista, cod1);
                Polinomio *p2 = buscarPolinomio(lista, cod2);

                if (p1 == NULL || p2 == NULL) {
                    printf("Polinomio nao encontrado!\n");
                    break;
                }
                Termo *resultado = multiplicarPolinomios(p1->termos, p2->termos);
                cadastrarResultado(&lista, resultado, codigo++);
                break;
            }
            case 0:
                printf("Encerrando...\n");
                break;
            default:
                printf("Opcao invalida!\n");
        }

    } while (opcao != 0);
    return 0;
}