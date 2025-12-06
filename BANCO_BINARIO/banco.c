#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ARQUIVO_DE_CONTAS_BINARIO "dados_do_banco.dat"
#define SENHA_DO_SISTEMA_ADMIN "admin123"

struct DadosDaContaBancaria {
    int numConta;
    char NomeDoTitular[50];
    float SaldoAtual;
};

void FuncaoDeIniciarTudo();
void TelaPrincipal();
void OperacaoCriarConta();
void MostrarExtratoDaConta();
void FazendoDeposito();
void FazendoSaque();
void FazendoTransferencia();
void ListarTodasAsContasDoSistema();

void FuncaoDeIniciarTudo() {
    FILE *ponteiro_arquivo_init = fopen(ARQUIVO_DE_CONTAS_BINARIO, "ab");
    if (ponteiro_arquivo_init == NULL) {
        printf("ERRO GRAVE: Arquivo de contas nao pode ser criado ou aberto.\n");
        exit(1);
    }
    fclose(ponteiro_arquivo_init);
}

void OperacaoCriarConta() {
    struct DadosDaContaBancaria contas_existentes[100];
    int total_existente = 0;
    int proximo_id = 1;
    FILE *arq_leitura;
    FILE *arq_escrita;

    arq_leitura = fopen(ARQUIVO_DE_CONTAS_BINARIO, "rb");
    if (arq_leitura != NULL) {
        while (fread(&contas_existentes[total_existente], sizeof(struct DadosDaContaBancaria), 1, arq_leitura) == 1) {
            if (contas_existentes[total_existente].numConta >= proximo_id) {
                proximo_id = contas_existentes[total_existente].numConta + 1;
            }
            total_existente++;
        }
        fclose(arq_leitura);
    }

    if (total_existente >= 100) {
        printf("Impossivel criar mais contas. Limite atingido (100).\n");
        return;
    }

    struct DadosDaContaBancaria novaConta;

    novaConta.numConta = proximo_id;
    printf("Digite o nome completo do titular: ");
    scanf(" %[^\n]", novaConta.NomeDoTitular);
    novaConta.SaldoAtual = 0.0;

    contas_existentes[total_existente] = novaConta;
    total_existente++;

    arq_escrita = fopen(ARQUIVO_DE_CONTAS_BINARIO, "wb");
    if (arq_escrita != NULL) {
        fwrite(contas_existentes, sizeof(struct DadosDaContaBancaria), total_existente, arq_escrita);
        fclose(arq_escrita);
    } else {
        printf("Aviso: Nao foi possivel salvar a conta no disco!\n");
    }

    printf("Conta criada! O seu numero eh: %d\n", novaConta.numConta);
}

void MostrarExtratoDaConta() {
    struct DadosDaContaBancaria conta_achada;
    int numero_digitado;
    int achou = 0;
    FILE *arq_leitura = fopen(ARQUIVO_DE_CONTAS_BINARIO, "rb");

    if (arq_leitura == NULL) {
        printf("Nao ha contas cadastradas para consultar.\n");
        return;
    }

    printf("Numero da conta para ver extrato: ");
    scanf("%d", &numero_digitado);

    while (fread(&conta_achada, sizeof(struct DadosDaContaBancaria), 1, arq_leitura) == 1) {
        if (conta_achada.numConta == numero_digitado) {
            achou = 1;
            break;
        }
    }

    if (achou == 1) {
        printf("\n--- RESULTADO DA BUSCA ---\n");
        printf("Conta: %d\n", conta_achada.numConta);
        printf("Titular: %s\n", conta_achada.NomeDoTitular);
        printf("Saldo: R$ %.2f\n", conta_achada.SaldoAtual);
    } else {
        printf("Conta de numero %d nao existe.\n", numero_digitado);
    }

    fclose(arq_leitura);
}

void FazendoDeposito() {
    struct DadosDaContaBancaria contas[100];
    int contagem = 0;
    int num_deposito;
    float valor_para_depositar;
    int indice = -1;
    FILE *arq_leitura;
    FILE *arq_escrita;

    arq_leitura = fopen(ARQUIVO_DE_CONTAS_BINARIO, "rb");
    if (arq_leitura != NULL) {
        while (fread(&contas[contagem], sizeof(struct DadosDaContaBancaria), 1, arq_leitura) == 1) {
            contagem++;
        }
        fclose(arq_leitura);
    } else {
        printf("Nao ha contas para realizar deposito.\n");
        return;
    }

    printf("Qual conta deseja depositar? (Numero): ");
    scanf("%d", &num_deposito);

    for (int i = 0; i < contagem; i++) {
        if (contas[i].numConta == num_deposito) {
            indice = i;
            break;
        }
    }

    if (indice != -1) {
        printf("Digite o valor (positivo) a depositar: R$ ");
        scanf("%f", &valor_para_depositar);

        if (valor_para_depositar > 0) {
            contas[indice].SaldoAtual += valor_para_depositar;

            arq_escrita = fopen(ARQUIVO_DE_CONTAS_BINARIO, "wb");
            if (arq_escrita != NULL) {
                fwrite(contas, sizeof(struct DadosDaContaBancaria), contagem, arq_escrita);
                fclose(arq_escrita);
                printf("Deposito OK. Novo saldo: R$ %.2f\n", contas[indice].SaldoAtual);
            } else {
                printf("Erro ao salvar o novo saldo.\n");
            }

        } else {
            printf("Valor invalido para deposito. Tem que ser positivo.\n");
        }
    } else {
        printf("Conta nao localizada.\n");
    }
}

void FazendoSaque() {
    struct DadosDaContaBancaria contas[100];
    int contagem = 0;
    int num_saque;
    float valor_para_sacar;
    int indice = -1;
    FILE *arq_leitura;
    FILE *arq_escrita;

    arq_leitura = fopen(ARQUIVO_DE_CONTAS_BINARIO, "rb");
    if (arq_leitura != NULL) {
        while (fread(&contas[contagem], sizeof(struct DadosDaContaBancaria), 1, arq_leitura) == 1) {
            contagem++;
        }
        fclose(arq_leitura);
    } else {
        printf("Nao ha contas para realizar saque.\n");
        return;
    }

    printf("Qual conta deseja sacar? (Numero): ");
    scanf("%d", &num_saque);

    for (int i = 0; i < contagem; i++) {
        if (contas[i].numConta == num_saque) {
            indice = i;
            break;
        }
    }

    if (indice != -1) {
        printf("Digite o valor para sacar: R$ ");
        scanf("%f", &valor_para_sacar);

        if (valor_para_sacar > 0) {
            if (contas[indice].SaldoAtual >= valor_para_sacar) {
                contas[indice].SaldoAtual -= valor_para_sacar;

                arq_escrita = fopen(ARQUIVO_DE_CONTAS_BINARIO, "wb");
                if (arq_escrita != NULL) {
                    fwrite(contas, sizeof(struct DadosDaContaBancaria), contagem, arq_escrita);
                    fclose(arq_escrita);
                    printf("Saque efetuado. Novo saldo: R$ %.2f\n", contas[indice].SaldoAtual);
                } else {
                    printf("Erro ao salvar o novo saldo apos o saque.\n");
                }
            } else {
                printf("SALDO INSUFICIENTE. Seu saldo eh so de R$ %.2f\n", contas[indice].SaldoAtual);
            }
        } else {
            printf("Valor de saque tem que ser maior que zero.\n");
        }
    } else {
        printf("Conta nao encontrada para o saque.\n");
    }
}

void FazendoTransferencia() {
    struct DadosDaContaBancaria contas[100];
    int contagem = 0;
    int origem, destino;
    float valor_transfer;
    int indice_origem = -1;
    int indice_destino = -1;
    FILE *arq_leitura;
    FILE *arq_escrita;

    arq_leitura = fopen(ARQUIVO_DE_CONTAS_BINARIO, "rb");
    if (arq_leitura != NULL) {
        while (fread(&contas[contagem], sizeof(struct DadosDaContaBancaria), 1, arq_leitura) == 1) {
            contagem++;
        }
        fclose(arq_leitura);
    } else {
        printf("Nao ha contas para fazer transferencia.\n");
        return;
    }

    printf("Conta de onde sai o dinheiro (origem): ");
    scanf("%d", &origem);
    printf("Conta que vai receber o dinheiro (destino): ");
    scanf("%d", &destino);
    printf("Qual valor vai ser transferido?: R$ ");
    scanf("%f", &valor_transfer);

    if (valor_transfer <= 0) {
        printf("Valor de transferencia invalido. Tem que ser positivo.\n");
        return;
    }

    for (int i = 0; i < contagem; i++) {
        if (contas[i].numConta == origem) {
            indice_origem = i;
        }
        if (contas[i].numConta == destino) {
            indice_destino = i;
        }
    }

    if (indice_origem == -1) {
        printf("Conta de origem nao existe no sistema.\n");
        return;
    }
    if (indice_destino == -1) {
        printf("Conta de destino nao existe no sistema.\n");
        return;
    }

    if (contas[indice_origem].SaldoAtual >= valor_transfer) {
        contas[indice_origem].SaldoAtual -= valor_transfer;
        contas[indice_destino].SaldoAtual += valor_transfer;

        arq_escrita = fopen(ARQUIVO_DE_CONTAS_BINARIO, "wb");
        if (arq_escrita != NULL) {
            fwrite(contas, sizeof(struct DadosDaContaBancaria), contagem, arq_escrita);
            fclose(arq_escrita);

            printf("Transferencia de R$ %.2f concluida.\n", valor_transfer);
            printf("Conta %d (Origem): Novo Saldo R$ %.2f\n", origem, contas[indice_origem].SaldoAtual);
            printf("Conta %d (Destino): Novo Saldo R$ %.2f\n", destino, contas[indice_destino].SaldoAtual);
        } else {
            printf("Erro ao salvar os saldos apos a transferencia.\n");
        }
    } else {
        printf("Impossivel transferir. Saldo insuficiente na origem.\n");
    }
}

void ListarTodasAsContasDoSistema() {
    struct DadosDaContaBancaria arrayContas[100];
    int quantidade_contas = 0;
    char senhaDigitada[50];
    FILE *ponteiro_arquivo_leitura;

    printf("Digite a senha do admin: ");
    scanf(" %s", senhaDigitada);

    if (strcmp(senhaDigitada, SENHA_DO_SISTEMA_ADMIN) != 0) {
        printf("Acesso negado. Senha incorreta.\n");
        return;
    }

    ponteiro_arquivo_leitura = fopen(ARQUIVO_DE_CONTAS_BINARIO, "rb");
    if (ponteiro_arquivo_leitura == NULL) {
        printf("Nao foi possivel abrir o arquivo para leitura.\n");
        return;
    }

    printf("\n--- RELATORIO COMPLETO DE CONTAS CADASTRADAS ---\n");

    while (fread(&arrayContas[quantidade_contas], sizeof(struct DadosDaContaBancaria), 1, ponteiro_arquivo_leitura) == 1) {
        quantidade_contas++;
    }

    if (quantidade_contas == 0) {
        printf("Nenhuma conta registrada ainda.\n");
    } else {
        for (int i = 0; i < quantidade_contas; i++) {
            printf("ID: %d | Nome: %s | Saldo Total: R$ %.2f\n",
                   arrayContas[i].numConta, arrayContas[i].NomeDoTitular, arrayContas[i].SaldoAtual);
        }
    }
    printf("--------------------------------------------------\n");

    fclose(ponteiro_arquivo_leitura);
}

void TelaPrincipal() {
    int escolha_do_usuario;

    do {
        printf("\n============================\n");
        printf("  MENU DO BANCO DO ESTUDANTE  \n");
        printf("============================\n");
        printf("1. Criar Uma Nova Conta\n");
        printf("2. Consultar Extrato\n");
        printf("3. Fazer Deposito\n");
        printf("4. Fazer Saque\n");
        printf("5. Fazer Transferencia Entre Contas\n");
        printf("6. Listar Todas as Contas (Area Restrita)\n");
        printf("7. Sair E Salvar Tudo\n");
        printf("O que voce quer fazer? Digite um numero: ");
        scanf("%d", &escolha_do_usuario);

        switch (escolha_do_usuario) {
            case 1:
                OperacaoCriarConta();
                break;
            case 2:
                MostrarExtratoDaConta();
                break;
            case 3:
                FazendoDeposito();
                break;
            case 4:
                FazendoSaque();
                break;
            case 5:
                FazendoTransferencia();
                break;
            case 6:
                ListarTodasAsContasDoSistema();
                break;
            case 7:
                printf("Programa encerrado! Nao se preocupe, seus dados estao no arquivo %s.\n", ARQUIVO_DE_CONTAS_BINARIO);
                break;
            default:
                printf("O numero digitado nao esta na lista. Tente de 1 a 7.\n");
        }
    } while (escolha_do_usuario != 7);
}

int main() {
    FuncaoDeIniciarTudo();
    TelaPrincipal();
    return 0;
}