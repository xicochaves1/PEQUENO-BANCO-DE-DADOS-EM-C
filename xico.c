#include <stdio.h>   // Biblioteca padrão para entrada e saída (printf, scanf, etc)
#include <stdlib.h>  // Biblioteca padrão (para funções como system, malloc, etc)
#include <locale.h>  // Biblioteca usada para configurar o idioma
#include <string.h>  // Biblioteca usada para manipulação de strings (strcpy, strcmp, etc)

// Função responsável por registrar um novo usuário
int registro() 
{
    // Declaração de variáveis
    char arquivo[40];   // Nome do arquivo (será o CPF do usuário)
    char cpf[40];       // CPF do usuário
    char nome[40];      // Nome do usuário
    char sobrenome[40]; // Sobrenome do usuário
    char cargo[40];     // Cargo do usuário
    FILE *file;         // Ponteiro para o arquivo

    // Solicita o CPF e lê do teclado
    printf("Digite o CPF: ");
    scanf("%s", cpf);
 
    // Copia o valor do CPF para o nome do arquivo
    strcpy(arquivo, cpf);

    // Cria (ou sobrescreve) um arquivo com o nome do CPF
    file = fopen(arquivo, "w");
    if (file == NULL) { // Verifica se o arquivo foi criado corretamente
        printf("Erro ao criar o arquivo!\n");
        return 1; // Encerra a função com erro
    }

    // Grava os dados no arquivo separados por vírgulas
    fprintf(file, "%s,", cpf); // Grava o CPF

    // Solicita o nome e grava
    printf("Digite o nome: ");
    scanf("%s", nome);
    fprintf(file, "%s,", nome);

    // Solicita o sobrenome e grava
    printf("Digite o sobrenome: ");
    scanf("%s", sobrenome);
    fprintf(file, "%s,", sobrenome);

    // Solicita o cargo e grava
    printf("Digite o cargo: ");
    scanf("%s", cargo);
    fprintf(file, "%s,", cargo);

    // Fecha o arquivo após a gravação
    fclose(file);

    // Confirmação para o usuário
    printf("\nRegistro salvo com sucesso!\n");

    // Pausa a tela (funciona no Windows)
    system("pause");

    return 0; // Retorna sucesso
}

// Função para consultar dados de um usuário a partir do CPF
int consulta()
{
    char cpf[40];        // CPF do usuário a ser consultado
    char conteudo[200];  // Armazena o conteúdo lido do arquivo

    printf("Digite o CPF para consulta: ");
    scanf("%s", cpf);

    // Tenta abrir o arquivo com o nome do CPF
    FILE *file = fopen(cpf, "r");
    if (file == NULL) { // Se o arquivo não for encontrado
        printf("Arquivo não encontrado.\n");
        system("pause");
        return 1;
    }

    // Exibe o conteúdo encontrado no arquivo
    printf("\nEssas são as informações cadastradas:\n");
    while (fgets(conteudo, sizeof(conteudo), file) != NULL) {
        printf("%s\n", conteudo); // Mostra cada linha do arquivo
    }

    // Fecha o arquivo após leitura
    fclose(file);

    // Pausa antes de retornar ao menu
    system("pause");
    return 0;
}

// Função para deletar o registro (arquivo) de um usuário pelo CPF
int deletar()
{
    char cpf[40]; // Armazena o CPF do arquivo a ser deletado
    printf("Digite o CPF do registro a ser deletado: ");
    scanf("%s", cpf);

    // Usa a função remove() para deletar o arquivo
    if (remove(cpf) == 0)
        printf("Registro deletado com sucesso!\n");
    else
        printf("Erro: arquivo não encontrado.\n");

    // Pausa a tela
    system("pause");
    return 0;
}

// Função principal do programa
int main()
{
    // Define o idioma para português (acentos e caracteres especiais)
    setlocale(LC_ALL, "Portuguese");

    int laco = 1;   // Controle do loop principal (1 = continuar, 0 = sair)
    int opcao = 0;  // Opção escolhida pelo usuário

    // Loop principal do sistema
    while (laco)
    {
        system("cls"); // Limpa a tela (Windows)
        printf("REGISTRO DE DADOS XICO MALL\n\n");
        printf("Escolha a opção desejada:\n\n");
        printf("\t1 - Registrar nomes\n");
        printf("\t2 - Consultar nomes\n");
        printf("\t3 - Deletar nomes\n");
        printf("\t4 - Sair\n\n");   
        printf("Opção: ");

        // Lê a opção do usuário
        scanf("%d", &opcao);
        system("cls"); // Limpa a tela antes de executar a ação

        // Estrutura de decisão (menu)
        switch (opcao)
        {
            case 1:
                // Chama a função de registro
                registro();
                break;
            case 2:
                // Chama a função de consulta
                consulta();
                break;
            case 3:
                // Chama a função de deletar
                deletar();
                break;
            case 4:
                // Sai do programa
                printf("Saindo do sistema...\n");
                laco = 0;
                break;
            default:
                // Caso o usuário digite uma opção inválida
                printf("Opção inválida! Tente novamente.\n");
                system("pause");
                break;
        }
    }

    return 0; // Fim do programa
}
