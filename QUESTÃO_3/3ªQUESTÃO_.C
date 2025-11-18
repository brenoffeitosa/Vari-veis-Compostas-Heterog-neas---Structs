#include <stdio.h>
#include <string.h>

#define MAX 100

typedef struct {
    int numero;
    char nome[40];
    char cpf[15];
    char telefone[15];
    float saldo;
} Conta;

// (a) função de busca
int buscar(Conta v[], int n, int numero) {
    if (n == 0) return -1; // cadastro vazio

    for (int i = 0; i < n; i++)
        if (v[i].numero == numero)
            return i;

    return -2; // não achou
}

// (b) cadastrar conta
void cadastrarConta(Conta v[], int *n) {
    int numero;
    printf("Número da conta: ");
    scanf("%d", &numero);

    int pos = buscar(v, *n, numero);

    if (pos >= 0) {
        printf("Conta já cadastrada.\n");
        return;
    }

    v[*n].numero = numero;

    printf("Nome: ");
    fflush(stdin);
    fgets(v[*n].nome, 40, stdin);
    v[*n].nome[strcspn(v[*n].nome, "\n")] = 0;

    printf("CPF: ");
    fgets(v[*n].cpf, 15, stdin);
    v[*n].cpf[strcspn(v[*n].cpf, "\n")] = 0;

    printf("Telefone: ");
    fgets(v[*n].telefone, 15, stdin);
    v[*n].telefone[strcspn(v[*n].telefone, "\n")] = 0;

    v[*n].saldo = 0;

    (*n)++;
}

// (c) consultar saldo
void consultarSaldo(Conta v[], int n) {
    int numero;
    printf("Número da conta: ");
    scanf("%d", &numero);

    int pos = buscar(v, n, numero);

    if (pos < 0) printf("Conta não encontrada.\n");
    else printf("Saldo: %.2f\n", v[pos].saldo);
}

// (d) depósito
void depositar(Conta v[], int n) {
    int numero;
    printf("Conta: ");
    scanf("%d", &numero);

    int pos = buscar(v, n, numero);

    if (pos < 0) {
        printf("Conta não encontrada.\n");
        return;
    }

    float valor;
    printf("Valor: ");
    scanf("%f", &valor);

    v[pos].saldo += valor;
}

// (e) saque
void sacar(Conta v[], int n) {
    int numero;
    printf("Conta: ");
    scanf("%d", &numero);

    int pos = buscar(v, n, numero);

    if (pos < 0) {
        printf("Conta não encontrada.\n");
        return;
    }

    float valor;
    printf("Valor do saque: ");
    scanf("%f", &valor);

    if (valor > v[pos].saldo)
        printf("Saldo insuficiente.\n");
    else {
        v[pos].saldo -= valor;
        printf("Saque efetuado.\n");
    }
}

// (f) listar todas as contas
void listar(Conta v[], int n) {
    for (int i = 0; i < n; i++)
        printf("%d - %s - %s\n", v[i].numero, v[i].nome, v[i].telefone);
}

int main() {
    Conta cc[MAX], cp[MAX];
    int nCC = 0, nCP = 0;
    int opc;

    do {
        printf("\n1-Nova conta CC\n2-Nova conta CP\n3-Saldo CC\n4-Saldo CP\n5-Saque CC\n6-Saque CP\n7-Listar CC\n8-Listar CP\n0-Sair\nOpc: ");
        scanf("%d", &opc);

        switch (opc) {
            case 1: cadastrarConta(cc, &nCC); break;
            case 2: cadastrarConta(cp, &nCP); break;
            case 3: consultarSaldo(cc, nCC); break;
            case 4: consultarSaldo(cp, nCP); break;
            case 5: sacar(cc, nCC); break;
            case 6: sacar(cp, nCP); break;
            case 7: listar(cc, nCC); break;
            case 8: listar(cp, nCP); break;
        }
    } while (opc != 0);

    return 0;
}