#include <stdio.h>
#include <stdlib.h>
#include <locale.h>
#include <string.h>

int main()
{
    setlocale(LC_ALL,"");
    int menu, id[40], x=0, i=0, validar=0, idconsulta, j=0, entradamensal[40][4], estoqueatual[40];
    int q, pos, total, completo, soma, cont, imaior, imenor, normal, baixo, semestoque, semhistorico, k, melhor, usado[40];
    float preco[40], valortotal;
    char nome[40][60], categoria[40][40], continuar;
    do //mostra o menu em loop
    {
        printf("============================================\n");
        printf("              MENU DO ESTOQUE\n");
        printf("============================================\n");
        printf("1. Cadastrar produtos\n");
        printf("2. Registrar entradas mensais de um produto\n");
        printf("3. Registrar quantidade atual em estoque\n");
        printf("4. Listar todos os produtos(resumo)\n");
        printf("5. Exibir ficha completa de um produto\n");
        printf("6. Estatísticas em estoque\n");
        printf("7. Ranking(Top 5 produtos com maior estoque)\n");
        printf("8. Sair\n");
        printf("============================================\n");
        scanf("%d", &menu);

        switch(menu)
        {

        case 1:
            printf("=====================CADASTRAR PRODUTOS=====================\n");
            if(x >= 40)
            {
                printf("ESTOQUE CHEIO (máximo de 40 produtos)\n");
            }
            else
            {
                validar=0;
                while(validar==0)
                {
                    printf("Quantos produtos deseja cadastrar (1 a %d)? ", 40-x);
                    scanf("%d", &q);// lê a quantidade de produtos a cadastrar
                    if(q < 1 || q > 40-x)
                    {
                        printf("QUANTIDADE INVÁLIDA\n");
                    }
                    else
                    {
                        validar=1;
                    }
                }
                for(i=0; i<q; i++)
                {
                    printf("\n--- Produto %d de %d ---\n", i+1, q);
                    validar=0;
                    while(validar==0)
                    {
                        printf("Insira o ID do produto: ");
                        scanf("%d", &id[x]);
                        if(id[x] <= 0) // id deve ser positivo
                        {
                            printf("ID INVÁLIDO\n");
                        }
                        else
                        {
                            validar=1;
                            for(j=0; j<x; j++)
                            {
                                if(id[x] == id[j]) // id deve ser único
                                {
                                    printf("ID JÁ CADASTRADO\n");
                                    validar=0;
                                    j=x; //para sair do for
                                }
                            }
                        }
                    }
                    getchar(); // limpa o \n deixado pelo scanf
                    validar=0;
                    while(validar==0)
                    {
                        printf("Insira o nome do produto: ");
                        gets(nome[x]);
                        if(strlen(nome[x]) == 0) //nome não pode ser vazio
                        {
                            printf("NOME INVÁLIDO\n");
                        }
                        else
                        {
                            validar=1;
                            for(j=0; j<x; j++)
                            {
                                if(strcmp(nome[x], nome[j]) == 0)//compara o nome escolhido com os outros nomes já digitados
                                {
                                    printf("NOME JÁ CADASTRADO\n");
                                    validar=0;
                                    j=x;//iguala ao x para sair do laço
                                }
                            }
                        }
                    }
                    validar=0;
                    while(validar==0)
                    {
                        printf("Insira o preço do produto: ");
                        scanf("%f", &preco[x]);
                        if(preco[x] <= 0)
                        {
                            printf("PREÇO INVÁLIDO\n");
                        }
                        else
                        {
                            validar=1;//sai do laço
                        }
                    }
                    getchar(); // limpa o \n deixado pelo scanf
                    validar=0;
                    while(validar==0)
                    {
                        printf("Insira a categoria do produto (ex.: Alimento, Vestuário, Eletrônico, Outro): ");
                        gets(categoria[x]);
                        if(strlen(categoria[x]) == 0)//categoria não pode ser vazia
                        {
                            printf("CATEGORIA INVÁLIDA\n");
                        }
                        else
                        {
                            validar=1;
                        }
                    }
                    for(j=0; j<4; j++)
                    {
                        entradamensal[x][j] = -1; // -1 = entrada não lançada
                    }
                    estoqueatual[x] = 0;
                    x++;//x = número referente a um produto. !DIFERENTE DO CÓDIGO!
                }
                printf("\nProduto(s) cadastrado(s) com sucesso!\n");
            }
            break;

        case 2:
            printf("===========REGISTRAR ENTRADAS MENSAIS DE PRODUTOS===========\n");
            validar=0;
            while(validar==0)
            {
                printf("Insira o ID do produto: ");
                scanf("%d", &idconsulta);
                pos = -1;
                for(j=0; j<x; j++)
                {
                    if(idconsulta == id[j])
                    {
                        pos = j;
                    }
                }
                if(pos == -1)
                {
                    printf("Produto não encontrado\n");
                    continuar = 'gabrieleenzo';
                    while(continuar != 's' && continuar != 'n')
                    {


                        printf("Deseja escolher outro produto (s/n)? ");
                        getchar();
                        scanf("%c", &continuar);
                        if(continuar =='s')
                        {
                            validar=0;
                        }
                        else if(continuar == 'n')
                        {
                            validar=1;
                        }
                        else
                        {
                            printf("\nResposta inválida. Responda apanas com 's' ou 'n'\n");
                        }
                    }
                }
                else if(entradamensal[pos][0] != -1) // mês 1 já lançado, então as entradas já foram registradas
                {
                    printf("As entradas deste produto já foram registradas\n");
                    validar=1;
                }
                else
                {
                    printf("Produto escolhido: %s\n", nome[pos]);
                    for(j=0; j<4; j++)//j = contador dentro do contador i
                    {
                        validar=0;
                        while(validar==0)
                        {
                            printf("Insira a entrada do mês %d (0 a 10.000): ", j+1);
                            scanf("%d", &entradamensal[pos][j]);
                            if(entradamensal[pos][j] < 0 || entradamensal[pos][j] > 10000)
                            {
                                printf("VALOR INVÁLIDO\n");
                                validar=0;
                            }
                            else
                            {
                                validar=1;
                            }
                        }
                    }
                    printf("Entradas registradas com sucesso!\n");
                }
            }

            break;

        case 3:
            printf("=========REGISTRAR QTD ATUAL DE PRODUTOS EM ESTOQUE=========\n");
            validar=0;
            while(validar==0)
            {
                printf("Insira o ID do produto desejado: ");
                scanf("%d", &idconsulta);
                pos = -1;
                for(i=0; i<x; i++)
                {
                    if(idconsulta == id[i])//consulta se o id digitado é igual a um já existente
                    {
                        pos = i;
                    }
                }
                if(pos == -1)
                {
                    printf("Produto não encontrado\n");
                    continuar = 'gabrieleenzo';
                    while(continuar != 's' && continuar != 'n')
                    {
                        printf("Deseja escolher outro produto (s/n)? ");
                        getchar();
                        scanf("%c", &continuar);
                        if(continuar =='s')
                        {
                            validar=0;
                        }
                        else if(continuar == 'n')
                        {
                            validar=1;
                        }
                        else
                        {
                            printf("\nResposta inválida. Responda apanas com 's' ou 'n'\n");
                        }
                    }
                }
                else
                {
                    printf("Produto escolhido: %s\n", nome[pos]);
                    validar=0;
                    while(validar==0)
                    {
                        printf("Insira a quantidade atual em estoque (0 a 10.000): ");
                        scanf("%d", &estoqueatual[pos]);
                        if(estoqueatual[pos] < 0 || estoqueatual[pos] > 10000)
                        {
                            printf("VALOR INVÁLIDO\n");
                        }
                        else
                        {
                            validar=1;
                        }
                    }
                    printf("Quantidade registrada com sucesso!\n");
                }
            }
            break;

        case 4:
            printf("==================LISTAR TODOS OS PRODUTOS==================\n");
            if(x == 0)
            {
                printf("Nenhum produto cadastrado\n");
            }
            else
            {
                for(i=0; i<x; i++)
                {
                    completo = 1;
                    total = 0;
                    for(j=0; j<4; j++)
                    {
                        if(entradamensal[i][j] == -1)
                        {
                            completo = 0; // alguma entrada não foi lançada
                        }
                        else
                        {
                            total = total + entradamensal[i][j];
                        }
                    }

                    printf("\nID: %d | Nome: %s | Categoria: %s | Preço: R$ %.2f | Estoque: %d | ", id[i], nome[i], categoria[i], preco[i], estoqueatual[i]);

                    if(completo == 0)
                    {
                        printf("Total de entradas: INCOMPLETO | Situação: SEM HISTÓRICO\n");
                    }
                    else
                    {
                        printf("Total de entradas: %d | Situação: ", total);
                        if(estoqueatual[i] >= 10)
                        {
                            printf("ESTOQUE NORMAL\n");
                        }
                        else if(estoqueatual[i] > 0)
                        {
                            printf("ESTOQUE BAIXO\n");
                        }
                        else
                        {
                            printf("SEM ESTOQUE\n");
                        }
                    }
                }
            }
            break;
        case 5:
            printf("=============EXIBIR FICHA COMPLETA DOS PRODUTOS=============\n");
            validar=0;
            while(validar==0)
            {
                printf("Insira o ID do produto: ");
                scanf("%d", &idconsulta);
                pos = -1;
                for(i=0; i<x; i++)
                {
                    if(idconsulta == id[i])
                    {
                        pos = i;
                    }
                }
                if(pos == -1)
                {
                    printf("Produto não encontrado\n");
                    continuar = 'gabrieleenzo';
                    while(continuar != 's' && continuar != 'n')
                    {
                        printf("Deseja escolher outro produto (s/n)? ");
                        getchar();
                        scanf("%c", &continuar);
                        if(continuar =='s')
                        {
                            validar=0;
                        }
                        else if(continuar == 'n')
                        {
                            validar=1;
                        }
                        else
                        {
                            printf("\nResposta inválida. Responda apanas com 's' ou 'n'\n");
                        }
                    }
                }

                else
                {
                    completo = 1;
                    total = 0;
                    printf("\nID: %d\nNome: %s\nCategoria: %s\nPreço: R$ %.2f\n", id[pos], nome[pos], categoria[pos], preco[pos]);
                    for(j=0; j<4; j++)
                    {
                        if(entradamensal[pos][j] == -1)
                        {
                            printf("Mês %d: não lançado\n", j+1);
                            completo = 0;
                        }
                        else
                        {
                            printf("Mês %d: %d unidades\n", j+1, entradamensal[pos][j]);
                            total = total + entradamensal[pos][j];
                        }
                    }
                    if(completo == 0)
                    {
                        printf("Total de entradas no período: INCOMPLETO\n");
                    }
                    else
                    {
                        printf("Total de entradas no período: %d\n", total);
                    }
                    printf("Quantidade em estoque: %d\n", estoqueatual[pos]);
                    printf("Situação: ");
                    if(completo == 0)
                    {
                        printf("SEM HISTÓRICO\n");
                    }
                    else if(estoqueatual[pos] >= 10)
                    {
                        printf("ESTOQUE NORMAL\n");
                    }
                    else if(estoqueatual[pos] > 0)
                    {
                        printf("ESTOQUE BAIXO\n");
                    }
                    else
                    {
                        printf("SEM ESTOQUE\n");
                    }
                    validar=1;
                }
            }
            break;

        case 6:
            printf("=====VOCÊ ESCOLHEU MOSTRAR ESTATÍSTICAS DO ESTOQUE==========\n");
            if(x == 0)
            {
                printf("Nenhum produto cadastrado\n");
            }
            else
            {
                soma = 0;
                cont = 0;
                imaior = 0;
                imenor = 0;
                valortotal = 0;
                normal = 0;
                baixo = 0;
                semestoque = 0;
                semhistorico = 0;
                for(i=0; i<x; i++)
                {
                    completo = 1;
                    for(j=0; j<4; j++)
                    {
                        if(entradamensal[i][j] == -1)
                        {
                            completo = 0;
                        }
                    }
                    valortotal = (estoqueatual[i] * preco[i]) + valortotal;
                    if(estoqueatual[i] > estoqueatual[imaior])
                    {
                        imaior = i;
                    }
                    if(estoqueatual[i] < estoqueatual[imenor])
                    {
                        imenor = i;
                    }
                    if(completo == 0)
                    {
                        semhistorico++;
                    }
                    else
                    {
                        soma = soma + estoqueatual[i];
                        cont++;
                        if(estoqueatual[i] >= 10)
                        {
                            normal++;
                        }
                        else if(estoqueatual[i] > 0)
                        {
                            baixo++;
                        }
                        else
                        {
                            semestoque++;
                        }
                    }
                }
                if(cont > 0)
                {
                    printf("Média de estoque (produtos com histórico completo): %.2f\n", (float)soma/cont);
                    printf("Estoque Normal: %.1f%%\n", normal*100.0/cont);
                    printf("Estoque Baixo: %.1f%%\n", baixo*100.0/cont);
                    printf("Sem Estoque: %.1f%%\n", semestoque*100.0/cont);
                }
                else
                {
                    printf("Nenhum produto com histórico completo (média e percentuais indisponíveis)\n");
                }
                printf("Maior estoque: ID %d - %s (%d unidades)\n", id[imaior], nome[imaior], estoqueatual[imaior]);
                printf("Menor estoque: ID %d - %s (%d unidades)\n", id[imenor], nome[imenor], estoqueatual[imenor]);
                printf("Valor total do estoque: R$ %.2f\n", valortotal);
                printf("Produtos sem histórico: %d\n", semhistorico);
            }
            break;

        case 7:
            printf("=====VOCÊ ESCOLHEU MOSTRAR RANKING DOS PRODUTOS COM MAIOR ESTOQUE==========\n");
            cont = 0;
            for(i=0; i<x; i++)
            {
                usado[i] = 0;
                for(j=0; j<4; j++)
                {
                    if(entradamensal[i][j] == -1)
                    {
                        usado[i] = 1; // produto sem histórico completo fica fora do ranking
                    }
                }
                if(usado[i] == 0)
                {
                    cont++;
                }
            }
            if(cont == 0)
            {
                printf("Nenhum produto com histórico completo\n");
            }
            else
            {
                if(cont > 5)
                {
                    cont = 5;
                }
                for(k=0; k<cont; k++) // seleção: a cada passada pega o maior ainda não usado
                {
                    melhor = -1;
                    for(i=0; i<x; i++)
                    {
                        if(usado[i] == 0 && (melhor == -1 || estoqueatual[i] > estoqueatual[melhor]))
                        {
                            melhor = i;
                        }
                    }
                    printf("%dº - ID %d | %s | Estoque: %d\n", k+1, id[melhor], nome[melhor], estoqueatual[melhor]);
                    usado[melhor] = 1;
                }
            }
            break;

        case 8:
            printf("===================VOCÊ ESCOLHEU ENCERRAR O SISTEMA========================\n");
            break;

        default:
            printf("\nOpção inválida. Digite um número de 1 a 8\n");

        }
    }
    while(menu!=8);
    return 0;
}
