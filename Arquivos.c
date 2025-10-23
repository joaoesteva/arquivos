#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define TAM 256

void lerStr(char str[], int tam);
void inserirFinalArquivo(char nomeArq[]);
void listarArquivo(char nomeArq[]);
void lerPosicaoEspecifica(char nomeArq[]);
void buscarNumero(char nomeArq[]);
void substituirNumero(char nomeArq[]);
void excluirNumero(char nomeArq[]);

int main(void) {
    char nomeArq[TAM];
    int opcao;

    printf("Digite o nome do arquivo: ");
    lerStr(nomeArq, TAM);

    while(strlen(nomeArq) == 0) {
        printf("Nome vazio é inválido!\n");
        printf("Digite o nome do arquivo: ");
        lerStr(nomeArq, TAM);
    }

    do {
        printf("\n\nMENU\n");
        printf("1 - Gravar um número no final do arquivo\n");
        printf("2 - Listar o conteúdo do arquivo\n");
        printf("3 - Imprimir valor específico\n");
        printf("4 - Buscar número no arquivo\n");
        printf("5 - Substituir número no arquivo\n");
        printf("6 - Excluir número do arquivo\n");
        printf("Digite a sua opção (0 p/ finalizar): ");
        scanf("%d", &opcao);
        getchar(); // limpar o \n do buffer

        switch (opcao) {
            case 1:
                inserirFinalArquivo(nomeArq);
                break;
            case 2:
                printf("---------------- Listagem ----------------\n");
                listarArquivo(nomeArq);
                printf("------------------------------------------\n");
                break;
            case 3:
                lerPosicaoEspecifica(nomeArq);
                break;
            case 4:
                buscarNumero(nomeArq);
                break;
            case 5:
                substituirNumero(nomeArq);
                break;
            case 6:
                excluirNumero(nomeArq);
                break;
            default:
                if (opcao != 0) {
                    printf("Opção inválida!\n");
                }
        }
    } while (opcao != 0);

    return 0;
}

void lerStr(char str[], int tam) {
    fgets(str, tam, stdin);
    int tamDigitado = strlen(str);
    if (str[tamDigitado - 1] == '\n') {
        str[tamDigitado - 1] = '\0';
    }
}

void inserirFinalArquivo(char nomeArq[]) {
    int status;
    double num;
    FILE *arq = fopen(nomeArq, "ab");
    if (arq == NULL) {
        printf("Não pode abrir o arquivo!\n");
        return;
    }

    printf("Digite um número real: ");
    scanf("%lf", &num);

    status = fwrite(&num, sizeof(double), 1, arq);
    if (status == 1) {
        printf("Valor armazenado com sucesso!\n");
    } else {
        printf("Erro ao gravar o valor no arquivo!\n");
    }

    fclose(arq);
}

void listarArquivo(char nomeArq[]) {
    int status;
    double num;
    FILE *arq = fopen(nomeArq, "rb");
    if (arq == NULL) {
        printf("Não pode abrir o arquivo!\n");
        return;
    }

    status = fread(&num, sizeof(double), 1, arq);
    while (!feof(arq)) {
        if (status != 1) {
            printf("Erro na leitura do registro");
        } else {
            printf("%.3f\n", num);
        }
        status = fread(&num, sizeof(double), 1, arq);
    }

    fclose(arq);
}

void lerPosicaoEspecifica(char nomeArq[]) {
    int status, pos;
    double num;
    FILE *arq = fopen(nomeArq, "rb");
    if (arq == NULL) {
        printf("Não pode abrir o arquivo!\n");
        return;
    }

    printf("Você quer mover para que posição: ");
    scanf("%d", &pos);

    status = fseek(arq, (pos - 1) * sizeof(double), SEEK_SET);
    if (status != 0 || feof(arq)) {
        printf("Essa é uma posição inválida!");
        fclose(arq);
        return;
    }

    status = fread(&num, sizeof(double), 1, arq);
    if (status != 1) {
        printf("Erro na leitura do registro");
    } else {
        printf("%.3f\n", num);
    }

    fclose(arq);
}

void buscarNumero(char nomeArq[]) {
    double num, valor;
    int encontrado = 0;
    FILE *arq = fopen(nomeArq, "rb");
    if (arq == NULL) {
        printf("Não pode abrir o arquivo!\n");
        return;
    }

    printf("Digite o número que deseja buscar: ");
    scanf("%lf", &valor);

    while (fread(&num, sizeof(double), 1, arq) == 1) {
        if (num == valor) {
            encontrado = 1;
            break;
        }
    }

    if (encontrado)
        printf("O número %.3f está salvo no arquivo.\n", valor);
    } else {
        printf("O número %.3f NÃO foi encontrado no arquivo.\n", valor);

    fclose(arq);
}

void substituirNumero(char nomeArq[]) {
    double num, valorAntigo, valorNovo;
    int substituido = 0;
    FILE *arq = fopen(nomeArq, "r+b");
    if (arq == NULL) {
        printf("Não pode abrir o arquivo!\n");
        return;
    }

    printf("Digite o número que deseja substituir: ");
    scanf("%lf", &valorAntigo);
    printf("Digite o novo número: ");
    scanf("%lf", &valorNovo);

    while (fread(&num, sizeof(double), 1, arq) == 1) {
        if (num == valorAntigo) {
            fseek(arq, -((long)sizeof(double)), SEEK_CUR);
            fwrite(&valorNovo, sizeof(double), 1, arq);
            substituido = 1;
            break;
        }
    }

    if (substituido) {
        printf("Número %.3f substituído por %.3f com sucesso!\n", valorAntigo, valorNovo);
    } else {
        printf("O número %.3f não foi encontrado no arquivo.\n", valorAntigo);

    fclose(arq);
}

void excluirNumero(char nomeArq[]) {
    double num, valorExcluir;
    FILE *arq = fopen(nomeArq, "rb");
    if (arq == NULL) {
        printf("Não pode abrir o arquivo!\n");
        return;
    }

    printf("Digite o número que deseja excluir: ");
    scanf("%lf", &valorExcluir);

    FILE *temp = fopen("temp.bin", "wb");
    if (temp == NULL) {
        printf("Erro ao criar arquivo temporário!\n");
        fclose(arq);
        return;
    }

    int excluido = 0;
    while (fread(&num, sizeof(double), 1, arq) == 1) {
        if (num != valorExcluir) {
            fwrite(&num, sizeof(double), 1, temp);
        } else {
            excluido = 1;
        }
    }

    fclose(arq);
    fclose(temp);

    if (excluido) {
        remove(nomeArq);
        rename("temp.bin", nomeArq);
        printf("Número %.3f excluído com sucesso!\n", valorExcluir);
    } else {
        remove("temp.bin");
        printf("O número %.3f não foi encontrado no arquivo.\n", valorExcluir);
    }
}
