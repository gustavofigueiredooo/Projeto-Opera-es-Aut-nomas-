#include<stdio.h>
#include<stdlib.h>
#include<locale.h>
#include<string.h>
#include<ctype.h>
#define num_operadores 50
#define num_equipamento 150

void LimpaBuffer()
{
    int c;
    while((c = getchar()) != '\n' && c != EOF);
}

typedef struct cadastro_operadores
{
    char IDo[5];

    char nome_operador[70];

    char setor[5];

    char nivel_operacional[20];

    char status[20];

    int qtd_operacoes_realizadas;

    char equipamento_ID[2][5];

    char equipamento_Tipo[2][20];

    char equipamento_Prioridade[2][20];

}cadastro_o;

typedef struct cadastro_equipamento
{
    char IDe[4];

    char tipo[20];

    char setor_associado[5];

    char estado_operacional[20];

    char IDo[5];

    char nivel_prioridade[20];

}cadastro_e;

int Verifica_Numero(char num)
{
    if(num >= '0' && num <= '9')
    {
        return 1;
    }
    return 0;
}

int Verifica_Letra (char letra)
{
    if((letra >= 'A' && letra <= 'Z') ||
       (letra >= 'a' && letra <= 'z') ||
        letra == '�' || letra == '�' || letra == '�' || letra == '�' ||
        letra == '�' || letra == '�' ||
        letra == '�' ||
        letra == '�' || letra == '�' || letra == '�' ||
        letra == '�' ||
        letra == '�')
    {
        return 1;
    }
    return 0;
}

void organizar_ocorrencias(char registro[][500])
{
    int i;

    for(i=8; i>=0; i--)
    {
        strcpy(registro[i+1], registro[i]);
    }
}

void Buscar_Nome(char nome[], cadastro_o operador[])
{
    int i;
    for(i=0; i<num_operadores; i++)
    {
        if(strstr(operador[i].nome_operador, nome) != NULL)
        {
            printf("\t ID: %s\n", operador[i].IDo);
            printf("\t Nome: %s\n", operador[i].nome_operador);
            printf("\t Setor: %s\n", operador[i].setor);
            printf("\t nivel operacional: %s\n", operador[i].nivel_operacional);
            printf("\t status: %s\n", operador[i].status);
            printf("\t quantidade de opera��es realizadas: %d\n\n", operador[i].qtd_operacoes_realizadas);

            printf("\t Equipamentos atribuidos:\n");
            printf("\t ID 1: %s\n", operador[i].equipamento_ID[0]);
            printf("\t Tipo 1: %s\n\n", operador[i].equipamento_Tipo[0]);
            printf("\t Nivel de prioridade 1: %s\n\n", operador[i].equipamento_Prioridade[0]);
            printf("\t ID 2: %s\n", operador[i].equipamento_ID[1]);
            printf("\t Tipo 2: %s\n", operador[i].equipamento_Tipo[1]);
            printf("\t Nivel de prioridade 2: %s\n\n", operador[i].equipamento_Prioridade[1]);
            if(strcmp(operador[i].equipamento_Prioridade[0], "Opera��o Critica") != 0 || strcmp(operador[i].equipamento_Prioridade[1], "Opera��o Critica") != 0)
            {
                printf("\n\t Disponivel \n\n");
            }
            else
            {
                printf("\n\t Indisponivel \n\n");
            }
            printf("\t----------------------------------------------------------------------------------------\n");
        }
    }
}

int verificar_Nome(char nome[])
{
    int i, verifica;
    for(i=0; nome[i] != '\0'; i++)
    {
        verifica = Verifica_Letra(nome[i]);
        if(nome[i] == ' ')
        {
            verifica = 1;
        }
        if(verifica == 0)
        {
            return 0;
        }
    }
    return 1;
}

int Busca_IDo(char ID[], cadastro_o operador[])
{
    int i;
    for(i=0; i<num_operadores; i++)
    {
        if(strcmp(operador[i].IDo, ID) == 0)
        {
            return i;
        }
    }

    return -1;
}

int verificar_IDo(char ID[], cadastro_o operador[], int i)
{
    int j, verifica = 1;

    if(strlen(ID) != 4)
    {
        return -1;
    }
    for(j=0; j<4; j++)
    {
        verifica = Verifica_Numero(ID[j]);
        if(verifica == 0)
        {
            return -1;
        }
    }

    for(j=0; j<num_operadores; j++)
    {
        if(strcmp(operador[j].IDo, ID) == 0)
        {
            if(strcmp(operador[j].IDo, operador[i].IDo) != 0)
            {
                return -1;
            }
        }
    }
    return 1;
}

int Busca_IDe(char ID[], cadastro_e equipamento[])
{
    int i;
    if(strlen(ID) != 3)
    {
        return -1;
    }
    for(i=0; i<num_equipamento; i++)
    {
        if(strcmp(equipamento[i].IDe, ID) == 0)
        {
            return i;
        }
    }

    return -1;
}

int verificar_IDe(char ID[], cadastro_e equipa[], int i)
{
    int j, verifica;

    verifica = Verifica_Letra(ID[0]);
    if(verifica == 0)
    {
        return -1;
    }
    for(j=1; j<3; j++)
    {
        verifica = Verifica_Numero(ID[j]);
        if(verifica == 0)
        {
            return -1;
        }
    }
    for(j=0; j<num_equipamento; j++)
    {
        if(strcmp(equipa[j].IDe, ID) == 0)
        {
            if(strcmp(equipa[j].IDe,equipa[i].IDe) != 0)
            {
                return -1;
            }
        }
    }
    return 1;
}

void Busca_setor(char setor[], int escolha)
{
    switch(escolha)
    {
    case 1:
        strcpy(setor, "AX15");
        break;

    case 2:
        strcpy(setor, "FK42");
        break;

    case 3:
        strcpy(setor, "DR96");
        break;

    case 4:
        strcpy(setor, "BF28");
        break;

    case 5:
        strcpy(setor, "HP70");
        break;
    }
}

void atribuir_operador_equipamento_critico(int N, cadastro_o operador[], cadastro_e equipamento[], char registro[][500], int *encontrou)
{
    int i, verificarID;
    char ID[5];
    do
    {
        system("cls");
        printf("\t========================================================================================\n");
        printf("\t                                                                              0-voltar  \n");
        printf("\t                    ATRIBUI��O DO EQUIPAMENTO CRITICO PARA OPERADOR                     \n");
        printf("\t                                                                                        \n");
        printf("\t========================================================================================\n");
        printf("\t Equipamentos com prioridade: Opera��o critica, n�o podem ficar sem operador");
        for(i=0; i<num_operadores; i++)
        {
            if(strcmp(equipamento[N].setor_associado, operador[i].setor) == 0 && (strcmp(operador[i].equipamento_Prioridade[0], "Opera��o Critica") != 0 || strcmp(operador[i].equipamento_Prioridade[1], "Opera��o Critica") != 0) && strcmp(operador[i].status, "Ativo") == 0)
            {
                *encontrou = 1;
                printf("\t ID: %s\n", operador[i].IDo);
                printf("\t Nome: %s\n", operador[i].nome_operador);
                printf("\t nivel operacional: %s\n", operador[i].nivel_operacional);
                printf("\t status: %s\n", operador[i].status);
                printf("\t quantidade de opera��es realizadas: %d\n\n", operador[i].qtd_operacoes_realizadas);

                printf("\t Equipamentos atribuidos:\n");
                printf("\t ID 1: %s\n", operador[i].equipamento_ID[0]);
                printf("\t Tipo 1: %s\n\n", operador[i].equipamento_Tipo[0]);
                printf("\t ID 2: %s\n", operador[i].equipamento_ID[1]);
                printf("\t Tipo 2: %s\n", operador[i].equipamento_Tipo[1]);
                printf("\t----------------------------------------------------------------------------------------\n");
            }
        }
        if(*encontrou == 0)
        {
            return;
        }
        printf("\n\t Digite o ID do operador para atribuir o equipamento(4 digitos):");
        fgets(ID, sizeof(ID), stdin);
        ID[strcspn(ID, "\n")]='\0';
        if(strcmp(ID, "0") == 0)
        {
            *encontrou = 0;
            return;
        }
        i = Busca_IDo(ID, operador);
        if(i == -1)
        {
            printf("\n\t ID n�o existe, tente novamente\n\n");
        }
        else
        {
            if(strcmp(equipamento[N].setor_associado, operador[i].setor) == 0 && (strcmp(operador[i].equipamento_Prioridade[0], "Opera��o Critica") != 0  || strcmp(operador[i].equipamento_Prioridade[1], "Opera��o Critica") != 0) && strcmp(operador[i].status, "Ativo") == 0)
            {
                if(strcmp(operador[i].equipamento_Prioridade[0], "Opera��o Critica") != 0)
                {
                    organizar_ocorrencias(registro);
                    strcpy(registro[0], "Equipamento: ");
                    strcat(registro[0], equipamento[N].tipo);
                    strcat(registro[0], ", ID: ");
                    strcat(registro[0], equipamento[N].IDe);
                    strcat(registro[0], ", Operador: ");
                    strcat(registro[0], equipamento[N].IDo);
                    strcat(registro[0], " -> Novo ID: ");
                    strcat(registro[0], operador[i].IDo);
                    strcat(registro[0], ", Nome: ");
                    strcat(registro[0], operador[i].nome_operador);


                    strcpy(operador[i].equipamento_ID[0], equipamento[N].IDe);
                    strcpy(operador[i].equipamento_Tipo[0], equipamento[N].tipo);
                    strcpy(operador[i].equipamento_Prioridade[0], equipamento[N].nivel_prioridade);
                    strcpy(equipamento[N].IDo, operador[i].IDo);
                }
                else
                {
                    organizar_ocorrencias(registro);
                    strcpy(registro[0], "Equipamento: ");
                    strcat(registro[0], equipamento[N].tipo);
                    strcat(registro[0], ", ID: ");
                    strcat(registro[0], equipamento[N].IDe);
                    strcat(registro[0], ", Operador: ");
                    strcat(registro[0], equipamento[N].IDo);
                    strcat(registro[0], " -> Novo ID: ");
                    strcat(registro[0], operador[i].IDo);
                    strcat(registro[0], ", Nome: ");
                    strcat(registro[0], operador[i].nome_operador);

                    strcpy(operador[i].equipamento_ID[1], equipamento[N].IDe);
                    strcpy(operador[i].equipamento_Tipo[1], equipamento[N].tipo);
                    strcpy(operador[i].equipamento_Prioridade[1], equipamento[N].nivel_prioridade);
                    strcpy(equipamento[N].IDo, operador[i].IDo);
                }
            }
            else
            {
                printf("\n\t Operador n�o pode operar o equipamento no momento, tente novamente\n\n");
                verificarID = -1;
                system("pause");
            }
        }

    }while(verificarID == -1);


    printf("\t========================================================================================\n");
    printf("\t                                                                                        \n");
    printf("\t                    ATRIBUI��O DO EQUIPAMENTO REALIZADA COM SUCESSO                     \n");
    printf("\t                                                                                        \n");
    printf("\t========================================================================================\n");
    printf("\t ID: %s\n", operador[i].IDo);
    printf("\t Nome: %s\n", operador[i].nome_operador);
    printf("\t nivel operacional: %s\n", operador[i].nivel_operacional);
    printf("\t status: %s\n", operador[i].status);
    printf("\t quantidade de opera��es realizadas: %d\n\n", operador[i].qtd_operacoes_realizadas);

    printf("\t Equipamentos atribuidos:\n");
    printf("\t ID 1: %s\n", operador[i].equipamento_ID[0]);
    printf("\t Tipo 1: %s\n\n", operador[i].equipamento_Tipo[0]);
    printf("\t ID 2: %s\n", operador[i].equipamento_ID[1]);
    printf("\t Tipo 2: %s\n", operador[i].equipamento_Tipo[1]);
    system("pause");
}

void atribuir_operador_equipamento(char setor[], cadastro_o operador[], cadastro_e equipamento[], char registro[][500], int *encontrou)
{
    int i, N, verificarID, escolha;
    char ID[5];

    do
    {
        system("cls");
        printf("\t========================================================================================\n");
        printf("\t                                                                              0-voltar  \n");
        printf("\t                         ESCOLHA DO EQUIPAMENTO NO SETOR %s                             \n", setor);
        printf("\t                                                                                        \n");
        printf("\t========================================================================================\n");
        for(i=0; i<num_equipamento; i++)
        {
            if(strcmp(equipamento[i].setor_associado, setor) == 0 && strcmp(equipamento[i].estado_operacional, "Manuten��o") != 0)
            {
                *encontrou = 1;
                printf("\t ID: %s\n", equipamento[i].IDe);
                printf("\t Tipo: %s\n", equipamento[i].tipo);
                printf("\t Estado operacional: %s\n", equipamento[i].estado_operacional);
                printf("\t Nivel prioridade: %s\n", equipamento[i].nivel_prioridade);
                printf("\t ID operador: %s\n\n", equipamento[i].IDo);

                printf("\t----------------------------------------------------------------------------------------\n");
            }
        }
        if(*encontrou == 0)
        {
            return;
        }
        printf("\n\t Digite o ID do equipamento para atribuir o operador(1 letra 2 digitos):");
        fgets(ID, sizeof(ID), stdin);
        ID[strcspn(ID, "\n")]='\0';
        if(strcmp(ID, "0") == 0)
        {
            *encontrou = 0;
            return;
        }
        N = Busca_IDe(ID, equipamento);
        if(N == -1)
        {
            printf("\n\t ID n�o existe\n\n");
            printf("\t Deseja tentar novamente(1-Sim | 0-N�o):");
            scanf("%d",&escolha);
            LimpaBuffer();
            if(escolha == 0)
            {
                return;
            }
        }

    }while(N == -1);

    do
    {
        system("cls");
        printf("\t========================================================================================\n");
        printf("\t                                                                              0-voltar  \n");
        printf("\t                       ATRIBUI��O DO EQUIPAMENTO PARA O OPERADOR                        \n");
        printf("\t                                                                                        \n");
        printf("\t========================================================================================\n");
        for(i=0; i<num_operadores; i++)
        {
            if(strcmp(equipamento[N].setor_associado, operador[i].setor) == 0 && strcmp(operador[i].status, "Ativo") == 0)
            {
                *encontrou = 1;
                printf("\t ID: %s\n", operador[i].IDo);
                printf("\t Nome: %s\n", operador[i].nome_operador);
                printf("\t nivel operacional: %s\n", operador[i].nivel_operacional);
                printf("\t status: %s\n", operador[i].status);
                printf("\t quantidade de opera��es realizadas: %d\n\n", operador[i].qtd_operacoes_realizadas);

                printf("\t Equipamentos atribuidos:\n");
                printf("\t ID 1: %s\n", operador[i].equipamento_ID[0]);
                printf("\t Tipo 1: %s\n\n", operador[i].equipamento_Tipo[0]);
                printf("\t ID 2: %s\n", operador[i].equipamento_ID[1]);
                printf("\t Tipo 2: %s\n", operador[i].equipamento_Tipo[1]);
                printf("\t----------------------------------------------------------------------------------------\n");
            }
        }
        if(*encontrou == 0)
        {
            return;
        }
        printf("\n\t Digite o ID do operador para atribuir o equipamento(4 digitos):");
        fgets(ID, sizeof(ID), stdin);
        ID[strcspn(ID, "\n")]='\0';
        if(strcmp(ID, "0") == 0)
        {
            *encontrou = 0;
            return;
        }
        i = Busca_IDo(ID, operador);
        if(i == -1)
        {
            printf("\n\t ID n�o existe\n\n");
            printf("\t Deseja tentar novamente(1-Sim | 0-N�o):");
            scanf("%d",&escolha);
            LimpaBuffer();
            if(escolha == 0)
            {
                return;
            }
        }
        else
        {
            if(strcmp(equipamento[N].setor_associado, operador[i].setor) == 0 && (strcmp(operador[i].equipamento_Prioridade[0], "Opera��o Critica") != 0  || strcmp(operador[i].equipamento_Prioridade[1], "Opera��o Critica") != 0) && strcmp(operador[i].status, "Ativo") == 0)
            {
                if(strcmp(operador[i].equipamento_Prioridade[0], "Opera��o Critica") != 0)
                {
                    organizar_ocorrencias(registro);
                    strcpy(registro[0], "Equipamento: ");
                    strcat(registro[0], equipamento[N].tipo);
                    strcat(registro[0], ", ID: ");
                    strcat(registro[0], equipamento[N].IDe);
                    strcat(registro[0], ", Operador: ");
                    strcat(registro[0], equipamento[N].IDo);
                    strcat(registro[0], " -> Novo ID: ");
                    strcat(registro[0], operador[i].IDo);
                    strcat(registro[0], ", Nome: ");
                    strcat(registro[0], operador[i].nome_operador);


                    strcpy(operador[i].equipamento_ID[0], equipamento[N].IDe);
                    strcpy(operador[i].equipamento_Tipo[0], equipamento[N].tipo);
                    strcpy(operador[i].equipamento_Prioridade[0], equipamento[N].nivel_prioridade);
                    strcpy(equipamento[N].IDo, operador[i].IDo);
                }
                else
                {
                    organizar_ocorrencias(registro);
                    strcpy(registro[0], "Equipamento: ");
                    strcat(registro[0], equipamento[N].tipo);
                    strcat(registro[0], ", ID: ");
                    strcat(registro[0], equipamento[N].IDe);
                    strcat(registro[0], ", Operador: ");
                    strcat(registro[0], equipamento[N].IDo);
                    strcat(registro[0], " -> Novo ID: ");
                    strcat(registro[0], operador[i].IDo);
                    strcat(registro[0], ", Nome: ");
                    strcat(registro[0], operador[i].nome_operador);

                    strcpy(operador[i].equipamento_ID[1], equipamento[N].IDe);
                    strcpy(operador[i].equipamento_Tipo[1], equipamento[N].tipo);
                    strcpy(operador[i].equipamento_Prioridade[1], equipamento[N].nivel_prioridade);
                    strcpy(equipamento[N].IDo, operador[i].IDo);
                }
            }
            else
            {
                printf("\n\t Operador n�o pode operar o equipamento no momento \n\n");
                printf("\t Deseja tentar novamente(1-Sim | 0-N�o):");
                scanf("%d",&escolha);
                LimpaBuffer();
                if(escolha == 0)
                {
                    return;
                }
            }
        }
    }while(i == -1);

    printf("\t========================================================================================\n");
    printf("\t                                                                              0-voltar  \n");
    printf("\t                    ATRIBUI��O DO EQUIPAMENTO REALIZADA COM SUCESSO                     \n");
    printf("\t                                                                                        \n");
    printf("\t========================================================================================\n");
    printf("\t ID: %s\n", operador[i].IDo);
    printf("\t Nome: %s\n", operador[i].nome_operador);
    printf("\t nivel operacional: %s\n", operador[i].nivel_operacional);
    printf("\t status: %s\n", operador[i].status);
    printf("\t quantidade de opera��es realizadas: %d\n\n", operador[i].qtd_operacoes_realizadas);

    printf("\t Equipamentos atribuidos:\n");
    printf("\t ID 1: %s\n", operador[i].equipamento_ID[0]);
    printf("\t Tipo 1: %s\n\n", operador[i].equipamento_Tipo[0]);
    printf("\t ID 2: %s\n", operador[i].equipamento_ID[1]);
    printf("\t Tipo 2: %s\n", operador[i].equipamento_Tipo[1]);
    system("pause");
}

void Listar_Operadores_Setor(cadastro_o operador[], char setor[])
{
    int i, encontrou = 0;

    printf("\t                                       OPERADORES                                       \n");
    printf("\t========================================================================================\n");
    for(i = 0; i < num_operadores; i++)
    {
        if(strcmp(operador[i].setor, setor) == 0 && strcmp(operador[i].IDo, "\0") != 0)
        {
            printf("\t ID: %s\n", operador[i].IDo);
            printf("\t Nome: %s\n", operador[i].nome_operador);
            printf("\t Status: %s\n", operador[i].status);
            printf("\t Nivel operacional: %s\n", operador[i].nivel_operacional);
            printf("\t Operacoes realizadas: %d\n", operador[i].qtd_operacoes_realizadas);

            printf("\n\t Equipamentos atribuidos:\n");
            printf("\t ID 1: %s\n", operador[i].equipamento_ID[0]);
            printf("\t Tipo 1: %s\n\n", operador[i].equipamento_Tipo[0]);
            printf("\t ID 2: %s\n", operador[i].equipamento_ID[1]);
            printf("\t Tipo 2: %s\n", operador[i].equipamento_Tipo[1]);
            printf("\t----------------------------------------------------------------------------------------\n");

            encontrou = 1;
        }
    }

    if(encontrou == 0)
    {
        printf("\t Nenhum operador encontrado neste setor.\n\n");
        printf("\t----------------------------------------------------------------------------------------\n");
    }

    system("pause");
}

void Listar_Equipamentos_Setor(cadastro_e equipamento[], char setor[])
{
    int i, encontrou=0;

    printf("\t                                      EQUIPAMENTOS                                      \n");
    printf("\t========================================================================================\n");

    for(i = 0; i< num_equipamento; i++)
    {
        if(strcmp(equipamento[i].setor_associado,setor) == 0 && strcmp(equipamento[i].IDe, "\0") != 0)
        {
            encontrou = 1;
            printf("\t ID: %s\n", equipamento[i].IDe);
            printf("\t Tipo: %s\n", equipamento[i].tipo);
            printf("\t Estado Operacionais: %s\n", equipamento[i].estado_operacional);
            printf("\t----------------------------------------------------------------------------------------\n");
        }
    }
    if(encontrou == 0)
    {
        printf("\t Nenhum operador encontrado neste setor.\n\n");
        printf("\t----------------------------------------------------------------------------------------\n");
    }
    system("pause");
}

void atualizar_disponibilidade_operadores(int N, cadastro_o operador[], cadastro_e equipamento[], char registro[][500])
{
    int escolha;

    printf("\t========================================================================================\n");
    printf("\t                                                                              0-Voltar  \n");
    printf("\t                          ATUALIZAR DISPONIBILIDADE OPERADORES                          \n");
    printf("\t                                                                                        \n");
    printf("\t========================================================================================\n");
    printf("\n\t ID: %s",operador[N].IDo);
    printf("\n\t Status: %s",operador[N].status);
    printf("\n\n\t (1-Ativo | 2-Ocupado | 3-Inativo | 4-Bloqueado)\n");
    printf("\t Digite o novo status do operador(1 � 4):");
    scanf("%d",&escolha);
    LimpaBuffer();
    switch(escolha)
    {
    case 0:
        break;
    case 1:
        if(strcmp(operador[N].status, "Ativo") == 0)
        {
            printf("\n\n\t Status j� � %s \n\n",operador[N].status);
        }
        else
        {
            organizar_ocorrencias(registro);
            strcpy(registro[0], "Operador: ");
            strcat(registro[0], operador[N].nome_operador);
            strcat(registro[0], ", ID: ");
            strcat(registro[0], operador[N].IDo);
            strcat(registro[0], ", status: ");
            strcat(registro[0], operador[N].status);
            strcat(registro[0], " -> Ativo");
            strcpy(operador[N].status, "Ativo");
            printf("\n\n\t Novo Status: %s \n\n",operador[N].status);
        }
        break;

    case 2:
        if(strcmp(operador[N].status, "Ocupado") == 0)
        {
            printf("\n\n\t Status j� � %s \n\n",operador[N].status);
        }
        else
        {
            organizar_ocorrencias(registro);
            strcpy(registro[0], "Operador: ");
            strcat(registro[0], operador[N].nome_operador);
            strcat(registro[0], ", ID: ");
            strcat(registro[0], operador[N].IDo);
            strcat(registro[0], ", status: ");
            strcat(registro[0], operador[N].status);
            strcat(registro[0], " -> Ocupado");
            strcpy(operador[N].status, "Ocupado");
            printf("\n\n\t Novo Status: %s \n\n",operador[N].status);
        }
        break;

    case 3:
        if(strcmp(operador[N].status, "Inativo") == 0)
        {
            printf("\n\n\t Status j� � %s \n\n",operador[N].status);
        }
        else
        {
            organizar_ocorrencias(registro);
            strcpy(registro[0], "Operador: ");
            strcat(registro[0], operador[N].nome_operador);
            strcat(registro[0], ", ID: ");
            strcat(registro[0], operador[N].IDo);
            strcat(registro[0], ", status: ");
            strcat(registro[0], operador[N].status);
            strcat(registro[0], " -> Inativo");
            strcpy(operador[N].status, "Inativo");
            printf("\n\n\t Novo Status: %s \n\n",operador[N].status);
        }
        break;

    case 4:
        if(strcmp(operador[N].status, "Bloqueado") == 0)
        {
            printf("\n\n\t Status j� � %s \n\n",operador[N].status);
        }
        else
        {
            organizar_ocorrencias(registro);
            strcpy(registro[0], "Operador: ");
            strcat(registro[0], operador[N].nome_operador);
            strcat(registro[0], ", ID: ");
            strcat(registro[0], operador[N].IDo);
            strcat(registro[0], ", status: ");
            strcat(registro[0], operador[N].status);
            strcat(registro[0], " -> Bloqueado");
            strcpy(operador[N].status, "Bloqueado");
            printf("\n\n\t Novo Status: %s \n\n",operador[N].status);
        }
        break;

    default:
        printf("\n\n\t Status n�o encontrado \n\n");

    }
    system("pause");
}

void alterar_estado_operacional(int N, cadastro_e equipamento[], cadastro_o operador[], char Registro[][500])
{
    int i, escolha;

    printf("\t========================================================================================\n");
    printf("\t                                                                              0-Voltar  \n");
    printf("\t                      ATUALIZAR ESTADO OPERACIONAL DO EQUIPAMENTO                       \n");
    printf("\t                                                                                        \n");
    printf("\t========================================================================================\n");
    printf("\n\t ID: %s",equipamento[N].IDe);
    printf("\n\t Estado operacional: %s",equipamento[N].estado_operacional);
    printf("\n\n\t (1-Ativo | 2-Inativo | 3-Manuten��o)\n");
    printf("\t Digite o novo estado do equipamento(1 � 3):");
    scanf("%d",&escolha);
    LimpaBuffer();
    switch(escolha)
    {
    case 0:
        break;
    case 1:
        if(strcmp(equipamento[N].estado_operacional, "Ativo") == 0)
        {
            printf("\n\n\t Estado operacional j� � %s \n\n",equipamento[N].estado_operacional);
        }
        else
        {
            organizar_ocorrencias(Registro);
            strcpy(Registro[0], "Equipamento: ");
            strcat(Registro[0], equipamento[N].tipo);
            strcat(Registro[0], ", ID: ");
            strcat(Registro[0], equipamento[N].IDe);
            strcat(Registro[0], ", Estado operacional: ");
            strcat(Registro[0], equipamento[N].estado_operacional);
            strcat(Registro[0], " -> Ativo");

            if(strcmp(equipamento[N].nivel_prioridade, "Opera��o Critica") == 0 && strcmp(equipamento[N].estado_operacional, "Manuten��o") == 0)
            {
                atribuir_operador_equipamento_critico(N, operador, equipamento, Registro, &escolha);
                strcpy(equipamento[N].estado_operacional, "Ativo");
                printf("\n\n\t Novo Estado operacional: %s \n\n",equipamento[N].estado_operacional);
            }
            else
            {
                strcpy(equipamento[N].estado_operacional, "Ativo");
                printf("\n\n\t Novo Estado operacional: %s \n\n",equipamento[N].estado_operacional);
            }
        }
        break;

    case 2:
        if(strcmp(equipamento[N].estado_operacional, "Inativo") == 0)
        {
            printf("\n\n\t Estado operacional j� � %s \n\n",equipamento[N].estado_operacional);
        }
        else
        {
            organizar_ocorrencias(Registro);
            strcpy(Registro[0], "Equipamento: ");
            strcat(Registro[0], equipamento[N].tipo);
            strcat(Registro[0], ", ID: ");
            strcat(Registro[0], equipamento[N].IDe);
            strcat(Registro[0], ", Estado operacional: ");
            strcat(Registro[0], equipamento[N].estado_operacional);
            strcat(Registro[0], " -> Inativo");

            if(strcmp(equipamento[N].nivel_prioridade, "Opera��o Critica") == 0 && strcmp(equipamento[N].estado_operacional, "Manuten��o") == 0)
            {
                atribuir_operador_equipamento_critico(N, operador, equipamento, Registro, &escolha);
                strcpy(equipamento[N].estado_operacional, "Inativo");
                printf("\n\n\t Novo Estado operacional: %s \n\n",equipamento[N].estado_operacional);
            }
            else
            {
                strcpy(equipamento[N].estado_operacional, "Inativo");
                printf("\n\n\t Novo Estado operacional: %s \n\n",equipamento[N].estado_operacional);
            }
        }
        break;

    case 3:
        if(strcmp(equipamento[N].estado_operacional, "Manuten��o") == 0)
        {
            printf("\n\n\t Estado operacional j� � %s \n\n",equipamento[N].estado_operacional);
        }
        else
        {
            organizar_ocorrencias(Registro);
            strcpy(Registro[0], "Equipamento: ");
            strcat(Registro[0], equipamento[N].tipo);
            strcat(Registro[0], ", ID: ");
            strcat(Registro[0], equipamento[N].IDe);
            strcat(Registro[0], ", Estado operacional: ");
            strcat(Registro[0], equipamento[N].estado_operacional);
            strcat(Registro[0], " -> Manuten��o");

            strcpy(equipamento[N].estado_operacional, "Manuten��o");
            printf("\n\n\t Novo Estado operacional: %s \n\n",equipamento[N].estado_operacional);
            if(strcmp(equipamento[N].nivel_prioridade, "Opera��o Critica") == 0 && strcmp(equipamento[N].IDo, "\0") != 0)
            {
                i = Busca_IDo(equipamento[N].IDo, operador);
                strcpy(equipamento[N].IDo, "\0");
                if(strcmp(operador[i].equipamento_ID[0], equipamento[N].IDe) == 0)
                {
                    strcpy(operador[i].equipamento_ID[0], "\0");
                    strcpy(operador[i].equipamento_Tipo[0], "\0");
                    strcpy(operador[i].equipamento_Prioridade[0], "\0");
                }
                else
                {
                    strcpy(operador[i].equipamento_ID[1], "\0");
                    strcpy(operador[i].equipamento_Tipo[1], "\0");
                    strcpy(operador[i].equipamento_Prioridade[1], "\0;");
                }
            }
        }
        break;

    default:
        printf("\n\n\t Estado operacional n�o encontrado \n\n");

    }
    system("pause");
}

void atualizar_setor_equipamento(int N, cadastro_o operador[], cadastro_e equipamento[], char Registro[][500])
{
    int i, escolha, verificarIDO, encontrou=0;
    char setor[5], IDo_antigo[5], setor_antigo[5];

    verificarIDO = verificar_IDo(equipamento[N].IDo, operador, N);
    printf("\t========================================================================================\n");
    printf("\t                                                                              0-voltar  \n");
    printf("\t                            ATUALIZAR SETOR DOS EQUIPAMENTOS                            \n");
    printf("\t                                                                                        \n");
    printf("\t========================================================================================\n");
    printf("\t ID: %s", equipamento[N].IDe);
    printf("\n\t Tipo: %s", equipamento[N].tipo);
    printf("\n\t Setor: %s", equipamento[N].setor_associado);
    printf("\n\t Estado operacional: %s", equipamento[N].estado_operacional);
    printf("\n\t ID do operador: %s", equipamento[N].IDo);
    if(verificarIDO == -1)
    {
        printf(" (Sem operador)");
    }
    printf("\n\t Nivel de prioridade: %s", equipamento[N].nivel_prioridade);

    printf("\n\n\t (1- AX15 |2- FK42 |3- DR96 |4- BF28 |5- HP70)\n");
    printf("\t Digite o n�mero do setor do equipamento(1 � 5):");
    scanf("%d",&escolha);
    LimpaBuffer();
    if(escolha == 0)
    {
        return;
    }
    if(escolha<1 || escolha>5)
    {
        printf("\t Setor n�o existe !\n\n");
    }
    else
    {
        Busca_setor(setor, escolha);
        strcpy(setor_antigo, equipamento[N].setor_associado);
        strcpy(equipamento[N].setor_associado, setor);
        printf("\t Novo setor do equipamento: %s", equipamento[N].setor_associado);
        strcpy(IDo_antigo, equipamento[N].IDo);
        strcpy(equipamento[N].IDo, "\0");
        system("pause");
        if(strcmp(equipamento[N].nivel_prioridade, "Opera��o Critica") == 0 && strcmp(equipamento[N].estado_operacional, "Manuten��o") != 0)
        {
            atribuir_operador_equipamento_critico(N, operador, equipamento, Registro, &encontrou);
            if(encontrou == 0)
            {
                strcpy(equipamento[N].setor_associado, setor_antigo);
                strcpy(equipamento[N].IDo, IDo_antigo);
            }
            else
            {
                organizar_ocorrencias(Registro);
                strcpy(Registro[0], "Equipamento: ");
                strcat(Registro[0], equipamento[N].tipo);
                strcat(Registro[0], ", ID: ");
                strcat(Registro[0], equipamento[N].IDe);
                strcat(Registro[0], ", setor: ");
                strcat(Registro[0], setor_antigo);
                strcat(Registro[0], " -> ");
                strcat(Registro[0], equipamento[N].setor_associado);
                i = Busca_IDo(IDo_antigo, operador);
                if(strcmp(operador[i].equipamento_ID[0], equipamento[N].IDe) == 0)
                {
                    strcpy(operador[i].equipamento_ID[0], "\0");
                    strcpy(operador[i].equipamento_Tipo[0], "\0");
                    strcpy(operador[i].equipamento_Prioridade[0], "\0");
                }
                else
                {
                    strcpy(operador[i].equipamento_ID[1], "\0");
                    strcpy(operador[i].equipamento_Tipo[1], "\0");
                    strcpy(operador[i].equipamento_Prioridade[1], "\0");
                }
            }
        }
        else
        {
            organizar_ocorrencias(Registro);
            strcpy(Registro[0], "Equipamento: ");
            strcat(Registro[0], equipamento[N].tipo);
            strcat(Registro[0], ", ID: ");
            strcat(Registro[0], equipamento[N].IDe);
            strcat(Registro[0], ", setor: ");
            strcat(Registro[0], setor_antigo);
            strcat(Registro[0], " -> ");
            strcat(Registro[0], equipamento[N].setor_associado);
            i = Busca_IDo(IDo_antigo, operador);
            if(strcmp(operador[i].equipamento_ID[0], equipamento[N].IDe) == 0)
            {
                strcpy(operador[i].equipamento_ID[0], "\0");
                strcpy(operador[i].equipamento_Tipo[0], "\0");
                strcpy(operador[i].equipamento_Prioridade[0], "\0");
            }
            else
            {
                strcpy(operador[i].equipamento_ID[1], "\0");
                strcpy(operador[i].equipamento_Tipo[1], "\0");
                strcpy(operador[i].equipamento_Prioridade[1], "\0");
            }
        }
    }
}

void desativar_registros(cadastro_o operador[], cadastro_e equipa[], int *escolha, char registro[][500])
{
    int i, N, encontrou=0;
    char ID[5];

    do
    {
        printf("\t========================================================================================\n");
        printf("\t                                                                              0-Voltar  \n");
        printf("\t                                  DESATIVAR CADASTRO                                    \n");
        printf("\t                                                                                        \n");
        printf("\t========================================================================================\n");
        printf("\t (1-operador | 2-equipamento)\n");
        printf("\t Escolha:");
        scanf("%d",escolha);
        LimpaBuffer();
        switch(*escolha)
        {
        case 0:
            system("cls");
            break;

        case 1:
            system("cls");
            printf("\t========================================================================================\n");
            printf("\t                                                                              0-Voltar  \n");
            printf("\t                             DESATIVAR CADASTRO OPERADOR                                \n");
            printf("\t                                                                                        \n");
            printf("\t========================================================================================\n");
            printf("\n\t ID(4 digitos):");
            fgets(ID, sizeof(ID), stdin);
            ID[strcspn(ID, "\n")] = '\0';
            i = Busca_IDo(ID, operador);
            if(i == -1)
            {
                printf("\n\t ID n�o existe\n\n");
                system("pause");
                system("cls");
            }
            else
            {
                printf("\t ID: %s\n", operador[i].IDo);
                printf("\t Nome: %s\n", operador[i].nome_operador);
                printf("\t Setor: %s\n", operador[i].setor);
                printf("\t nivel operacional: %s\n", operador[i].nivel_operacional);
                printf("\t status: %s\n", operador[i].status);
                printf("\t quantidade de opera��es realizadas: %d\n", operador[i].qtd_operacoes_realizadas);

                printf("\t (1-desativar | 2-Cancelar opera��o)\n");
                printf("\t Escolha:");
                scanf("%d",escolha);
                LimpaBuffer();
                if(*escolha == 0)
                {
                    break;
                }
                if(*escolha == 1)
                {
                    organizar_ocorrencias(registro);
                    strcpy(registro[0], "Operador: ");
                    strcat(registro[0], operador[i].nome_operador);
                    strcat(registro[0], ", ID: ");
                    strcat(registro[0], operador[i].IDo);
                    strcat(registro[0], ", foi desativado com sucesso");

                    strcpy(operador[i].IDo, "\0");
                    strcpy(operador[i].nome_operador, "\0");
                    strcpy(operador[i].setor, "X");
                    strcpy(operador[i].nivel_operacional, "\0");
                    strcpy(operador[i].status, "\0");
                    operador[i].qtd_operacoes_realizadas = 0;
                    if(strcmp(operador[i].equipamento_Prioridade[0], "Opera��o Critica") == 0 || strcmp(operador[i].equipamento_Prioridade[1], "Opera��o Critica") == 0)
                    {
                        if(strcmp(operador[i].equipamento_Prioridade[0], "Opera��o Critica") == 0)
                        {
                            N = Busca_IDe(operador[i].equipamento_ID[0], equipa);
                            atribuir_operador_equipamento_critico(N, operador, equipa, registro, &encontrou);
                            if(encontrou == 0)
                            {
                                strcpy(equipa[N].nivel_prioridade, "Opera��o Importante");
                            }
                        }
                        else
                        {
                            N = Busca_IDe(operador[i].equipamento_ID[1], equipa);
                            atribuir_operador_equipamento_critico(N, operador, equipa, registro, &encontrou);
                            if(encontrou == 0)
                            {
                                strcpy(equipa[N].nivel_prioridade, "Opera��o Importante");
                            }
                        }

                    }

                    printf("\n\n\t DESATIVADO COM SUCESSO \n");
                    printf("\t ID: %s\n", operador[i].IDo);
                    printf("\t Nome: %s\n", operador[i].nome_operador);
                    printf("\t Setor: %s\n", operador[i].setor);
                    printf("\t nivel operacional: %s\n", operador[i].nivel_operacional);
                    printf("\t status: %s\n", operador[i].status);
                    printf("\t quantidade de opera��es realizadas: %d\n\n", operador[i].qtd_operacoes_realizadas);
                    system("pause");
                    system("cls");
                }

            }

            system("cls");
            break;

        case 2:
            system("cls");
            printf("\t========================================================================================\n");
            printf("\t                                                                              0-Voltar  \n");
            printf("\t                           DESATIVAR REGISTRO EQUIPAMENTO                               \n");
            printf("\t                                                                                        \n");
            printf("\t========================================================================================\n");
            printf("\n\t ID(1 letra 2 digitos):");
            fgets(ID, sizeof(ID), stdin);
            ID[strcspn(ID, "\n")] = '\0';
            i = Busca_IDe(ID, equipa);
            if(i == -1)
            {
                printf("\t ID n�o existe\n\n");
            }
            else
            {
                printf("\t ID: %s\n", equipa[i].IDe);
                printf("\t Tipo: %s\n", equipa[i].tipo);
                printf("\t Setor: %s\n", equipa[i].setor_associado);
                printf("\t Estado operacional: %s\n", equipa[i].estado_operacional);
                printf("\t Nivel de prioridade: %s\n", equipa[i].nivel_prioridade);
                printf("\t ID operador: %s\n", equipa[i].IDo);

                printf("\t (1-Desativar | 2-N�o desativar)\n");
                printf("\t Escolha:");
                scanf("%d",escolha);
                LimpaBuffer();
                if(*escolha == 1)
                {
                    organizar_ocorrencias(registro);
                    strcpy(registro[0], "Equipamento: ");
                    strcat(registro[0], equipa[i].tipo);
                    strcat(registro[0], ", ID: ");
                    strcat(registro[0], equipa[i].IDe);
                    strcat(registro[0], ", foi desativado com sucesso");

                    strcpy(equipa[i].IDe, "\0");
                    strcpy(equipa[i].tipo, "\0");
                    strcpy(equipa[i].setor_associado, "\0");
                    strcpy(equipa[i].estado_operacional, "\0");
                    strcpy(equipa[i].nivel_prioridade, "\0");
                    if(strcmp(equipa[i].IDo, "\0") !=0)
                    {
                        N = Busca_IDo(equipa[i].IDo, operador);
                        if(strcmp(operador[N].equipamento_ID[0], equipa[i].IDe) == 0)
                        {
                            strcpy(operador[N].equipamento_ID[0], "\0");
                            strcpy(operador[N].equipamento_Tipo[0], "\0");
                            strcpy(operador[N].equipamento_Prioridade[0], "\0");
                        }
                        else
                        {
                            strcpy(operador[N].equipamento_ID[1], "\0");
                            strcpy(operador[N].equipamento_Tipo[1], "\0");
                            strcpy(operador[N].equipamento_Prioridade[1], "\0");
                        }
                        strcpy(equipa[i].IDo, "\0");
                    }

                    printf("\n\n\t DESATIVADO COM SUCESSO \n");
                    printf("\t ID: %s\n", equipa[i].IDe);
                    printf("\t Tipo: %s\n", equipa[i].tipo);
                    printf("\t Setor: %s\n", equipa[i].setor_associado);
                    printf("\t Estado operacional: %s\n", equipa[i].estado_operacional);
                    printf("\t Nivel de prioridade: %s\n\n", equipa[i].nivel_prioridade);
                    printf("\t ID operador: %s\n", equipa[i].IDo);
                }

            }

            system("cls");
            break;
        }

    }while(*escolha != 0);

}

void Cadastrar_OP(cadastro_o operador[], int i, char registro[][500])
{
    int escolha, verificaID, verificaNOME, verificaS, verificaN, verificaST;

    char sobrenome[35];


    do
    {
        printf("\t========================================================================================\n");
        printf("\t                                                                                        \n");
        printf("\t                                 CADASTRO DE OPERADORES                                 \n");
        printf("\t                                                                                        \n");
        printf("\t========================================================================================\n");

        printf("\t Digite o ID do operador(4 digitos):");
        fgets(operador[i].IDo, sizeof(operador[i].IDo), stdin);
        operador[i].IDo[strcspn(operador[i].IDo, "\n")]='\0';
        LimpaBuffer();

        printf("\n\t Digite o nome do operador:");
        fgets(operador[i].nome_operador, sizeof(operador[i].nome_operador), stdin);
        operador[i].nome_operador[strcspn(operador[i].nome_operador, "\n")]='\0';
        LimpaBuffer();

        printf("\t Digite o sobrenome do operador:");
        fgets(sobrenome, sizeof(sobrenome), stdin);
        sobrenome[strcspn(sobrenome, "\n")]='\0';
        LimpaBuffer();

        printf("\t (1-AX15 | 2-FK42 | 3-DR96 | 4-BF28 | 5- HP70)\n");
        printf("\t Digite o setor do operador(1 � 5):");
        scanf("%d",&escolha);
        LimpaBuffer();
        switch(escolha)
        {
        case 1:
            strcpy(operador[i].setor, "AX15");
            verificaS = 1;
            break;

        case 2:
            strcpy(operador[i].setor, "FK42");
            verificaS = 1;
            break;

        case 3:
            strcpy(operador[i].setor, "DR96");
            verificaS = 1;
            break;

        case 4:
            strcpy(operador[i].setor, "BF28");
            verificaS = 1;
            break;

        case 5:
            strcpy(operador[i].setor, "HP70");
            verificaS = 1;
            break;

        default:
            strcpy(operador[i].setor, "\0");
            verificaS = 0;
            break;
        }

        printf("\n\t (1-Gradua��o | 2-Mestrado | 3-Doutorado)\n");
        printf("\t Digite o nivel operacional do operador(1 � 3):");
        scanf("%d",&escolha);
        LimpaBuffer();
        switch(escolha)
        {
        case 1:
            strcpy(operador[i].nivel_operacional, "Graduado");
            verificaN = 1;
            break;

        case 2:
            strcpy(operador[i].nivel_operacional, "Mestrado");
            verificaN = 1;
            break;

        case 3:
            strcpy(operador[i].nivel_operacional, "Doutorado");
            verificaN = 1;
            break;

        default:
            strcpy(operador[i].nivel_operacional, "\0");
            verificaN = 0;
            break;
        }

        printf("\n\t (1-Ativo | 2-Ocupado | 3-Inativo | 4-Bloqueado)\n");
        printf("\t Digite o status do operador(1 � 4):");
        scanf("%d",&escolha);
        LimpaBuffer();
        switch(escolha)
        {
        case 1:
            strcpy(operador[i].status, "Ativo");
            verificaST = 1;
            break;

        case 2:
            strcpy(operador[i].status, "Ocupado");
            verificaST = 1;
            break;

        case 3:
            strcpy(operador[i].status, "Inativo");
            verificaST = 1;
            break;

        case 4:
            strcpy(operador[i].status, "Bloqueado");
            verificaST = 1;
            break;

        default:
            strcpy(operador[i].status, "\0");
            verificaST = 0;
        }

        printf("\n\t Digite a quantidade de opera��es realizadas pelo operador:");
        scanf("%d",&operador[i].qtd_operacoes_realizadas);
        LimpaBuffer();

        system("cls");

        verificaID = verificar_IDo(operador[i].IDo, operador, i);
        operador[i].nome_operador[0] = toupper(operador[i].nome_operador[0]);
        sobrenome[0] = toupper(sobrenome[0]);
        verificaNOME = verificar_Nome(operador[i].nome_operador) * verificar_Nome(sobrenome);
        strcat(operador[i].nome_operador, " ");
        strcat(operador[i].nome_operador, sobrenome);
        if(operador[i].qtd_operacoes_realizadas < 0)
        {
            operador[i].qtd_operacoes_realizadas =0;
        }

        if(verificaID==-1 || verificaNOME==0 || verificaS==0 || verificaN==0 || verificaST==0)
        {
            printf("\t========================================================================================\n");
            printf("\t                                                                                        \n");
            printf("\t                                   FALHA DO CADASTRO                                    \n");
            printf("\t                                                                                        \n");
            printf("\t========================================================================================\n");

            printf("\t ID: %s ", operador[i].IDo);
            if(verificaID == -1)
            {
                printf("Falha !\n");
            }
            else
            {
                printf("OK\n");
            }

            printf("\t Nome: %s ", operador[i].nome_operador);
            if(verificaNOME == 0)
            {
                printf("Falha !\n");
            }
            else
            {
                printf("OK\n");
            }

            printf("\t Setor: %s ", operador[i].setor);
            if(verificaS == 0)
            {
                printf("Falha !\n");
            }
            else
            {
                printf("OK\n");
            }

            printf("\t nivel operacional: %s ", operador[i].nivel_operacional);
            if(verificaN == 0)
            {
                printf("Falha !\n");
            }
            else
            {
                printf("OK\n");
            }

            printf("\t status: %s ", operador[i].status);
            if(verificaST == 0)
            {
                printf("Falha !\n");
            }
            else
            {
                printf("OK\n");
            }

            printf("\t quantidade de opera��es realizadas: %d OK", operador[i].qtd_operacoes_realizadas);
            printf("\n\t Deseja tentar novamente(0-N�o | 1-Sim):");
            scanf("%d",&escolha);

            system("cls");
        }
        else
        {
            break;
        }
    }while(escolha == 1);
    if(escolha == 0)
    {
        strcpy(operador[i].IDo, "\0");
        strcpy(operador[i].nome_operador, "\0");
        strcpy(operador[i].setor, "\0");
        strcpy(operador[i].nivel_operacional, "\0");
        strcpy(operador[i].status, "\0");
        operador[i].qtd_operacoes_realizadas = 0;
        return;
    }

    organizar_ocorrencias(registro);
    strcpy(registro[0], "Operador: ");
    strcat(registro[0], operador[i].nome_operador);
    strcat(registro[0], ", ID: ");
    strcat(registro[0], operador[i].IDo);
    strcat(registro[0], ", foi cadastrdo com sucesso");

    printf("\t========================================================================================\n");
    printf("\t                                                                                        \n");
    printf("\t                                 CADASTRO BEM SUCEDIDO                                  \n");
    printf("\t                                                                                        \n");
    printf("\t========================================================================================\n");
    printf("\t ID: %s\n", operador[i].IDo);
    printf("\t Nome: %s\n", operador[i].nome_operador);
    printf("\t Setor: %s\n", operador[i].setor);
    printf("\t nivel operacional: %s\n", operador[i].nivel_operacional);
    printf("\t status: %s\n", operador[i].status);
    printf("\t quantidade de opera��es realizadas: %d\n\n", operador[i].qtd_operacoes_realizadas);
    system("pause");
    system("cls");
}

void Cadastrar_EQ(cadastro_e equipamento[], int i, cadastro_o operador[], char Registro[][500])
{
    int escolha, verificaID, verificaTIPO, verificaS, verificaES, verificaP, verificaIDO, encontrou;

    do
    {
        printf("\t========================================================================================\n");
        printf("\t                                                                                        \n");
        printf("\t                                 CADASTRO DE equipamento                                \n");
        printf("\t                                                                                        \n");
        printf("\t========================================================================================\n");

        printf("\t Digite o ID do equipamento(1 letra 2 digitos):");
        fgets(equipamento[i].IDe, sizeof(equipamento[i].IDe), stdin);
        equipamento[i].IDe[strcspn(equipamento[i].IDe, "\n")]='\0';
        LimpaBuffer();

        printf("\t (1-Bra�o Robotico | 2- | 3- | 4- | 5-)");
        printf("\n\t Digite o tipo do equipamento:");
        scanf("%d",&escolha);
        LimpaBuffer();
        switch(escolha)
        {
        case 1:
            strcpy(equipamento[i].tipo, "Bra�o Rob�tico");
            verificaTIPO = 1;
            break;

        case 2:
            strcpy(equipamento[i].tipo, "Drone");
            verificaTIPO = 1;
            break;

        case 3:
            strcpy(equipamento[i].tipo, "Sensor");
            verificaTIPO = 1;
            break;

        case 4:
            strcpy(equipamento[i].tipo, "Scanner");
            verificaTIPO = 1;
            break;

        case 5:
            strcpy(equipamento[i].tipo, "Maquinario");
            verificaTIPO = 1;
            break;

        default:
            strcpy(equipamento[i].tipo, "\0");
            verificaTIPO = 0;
            break;
        }

        printf("\n\t (1-AX15 | 2-FK42 | 3-DR96 | 4-BF28 | 5- HP70)\n");
        printf("\t Digite o setor do equipamento:");
        scanf("%d",&escolha);
        LimpaBuffer();
        switch(escolha)
        {
        case 1:
            strcpy(equipamento[i].setor_associado, "AX15");
            verificaS = 1;
            break;

        case 2:
            strcpy(equipamento[i].setor_associado, "FK42");
            verificaS = 1;
            break;

        case 3:
            strcpy(equipamento[i].setor_associado, "DR96");
            verificaS = 1;
            break;

        case 4:
            strcpy(equipamento[i].setor_associado, "BF28");
            verificaS = 1;
            break;

        case 5:
            strcpy(equipamento[i].setor_associado, "HP70");
            verificaS = 1;
            break;

        default:
            strcpy(equipamento[i].setor_associado, "\0");
            verificaS = 0;
            break;
        }

        printf("\n\t (1-Ativo | 2-Inativo | 3-Manuten��o)\n");
        printf("\t Digite o estado operacional do equipamento:");
        scanf("%d",&escolha);
        LimpaBuffer();
        switch(escolha)
        {
        case 1:
            strcpy(equipamento[i].estado_operacional, "Ativo");
            verificaES = 1;
            break;

        case 2:
            strcpy(equipamento[i].estado_operacional, "Inativo");
            verificaES = 1;
            break;

        case 3:
            strcpy(equipamento[i].estado_operacional, "Manuten��o");
            verificaES = 1;
            break;

        default:
            strcpy(equipamento[i].estado_operacional, "\0");
            verificaES = 0;
            break;
        }

        printf("\n\t (1-Alta | 2-M�dia | 3-Baixa)\n");
        printf("\t Digite o nivel de prioridade do equipamento:");
        scanf("%d",&escolha);
        LimpaBuffer();
        switch(escolha)
        {
        case 1:
            strcpy(equipamento[i].nivel_prioridade, "Opera��o Critica");
            verificaP = 1;
            break;

        case 2:
            strcpy(equipamento[i].nivel_prioridade, "Opera��o Importante");
            verificaP = 1;
            break;

        case 3:
            strcpy(equipamento[i].nivel_prioridade, "Opera��o Simples");
            verificaP = 1;
            break;

        default:
            strcpy(equipamento[i].nivel_prioridade, "\0");
            verificaP = 0;
            break;
        }

        printf("\t Digite o ID do operador(4 digitos):");
        fgets(equipamento[i].IDo, sizeof(equipamento[i].IDo), stdin);
        equipamento[i].IDo[strcspn(equipamento[i].IDo, "\n")]='\0';
        LimpaBuffer();

        system("cls");

        equipamento[i].IDe[0] = toupper(equipamento[i].IDe[0]);
        verificaID = verificar_IDe(equipamento[i].IDe, equipamento, i);
        verificaIDO = Busca_IDo(equipamento[i].IDo, operador);
        if(verificaIDO == -1)
        {
            strcpy(equipamento[i].IDo, "\0");
        }
        else
        {
            if(strcmp(equipamento[i].setor_associado, operador[verificaIDO].setor) != 0)
            {
                strcpy(equipamento[i].IDo, "\0");
            }
        }

        if(verificaID==-1 || verificaTIPO==0 || verificaS==0 || verificaES==0 || verificaP==0)
        {
            printf("\t========================================================================================\n");
            printf("\t                                                                                        \n");
            printf("\t                                   FALHA DO CADASTRO                                    \n");
            printf("\t                                                                             X = Vazio  \n");
            printf("\t========================================================================================\n");

            printf("\t ID: %s ", equipamento[i].IDe);
            if(verificaID == -1)
            {
                printf("Falha !\n");
            }
            else
            {
                printf("OK\n");
            }

            printf("\t Tipo: %s ", equipamento[i].tipo);
            if(verificaTIPO == 0)
            {
                printf("Falha !\n");
            }
            else
            {
                printf("OK\n");
            }

            printf("\t Setor: %s ", equipamento[i].setor_associado);
            if(verificaS == 0)
            {
                printf("Falha !\n");
            }
            else
            {
                printf("OK\n");
            }

            printf("\t Estado operacional: %s ", equipamento[i].estado_operacional);
            if(verificaES == 0)
            {
                printf("Falha !\n");
            }
            else
            {
                printf("OK\n");
            }

            printf("\t Nivel de prioridade: %s ", equipamento[i].nivel_prioridade);
            if(verificaP == 0)
            {
                printf("Falha !\n");
            }
            else
            {
                printf("OK\n");
            }

            printf("\t ID do operador: %s ", equipamento[i].IDo);
            if(verificaIDO == -1)
            {
                printf("(Sem operador)\n");
            }
            else
            {
                printf("OK\n");
            }

            printf("\n\t Deseja tentar novamente(0-N�o | 1-Sim):");
            scanf("%d",&escolha);
            LimpaBuffer();

            system("cls");
        }
        else
        {
            break;
        }
    }while(escolha == 1);
    if(escolha == 0)
    {
        strcpy(equipamento[i].IDe, "\0");
        strcpy(equipamento[i].tipo, "\0");
        strcpy(equipamento[i].setor_associado, "\0");
        strcpy(equipamento[i].estado_operacional, "\0");
        strcpy(equipamento[i].IDo, "\0");
        strcpy(equipamento[i].nivel_prioridade, "\0");
        return;
    }

    if(strcmp(equipamento[i].nivel_prioridade, "Opera��o Critica") == 0 && strcmp(equipamento[i].estado_operacional, "Manuten��o") != 0)
    {
        atribuir_operador_equipamento_critico(i, operador, equipamento, Registro, &encontrou);
    }

    organizar_ocorrencias(Registro);
    strcpy(Registro[0], "Equipamento: ");
    strcat(Registro[0], equipamento[i].tipo);
    strcat(Registro[0], ", ID: ");
    strcat(Registro[0], equipamento[i].IDe);
    strcat(Registro[0], ", foi cadastrdo com sucesso");

    printf("\t========================================================================================\n");
    printf("\t                                                                                        \n");
    printf("\t                                 CADASTRO BEM SUCEDIDO                                  \n");
    printf("\t                                                                                        \n");
    printf("\t========================================================================================\n");
    printf("\t ID: %s\n", equipamento[i].IDe);
    printf("\t Tipo: %s\n", equipamento[i].tipo);
    printf("\t Setor associado: %s\n", equipamento[i].setor_associado);
    printf("\t Estado operacional: %s\n", equipamento[i].estado_operacional);
    printf("\t Nivel de prioridade: %s\n", equipamento[i].nivel_prioridade);
    printf("\t ID do operador: %s", equipamento[i].IDo);
    if(verificaIDO == -1)
    {
        printf("(Sem operador)\n");
    }
    else
    {

    }
    system("pause");
    system("cls");
}

void Listar_Operadores(cadastro_o operador[])
{
    int i=0, c=2, encontrou=0, escolha=2;

    system("cls");

    while(escolha == 1 || escolha == 2)
    {

        if(strcmp(operador[i].IDo, "\0") != 0)
        {
            encontrou = 1;
            printf("\t========================================================================================\n");
            printf("\t                                                                              0-voltar  \n");
            printf("\t                                RELATORIO DE OPERADORES                                 \n");
            printf("\t  1-Anterior                                                                 2-Pr�ximo  \n");
            printf("\t========================================================================================\n");
            printf("\t ID: %s\n", operador[i].IDo);
            printf("\t Nome: %s\n", operador[i].nome_operador);
            printf("\t Setor: %s\n", operador[i].setor);
            printf("\t Nivel operacional: %s\n", operador[i].nivel_operacional);
            printf("\t Status: %s\n", operador[i].status);
            printf("\t Operacoes realizadas: %d\n", operador[i].qtd_operacoes_realizadas);
            printf("\n\t Escolha:");
            c = scanf("%d",&escolha);
            LimpaBuffer();
            system("cls");
        }
        if(escolha == 1)
        {
            i--;
            if(i < 0)
            {
                i = 0;
            }
        }
        if(c == 0)
        {
            break;
        }
        if(escolha == 2)
        {
            if(i == num_operadores-1)
            {
                i=0;
                if(encontrou == 0)
                {
                    printf("\t========================================================================================\n");
                    printf("\t                                                                                        \n");
                    printf("\t                                RELATORIO DE OPERADORES                                 \n");
                    printf("\t                                                                                        \n");
                    printf("\t========================================================================================\n");
                    printf("\t Nenhum operador cadastrado.\n\n\n");
                    break;
                }
            }
            else
            {
                i++;
            }
        }
    }
    system("pause");
    system("cls");
}

int main()
{
    setlocale(LC_ALL, "portuguese");

    int i, j, c, escolha, encontrou=0, maior[5];

    char NomeBusca[70], SetorBusca[5], IDbusca[5], Registro[10][500]= {"\0", "\0", "\0", "\0", "\0", "\0", "\0", "\0", "\0", "\0"};

    cadastro_o operador[num_operadores];

    cadastro_e modulo[num_equipamento];


    for(i = 0; i < num_operadores; i++)
    {
        strcpy(operador[i].IDo, "\0");
        strcpy(operador[i].nome_operador, "\0");
        strcpy(operador[i].setor, "\0");
        strcpy(operador[i].nivel_operacional, "\0");
        strcpy(operador[i].status, "\0");
        operador[i].qtd_operacoes_realizadas = 0;
        strcpy(operador[i].equipamento_ID[0], "\0");
        strcpy(operador[i].equipamento_ID[1], "\0");
        strcpy(operador[i].equipamento_Tipo[0], "\0");
        strcpy(operador[i].equipamento_Tipo[1], "\0");
        strcpy(operador[i].equipamento_Prioridade[0], "\0");
        strcpy(operador[i].equipamento_Prioridade[1], "\0");
    }
    for(i = 0; i < num_equipamento; i++)
    {
        strcpy(modulo[i].IDe, "\0");
        strcpy(modulo[i].tipo, "\0");
        strcpy(modulo[i].setor_associado, "\0");
        strcpy(modulo[i].estado_operacional, "\0");
        strcpy(modulo[i].IDo, "\0");
        strcpy(modulo[i].nivel_prioridade, "\0");
    }

    do
    {

        printf("\t========================================================================================\n");
        printf("\t                                                                   6-Fechar o programa  \n");
        printf("\t                                                                                        \n");
        printf("\t              SEJA BEM-VINDO A CENTRAL DE OPERACOES AUTONOMAS - SETOR VX27              \n");
        printf("\t                                                                                        \n");
        printf("\t                                                                                        \n");
        printf("\t========================================================================================\n");
        printf("\t Fun��o:                                                                                \n");
        printf("\t========================================================================================\n");
        printf("\t 1-Atualizar o sistema                                                                  \n");
        printf("\t 2-Consultar registros                                                                  \n");
        printf("\t 3-Cadastro de operadores                                                               \n");
        printf("\t 4-Cadastro de equipamentos                                                             \n");
        printf("\t 5-Consultar relatorios operacionais                                                    \n");
        printf("\t========================================================================================\n");
        printf("\t Digite o numero da funcao que deseja executar:");
        c=scanf("%d",&escolha);
        LimpaBuffer();
        system("cls");

        switch(escolha)
        {
        case 1:

            do
            {
                system("cls");
                printf("\t========================================================================================\n");
                printf("\t                                                                              0-voltar  \n");
                printf("\t                                                                                        \n");
                printf("\t                                 ATUALIZA��O DO SISTEMA                                 \n");
                printf("\t                                                                                        \n");
                printf("\t                                                                                        \n");
                printf("\t========================================================================================\n");
                printf("\t O que deseja ATUALIZAR?                                                                \n");
                printf("\t========================================================================================\n");
                printf("\t 1-Estado operacional de um equipamento                                                 \n");
                printf("\t 2-Disponibilidade de operadores                                                        \n");
                printf("\t 3-Setor de um equipamento                                                              \n");
                printf("\t 4-Registros das ocorrencias                                                            \n");
                printf("\t 5-Desativar registros                                                                  \n");
                printf("\t========================================================================================\n");
                printf("\t Digite o numero da funcao que deseja executar:");
                c=scanf("%d",&escolha);
                LimpaBuffer();
                system("cls");

                switch(escolha)
                {
                case 0:
                    break;

                case 1:
                    system("cls");
                    printf("\t========================================================================================\n");
                    printf("\t                                                                              0-voltar  \n");
                    printf("\t                      ATUALIZAR ESTADO OPERACIONAL DO EQUIPAMENTO                       \n");
                    printf("\t                                                                                        \n");
                    printf("\t========================================================================================\n");
                    printf("\n\t ID(1 letra 2 digitos):");
                    fgets(IDbusca, sizeof(IDbusca), stdin);
                    IDbusca[strcspn(IDbusca, "\n")] = '\0';
                    i = Busca_IDe(IDbusca, modulo);
                    if(strcmp(IDbusca,"0") == 0)
                    {
                        break;
                    }
                    if(i == -1)
                    {
                        printf("\n\t ID n�o existe \n\n");
                        system("pause");
                        system("cls");
                    }
                    else
                    {
                        system("cls");
                        alterar_estado_operacional(i, modulo, operador, Registro);
                        system("cls");
                    }
                    break;

                case 2:
                    system("cls");
                    printf("\t========================================================================================\n");
                    printf("\t                                                                              0-voltar  \n");
                    printf("\t                          ATUALIZAR DISPONIBILIDADE OPERADORES                          \n");
                    printf("\t                                                                                        \n");
                    printf("\t========================================================================================\n");
                    printf("\n\t ID(4 digitos):");
                    fgets(IDbusca, sizeof(IDbusca), stdin);
                    IDbusca[strcspn(IDbusca, "\n")] = '\0';
                    i = Busca_IDo(IDbusca, operador);
                    if(strcmp(IDbusca,"0") == 0)
                    {
                        break;
                    }
                    if(i == -1)
                    {
                        printf("\n\t ID n�o existe \n\n");
                        system("pause");
                        system("cls");
                    }
                    else
                    {
                        system("cls");
                        atualizar_disponibilidade_operadores(i, operador, modulo, Registro);
                        system("cls");
                    }
                    break;

                case 3:
                    system("cls");
                    printf("\t========================================================================================\n");
                    printf("\t                                                                              0-voltar  \n");
                    printf("\t                            ATUALIZAR SETOR DOS EQUIPAMENTOS                            \n");
                    printf("\t                                                                                        \n");
                    printf("\t========================================================================================\n");
                    printf("\n\t ID(1 letra 2 digitos):");
                    fgets(IDbusca, sizeof(IDbusca), stdin);
                    IDbusca[strcspn(IDbusca, "\n")] = '\0';
                    i = Busca_IDe(IDbusca, modulo);
                    if(strcmp(IDbusca,"0") == 0)
                    {
                        break;
                    }
                    if(i == -1)
                    {
                        printf("\n\t ID n�o existe \n\n");
                        system("pause");
                        system("cls");
                    }
                    else
                    {
                        system("cls");
                        atualizar_setor_equipamento(i, operador, modulo, Registro);
                        system("cls");
                    }
                    break;

                case 4:
                    system("cls");
                    printf("\t========================================================================================\n");
                    printf("\t                                                                                        \n");
                    printf("\t                            REGISTRO DAS ULTIMAS OCORRENCIAS                            \n");
                    printf("\t                                                                                        \n");
                    printf("\t========================================================================================\n");
                    for(i=0; i<10; i++)
                    {
                        if(strcmp(Registro[i], "\0") != 0)
                        {
                            encontrou = 1;
                            i++;
                            printf("\n\t Registro %d", i);
                            i--;
                            printf("\n\n\t %s", Registro[i]);
                            printf("\n\t----------------------------------------------------------------------------------------\n");
                        }
                    }
                    if(encontrou == 0)
                    {
                        printf("\n\t Sem ocorrencias recentes\n\n");
                    }
                    encontrou = 0;
                    system("pause");
                    break;

                case 5:
                    desativar_registros(operador, modulo, &escolha, Registro);
                    if(escolha == 0)
                    {
                        escolha++;
                    }
                    break;

                default:
                    system("cls");
                    printf("\t Fun��o %d n�o existe !\n\n", escolha);
                    system("pause");
                    system("cls");
                }

            }while(escolha != 0);
        break;

        case 2:

            do
            {
                system("cls");
                printf("\t========================================================================================\n");
                printf("\t                                                                              0-Voltar  \n");
                printf("\t                                                                                        \n");
                printf("\t                                  CONSULTAR REGISTROS                                   \n");
                printf("\t                                                                                        \n");
                printf("\t                                                                                        \n");
                printf("\t========================================================================================\n");
                printf("\t O que deseja CONSULTAR?:                                                               \n");
                printf("\t========================================================================================\n");
                printf("\t 1-Pesquisar operadores livres                                                          \n");
                printf("\t 2-Pesquisar estado operacional de um equipamento                                       \n");
                printf("\t 3-Atribuir equipamento para um operador em setor especifico                            \n");
                printf("\t                                                                                        \n");
                printf("\t                                                                                        \n");
                printf("\t========================================================================================\n");
                printf("\t Digite o numero da funcao que deseja executar:");
                c=scanf("%d",&escolha);
                LimpaBuffer();
                system("cls");

                switch(escolha)
                {
                case 0:
                    break;

                case 1:
                    system("cls");
                    printf("\t========================================================================================\n");
                    printf("\t                                                                              0-Voltar  \n");
                    printf("\t                              PESQUISAR OPERADORES LIVRES                               \n");
                    printf("\t                                                                                        \n");
                    printf("\t========================================================================================\n");
                    printf("\t Pesquisar por(1-ID | 2-Nome):");
                    scanf("%d",&escolha);
                    LimpaBuffer();
                    switch(escolha)
                    {
                    case 0:
                        break;

                    case 1:
                        system("cls");
                        printf("\t========================================================================================\n");
                        printf("\t                                                                              0-Voltar  \n");
                        printf("\t                          PESQUISAR OPERADORES LIVRES PELO ID                           \n");
                        printf("\t                                                                                        \n");
                        printf("\t========================================================================================\n");
                        printf("\n\n\t Digite o ID do operador que deseja achar(4 digitos):");
                        fgets(IDbusca, sizeof(IDbusca), stdin);
                        IDbusca[strcspn(IDbusca, "\n")] = '\0';
                        if(strcmp(IDbusca, "0") == 0)
                        {
                            break;
                        }
                        i = Busca_IDo(IDbusca, operador);
                        if(i == -1)
                        {
                            printf("\t ID n�o existe !\n\n");
                            system("pause");
                            system("cls");
                        }
                        else
                        {
                            printf("\t ID: %s\n", operador[i].IDo);
                            printf("\t Nome: %s\n", operador[i].nome_operador);
                            printf("\t Setor: %s\n", operador[i].setor);
                            printf("\t nivel operacional: %s\n", operador[i].nivel_operacional);
                            printf("\t status: %s\n", operador[i].status);
                            printf("\t quantidade de opera��es realizadas: %d\n\n", operador[i].qtd_operacoes_realizadas);

                            printf("\t Equipamentos atribuidos:\n");
                            printf("\t ID 1: %s\n", operador[i].equipamento_ID[0]);
                            printf("\t Tipo 1: %s\n\n", operador[i].equipamento_Tipo[0]);
                            printf("\t Nivel de prioridade 1: %s\n\n", operador[i].equipamento_Prioridade[0]);
                            printf("\t ID 2: %s\n", operador[i].equipamento_ID[1]);
                            printf("\t Tipo 2: %s\n", operador[i].equipamento_Tipo[1]);
                            printf("\t Nivel de prioridade 2: %s\n\n", operador[i].equipamento_Prioridade[1]);
                            if(strcmp(operador[i].equipamento_Prioridade[0], "Opera��o Critica") != 0 || strcmp(operador[i].equipamento_Prioridade[0], "Opera��o Critica") != 0)
                            {
                                printf("\n\t Disponivel \n\n");
                            }
                            else
                            {
                                printf("\n\t Indisponivel \n\n");
                            }
                            printf("\t----------------------------------------------------------------------------------------\n");
                        }

                        break;

                    case 2:
                        system("cls");
                        printf("\t========================================================================================\n");
                        printf("\t                                                                              0-Voltar  \n");
                        printf("\t                         PESQUISAR OPERADORES LIVRES PELO NOME                          \n");
                        printf("\t                                                                                        \n");
                        printf("\t========================================================================================\n");
                        printf("\n\n\t Digite o nome do operador que deseja achar:");
                        fgets(NomeBusca, sizeof(NomeBusca), stdin);
                        NomeBusca[strcspn(NomeBusca, "\n")] = '\0';
                        if(strcmp(IDbusca, "0") == 0)
                        {
                            break;
                        }
                        Buscar_Nome(NomeBusca, operador);
                        break;

                    default:
                        printf("\t Fun��o n�o existe !\n\n");
                        system("pause");
                        system("cls");
                    }

                    break;

                case 2:
                    printf("\t========================================================================================\n");
                    printf("\t                                                                              0-Voltar  \n");
                    printf("\t                      PESQUISAR ESTADO OPERACIONAL DO EQUIPAMENTO                       \n");
                    printf("\t                                                                                        \n");
                    printf("\t========================================================================================\n");
                    printf("\n\n\t Digite o ID do Equipamento que deseja achar(1 letra e 2 digitos):");
                        fgets(IDbusca, sizeof(IDbusca), stdin);
                        IDbusca[strcspn(IDbusca, "\n")] = '\0';
                        if(strcmp(IDbusca, "0") == 0)
                        {
                            break;
                        }
                        i = Busca_IDe(IDbusca, modulo);
                        if(i == -1)
                        {
                            printf("\t ID n�o existe !\n\n");
                            system("pause");
                            system("cls");
                        }
                        else
                        {
                            printf("\t ID: %s\n", modulo[i].IDe);
                            printf("\t Tipo: %s\n", modulo[i].tipo);
                            printf("\t Setor: %s\n", modulo[i].setor_associado);
                            printf("\t ID do operador: %s", modulo[i].IDo);
                            if(strcmp(modulo[i].IDo, "\0") == 0)
                            {
                                printf(" (Sem operador)");
                            }

                            printf("\n\n\t ESTADO OPERACIONAL: %s\n", modulo[i].estado_operacional);
                            printf("\t----------------------------------------------------------------------------------------\n");
                        }
                    break;

                case 3:
                    system("cls");
                    printf("\t========================================================================================\n");
                    printf("\t                                                                              0-Voltar  \n");
                    printf("\t            ATRIBUIR EQUIPAMENTO PARA UM OPERADOR LIVRE EM SETOR ESPECIFICO             \n");
                    printf("\t                                                                                        \n");
                    printf("\t========================================================================================\n");
                    printf("\n\n\t (1- AX15 |2- FK42 |3- DR96 |4- BF28 |5- HP70)\n");
                    printf("\t Digite o n�mero do setor do equipamento(1 � 5):");
                    scanf("%d",&escolha);
                    LimpaBuffer();
                    if(escolha == 0)
                    {
                        break;
                    }
                    if(escolha<1 || escolha>5)
                    {
                        printf("\t Setor n�o existe !\n\n");
                        system("pause");
                    }
                    else
                    {
                        Busca_setor(SetorBusca, escolha);
                        system("cls");
                        atribuir_operador_equipamento(SetorBusca, operador, modulo, Registro, &encontrou);
                    }
                    system("cls");
                    break;

                default:
                    system("cls");
                    printf("\t Fun��o %d n�o existe !\n\n", escolha);
                    system("pause");
                    system("cls");
                }
            }while(escolha != 0);
        break;


        case 3:

            system("cls");

            for(i=0; i<num_operadores; i++)
            {
                if(strcmp(operador[i].IDo, "\0") == 0)
                {
                    break;
                }
            }
            if(i == num_operadores)
            {
                printf("Limite de operadores atingido!\n\n");
                system("pause");
            }
            else
            {
                Cadastrar_OP(operador, i, Registro);
            }
            system("cls");
        break;

        case 4:
            system("cls");

            for(i=0; i<num_equipamento; i++)
            {
                if(strcmp(modulo[i].IDe, "\0") == 0)
                {
                    break;
                }
            }
            if(i == num_equipamento)
            {
                printf("Limite de equipamentos atingido!\n\n");
                system("pause");
            }
            else
            {
                Cadastrar_EQ(modulo, i, operador, Registro);
            }
            system("cls");
        break;

        case 5:

        do
        {
            system("cls");
            printf("\t========================================================================================\n");
            printf("\t                                                                              0-Voltar  \n");
            printf("\t                                                                                        \n");
            printf("\t                           CONSULTAR RELATORIOS OPERACIONAIS                            \n");
            printf("\t                                                                                        \n");
            printf("\t                                                                                        \n");
            printf("\t========================================================================================\n");
            printf("\t Qual relatorio deseja CONSULTAR?:                                                      \n");
            printf("\t========================================================================================\n");
            printf("\t 1-Relatorio de operadores                                                              \n");
            printf("\t 2-Relatorio de operadores de um setor especifico                                       \n");
            printf("\t 3-Relatorio de equipamentos de um setor especifico                                     \n");
            printf("\t 4-Relatorio de equipamentos e operadores de um setor especifico                        \n");
            printf("\t 5-Relatorio de operadores com mais opera��es realizadas de cada setor                  \n");
            printf("\t========================================================================================\n");
            printf("\t Digite o numero da funcao que deseja executar:");
            c=scanf("%d",&escolha);
            LimpaBuffer();
            switch(escolha)
            {
            case 0:
                system("cls");
                break;

            case 1:
                system("cls");
                Listar_Operadores(operador);
                break;

            case 2:
                system("cls");
                printf("\t========================================================================================\n");
                printf("\t                                                                              0-voltar  \n");
                printf("\t                          RELATORIO DE OPERADORES DE UM SETOR                           \n");
                printf("\t                                                                                        \n");
                printf("\t========================================================================================\n");
                printf("\t (1- AX15 |2- FK42 |3- DR96 |4- BF28 |5- HP70)\n");
                printf("\t Digite o setor que deseja consultar: ");
                scanf("%d", &escolha);
                LimpaBuffer();
                if(escolha == 0)
                {
                    break;
                }
                system("cls");
                Busca_setor(SetorBusca, escolha);

                if(escolha<1 || escolha>5)
                {
                    printf("\t Setor n�o existe !\n\n");
                    system("pause");
                    system("cls");
                }
                else
                {
                    printf("\t========================================================================================\n");
                    printf("\t                                                                              0-Voltar  \n");
                    printf("\t                        RELATORIO DE OPERADORES DO SETOR %s                             \n", SetorBusca);
                    printf("\t                                                                                        \n");
                    printf("\t========================================================================================\n");
                    Listar_Operadores_Setor(operador, SetorBusca);
                }
                system("cls");


                break;

            case 3:
                system("cls");
                printf("\t========================================================================================\n");
                printf("\t                                                                              0-voltar  \n");
                printf("\t                          RELATORIO DE EQUIPAMENTOS DE UM SETOR                         \n");
                printf("\t                                                                                        \n");
                printf("\t========================================================================================\n");
                printf("\t (1- AX15 |2- FK42 |3- DR96 |4- BF28 |5- HP70)\n");
                printf("\t Digite o setor que deseja consultar: ");
                scanf("%d", &escolha);
                LimpaBuffer();

                if(escolha == 0)
                {
                    break;
                }
                system("cls");
                Busca_setor(SetorBusca, escolha);

                if(escolha < 1 || escolha > 5)
                {
                    printf("\t Setor n�o existe !\n\n");
                    system("pause");
                    system("cls");
                }
                else
                {
                    printf("\t========================================================================================\n");
                    printf("\t                                                                              0-voltar  \n");
                    printf("\t                        RELATORIO DE EQUIPAMENTOS DO SETOR %s                         \n",SetorBusca);
                    printf("\t                                                                                        \n");
                    printf("\t========================================================================================\n");
                    Listar_Equipamentos_Setor(modulo, SetorBusca);
                }
                system("cls");
                break;

            case 4:
                system("cls");
                printf("\t========================================================================================\n");
                printf("\t                                                                              0-voltar  \n");
                printf("\t                  RELATORIO DE OPERADORES E EQUIPAMENTOS DE UM SETOR                    \n");
                printf("\t                                                                                        \n");
                printf("\t========================================================================================\n");
                printf("\t (1- AX15 |2- FK42 |3- DR96 |4- BF28 |5- HP70)\n");
                printf("\t Digite o setor que deseja consultar: ");
                scanf("%d", &escolha);
                LimpaBuffer();

                if(escolha == 0)
                {
                    break;
                }
                system("cls");
                Busca_setor(SetorBusca, escolha);

                if(escolha < 1 || escolha > 5)
                {
                    printf("\t Setor n�o existe !\n\n");
                    system("pause");
                }
                else
                {
                    printf("\t========================================================================================\n");
                    printf("\t                                                                              0-voltar  \n");
                    printf("\t              RELATORIO DE OPERADORES E EQUIPAMENTOS DO SETOR %s                        \n", SetorBusca);
                    printf("\t                                                                                        \n");
                    printf("\t========================================================================================\n");

                    Listar_Operadores_Setor(operador, SetorBusca);
                    Listar_Equipamentos_Setor(modulo, SetorBusca);
                }
                system("cls");
                break;

            case 5:
                system("cls");
                printf("\t========================================================================================\n");
                printf("\t                                                                              0-voltar  \n");
                printf("\t          RELATORIO DE OPERADORES COM MAIS OPERA��ES REALIZADAS DE CADA SETOR           \n");
                printf("\t                                                                                        \n");
                printf("\t========================================================================================\n");
                for(i=1; i<6; i++)
                {
                    maior[i-1] = 0;
                    Busca_setor(SetorBusca, i);
                    for(j=0; j<num_operadores; j++)
                    {
                        if(strcmp(operador[j].setor, SetorBusca) == 0 && operador[j].qtd_operacoes_realizadas > maior[i-1])
                        {
                            maior[i-1] = operador[j].qtd_operacoes_realizadas;
                        }
                    }
                }
                for(i=1; i<6; i++)
                {
                    Busca_setor(SetorBusca, i);
                    printf("\t Setor-%s\n\n", SetorBusca);
                    for(j=0; j<num_operadores; j++)
                    {
                        if(strcmp(operador[j].setor, SetorBusca) == 0 && operador[j].qtd_operacoes_realizadas == maior[i-1])
                        {
                            printf("\t ID: %s\n", operador[i].IDo);
                            printf("\t Nome: %s\n", operador[i].nome_operador);
                            printf("\t nivel operacional: %s\n", operador[i].nivel_operacional);
                            printf("\t status: %s\n", operador[i].status);
                            printf("\t quantidade de opera��es realizadas: %d\n\n", operador[i].qtd_operacoes_realizadas);
                        }
                    }
                    printf("\t----------------------------------------------------------------------------------------\n");
                }

                break;

            default:
                system("cls");
                printf("\t Fun��o %d n�o existe !\n\n", escolha);
                system("pause");
                system("cls");
            }

        }while(escolha != 0);

        break;

        case 6:
            escolha = 100;
            break;

        default:
            system("cls");
            printf("\t Fun��o %d n�o existe !\n\n", escolha);
            system("pause");
            system("cls");
        }
    }while(escolha != 100);

    return 0;
}
