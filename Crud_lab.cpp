#include <stdio.h>
#include <string.h>
#include <windows.h>
#include <ctype.h>
#include <conio.h>

typedef struct{
	int numero;
	char rua[60], bairro[60], cidade[60], uf[30];
}ENDERECO;

typedef struct{
	int ddd, telefone;
}CONTATO;

typedef struct{
	char nomeLaboratorio[50], CNPJ[20],nomeResponsavel[50]; 
	ENDERECO end;
	CONTATO tel;
}LABORATORIO;

int menu_laboratorio()
{
	int opc;
	printf("\n--------------Gerenciar Laboratorio--------------");
	printf("\n1 - Cadastrar novo laboratorio");
	printf("\n2 - Listar todos laboratorios");
	printf("\n3 - Alterar dados do laboratorio");
	printf("\n4 - Deletar laboratorio");
	printf("\n5 - Ordenar laboratorios");
	printf("\n0 - Voltar menu principal");
	printf("\nSelecione a opcao: ");
	scanf("%d", &opc);
	return opc;	
	system("cls");
	system("pause");
}

int busca_laboratorio(FILE *arquivo, char CNPJ[])
{
	LABORATORIO lab;
	int pos;
	rewind(arquivo);
	if(!feof(arquivo))
	{
		while(fread(&lab,sizeof(LABORATORIO),1,arquivo)==1)
		{
		if(stricmp(CNPJ,lab.CNPJ) == 0)
		{
			pos = ftell(arquivo)-sizeof(LABORATORIO);
			return pos;
		}
		}
	}
	return -1;
}

void cadastrar_laboratorio()
{
	FILE *arquivo;
	LABORATORIO lab;
	int pos;
	
	arquivo = fopen("laboratorio.bin", "ab+");
	if(arquivo == NULL)
		printf("Erro no arquivo");
	else
	{
		do{
			system("cls");
			printf("\nCNPJ: ");fflush(stdin);
			gets(lab.CNPJ);
			pos = busca_laboratorio(arquivo, lab.CNPJ);
			if(pos == -1)
			{
				printf("\nNome do Laboratorio: "); fflush(stdin);
				gets(lab.nomeLaboratorio);
				printf("\nEndereco ");
				printf("\nRua: "); fflush(stdin);
				gets(lab.end.rua);
				printf("\nNumero: ");
				scanf("%d", &lab.end.numero);
				printf("\nBairro: "); fflush(stdin);
				gets(lab.end.bairro);
				printf("\nCidade: "); fflush(stdin);
				gets(lab.end.cidade);
				printf("\nEstado: "); fflush(stdin);
				gets(lab.end.uf);
				printf("\nContato ");
				printf("\nNome do responsavel ");fflush(stdin);
				gets(lab.nomeResponsavel);
				printf("\nDDD: ");
				scanf("%d", &lab.tel.ddd);
				printf("\nTelefone: ");
				scanf("%d", &lab.tel.telefone);
				fwrite(&lab, sizeof(LABORATORIO), 1, arquivo);
			}
			else
			{
				fseek(arquivo, pos, 0);
				fread(&lab, sizeof(LABORATORIO), 1, arquivo);
				printf("\nO laboratorio ja esta cadastrado.");
			}
				printf("\nDeseja Continuar S/N? ");
		}while(toupper(getche())=='S');
		fclose(arquivo);
	}
	system("cls");
	system("pause");
}

void exibir_laboratorio()
{
	FILE *arquivo;
	LABORATORIO lab;
	arquivo = fopen("laboratorio.bin", "rb");
	if(arquivo == NULL)
		printf("Erro no arquivo");
	else
	{
		system("cls");
		while(fread(&lab, sizeof(LABORATORIO), 1, arquivo) == 1)
		{
			printf("\nNome: %s", lab.nomeLaboratorio);
			printf("\nCNPJ: %s", lab.CNPJ);
			printf("\nEndereco: Rua: %s, Numero: %d, Bairro: %s, Cidade: %s, Estado: %s", lab.end.rua, lab.end.numero, lab.end.bairro, lab.end.cidade, lab.end.uf);
			printf("\nContato:%s (%d) %d",lab.nomeResponsavel, lab.tel.ddd, lab.tel.telefone);
			printf("\n--------------------------------------");
		}
	}
	system("pause");
	system("cls");
}

void alterar_laboratorio()
{
	FILE *arquivo;
	LABORATORIO lab;
	int pos, op;
	arquivo = fopen("laboratorio.bin", "rb+");
	if(arquivo == NULL)
		printf("Erro no arquivo");
	else
	{
		printf("Digite o CNPJ que sera alterado: "); fflush(stdin);
		gets(lab.CNPJ);
		while(stricmp(lab.CNPJ, "\0") != 0)
		{
			pos = busca_laboratorio(arquivo, lab.CNPJ);
			if(pos == -1)
				printf("Laboratorio nao encontrado\n");
			else
			{
				fseek(arquivo, pos, 0);
				fread(&lab, sizeof(LABORATORIO), 1, arquivo);
				printf("\n--------------------------");
				printf("\nNome: %s", lab.nomeLaboratorio);
				printf("\nCNPJ: %s", lab.CNPJ);
				printf("\nEndereco: Rua: %s, Numero: %d, Bairro: %s, Cidade: %s, Estado: %s", lab.end.rua, lab.end.numero, lab.end.bairro, lab.end.cidade, lab.end.uf);
				printf("\nContato: %s (%d) %d",lab.nomeResponsavel, lab.tel.ddd, lab.tel.telefone);
				printf("\nDeseja alterar \n1 - Endereco \n2 - Contato ? ");
				scanf("%d", &op);
				if(op == 1)
				{
					printf("\nNovo endereco ");
					printf("\nRua: "); fflush(stdin);
					gets(lab.end.rua);
					printf("\nNumero: ");
					scanf("%d", &lab.end.numero);
					printf("\nBairro: "); fflush(stdin);
					gets(lab.end.bairro);
					printf("\nCidade: "); fflush(stdin);
					gets(lab.end.cidade);
					printf("\nEstado: "); fflush(stdin);
					gets(lab.end.uf);
					fseek(arquivo, pos, 0);
					fwrite(&lab, sizeof(LABORATORIO), 1, arquivo);
					system("pause");
					system("cls");
				}
				if(op == 2)
				{
					printf("\nNovo contato");
					printf("\nResponsavel: ");fflush(stdin);
					gets(lab.nomeResponsavel);
					printf("\nDDD: ");
					scanf("%d", &lab.tel.ddd);
					printf("\nTelefone: ");
					scanf("%d", &lab.tel.telefone);
					fseek(arquivo, pos, 0);
					fwrite(&lab, sizeof(LABORATORIO), 1, arquivo);
					system("pause");
					system("cls");
				}
			}
			printf("\nQual o CNPJ para alterar: "); fflush(stdin);
			gets(lab.CNPJ);
		}
	}
	fclose(arquivo);
	system("cls");
	system("pause");
}

void excluir_laboratorio()
{
	FILE *arquivo;
	LABORATORIO lab;
	int pos;
	char cnpj[20];
	arquivo = fopen("laboratorio.bin", "rb");
	if(arquivo == NULL)
		printf("Erro no arquivo");	
	else
	{
		system("cls");
		printf("Informe o CNPJ do laboratorio que deseja excluir: "); fflush(stdin);
		gets(cnpj);
		if(strcmp(cnpj, "\0") != 0)
		{
			pos = busca_laboratorio(arquivo, cnpj);
			if(pos == -1)
				printf("Laboratorio nao encontrado");
			else
			{
				fseek(arquivo, pos, 0);
				fread(&lab, sizeof(LABORATORIO), 1, arquivo);
				printf("\nNome: %s", lab.nomeLaboratorio);
				printf("\nCNPJ: %s", lab.CNPJ);
				printf("\nEndereco: Rua: %s, Numero: %d, Bairro: %s, Cidade: %s, Estado: %s", lab.end.rua, lab.end.numero, lab.end.bairro, lab.end.cidade, lab.end.uf);
				printf("\nContato: (%d) %d", lab.tel.ddd, lab.tel.telefone);
				printf("\nDeseja Excluir S/N? ");
				if(toupper(getche()) == 'S')
				{
					FILE *temp;
					temp = fopen("auxiliar.bin", "wb");
					rewind(arquivo);
					fread(&lab, sizeof(LABORATORIO), 1, arquivo);
					while(!feof(arquivo))
					{
						if(strcmp(cnpj, lab.CNPJ) != 0)
							fwrite(&lab, sizeof(LABORATORIO), 1, temp);
						fread(&lab, sizeof(LABORATORIO), 1, arquivo);
					}
					fclose(arquivo);
					fclose(temp);
					remove("laboratorio.bin");
					rename("auxiliar.bin", "laboratorio.bin");
				}
			}
		}
	}
}

void ordenar_laboratorio()
{
    FILE *arquivo;
    LABORATORIO lab, lab_aux;
    int i, qtde = 0;
    arquivo = fopen("laboratorio.bin","rb+");
    if(arquivo==NULL)
    	printf("Erro no arquivo");
    else
    {
    	fseek(arquivo,0,2);
    	qtde=ftell(arquivo)/sizeof(LABORATORIO);
    	while(qtde>1)
    	{
    		for(i=0;i<qtde-1;i++)
    		{
    			fseek(arquivo,i*sizeof(LABORATORIO),0);
    			fread(&lab,sizeof(LABORATORIO),1,arquivo);
    			fseek(arquivo,(i+1)*sizeof(LABORATORIO),0);
    			fread(&lab_aux,sizeof(LABORATORIO),1,arquivo);
    			if(strcmp(lab.nomeLaboratorio,lab_aux.nomeLaboratorio)>0)
    			{
    				fseek(arquivo,i*sizeof(LABORATORIO),0);
    				fwrite(&lab_aux.nomeLaboratorio,sizeof(LABORATORIO),1,arquivo);
    				fseek(arquivo,(i+1)*sizeof(LABORATORIO),0);
    				fwrite(&lab.nomeLaboratorio,sizeof(LABORATORIO),1,arquivo);
    			}
    		}
    		qtde--;
    	}
    }
    fclose(arquivo);
    printf("\nArquivo Ordenado ");
    system("pause");
    system("cls");
}
main()
{
	int opc_lab;
	do{
		opc_lab=menu_laboratorio();
		switch(opc_lab)
		{
			case 1:cadastrar_laboratorio();
				break;
			case 2:exibir_laboratorio();
				break;
			case 3:alterar_laboratorio();
				break;
			case 4:excluir_laboratorio();
				break;
			case 5:ordenar_laboratorio();
				break;
			case 0:printf("Voltando ao menu principal . . . ");
				break;
			default:printf("Opcao invalida.");
		}
	}while(opc_lab!=0);
}
    
