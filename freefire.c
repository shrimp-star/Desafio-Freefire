#include <stdio.h>
#include <string.h>           // bibliotecas--------------
#include <stdlib.h>  

// Constantes

#define MAX_ITENS 10



// struct para armazenar informações

typedef struct {
    char nome[30];
    char tipo[20];
    int  quantidade;
} Item;


Item mochila[MAX_ITENS];
int contar_itens = 0;


//-------Funções----------

void inserir();
void remover();
void buscar();
void listar();
void limparbuffer();

//---- Função int main----

int main(){
    int opcao;


 //--------Menu---------

 do{

    printf("____________________________________\n");
    printf("________ Inventário(mochila) _______\n");
    printf("____________________________________\n");
    printf("   1- Inserir item.\n");
    printf("   2- Remover.\n");
    printf("   3- Buscar.\n");
    printf("   4- listar.\n");
    printf("   5- Sair.\n");
    printf("Escolha uma opção:  ");

    scanf("%d", &opcao); 

    limparbuffer();  //limpa o buffer 

//------ gerenciar opções --------
    switch (opcao)
    {
    case 1:
       inserir();

        break;


    case 2:
       remover();

        break;


    case 3:
       buscar();

        break;
    

    case 4:
       listar();

        break;


    case 5:
       printf("Saindo...\n");

        break;


    default:
        printf("Opção invalida");

        break;


    }

  }while(opcao != 5); // enquanto a opção escolhida não for '5', o loop continuará.

  return 0;

}

//-------- Implementar Funções -------

void limparbuffer() {    //função de limpar o buffer
    int l;

    while((l = getchar()) != '\n' && l != EOF);

}


void inserir() {        //função de inserir novo item
    if (contar_itens >= MAX_ITENS){
        printf("Inventário cheio! \n remova itens desnecessários para adicionar novos.\n");
        return;
    }


    printf("____________________________________\n");
    printf("Inserindo novo item:\n");
    
    printf("Nome: ");
        fgets(mochila[contar_itens].nome, sizeof(mochila[contar_itens].nome), stdin);

        mochila[contar_itens].nome[strcspn(mochila[contar_itens].nome, "\n")] = '\0'; //limpa o \n

    printf("Tipo: ");
        fgets(mochila[contar_itens].tipo, sizeof(mochila[contar_itens].tipo), stdin);

        mochila[contar_itens].tipo[strcspn(mochila[contar_itens].tipo, "\n")] = '\0'; 

    printf("Quantidade:"); 
        scanf("%d", mochila[contar_itens].quantidade);
            limparbuffer();


    contar_itens++;

    printf("Item guardado na mochila!\n");
    printf("Espaço disponivel: %d/%d \n", contar_itens, MAX_ITENS);
    printf("____________________________________\n");
    listar();
}


void listar() {  //Função de listar todos os itens
    printf("____________________________________\n");
    printf("Listando itens da mochila: (%d/%d)\n", contar_itens, MAX_ITENS);

    if(contar_itens == 0){
        printf("Mochila Vazia!\n");
        printf("____________________________________\n");
        return;
    }


    for(int i =0; i < contar_itens; i++) {  //percorre o vetor mochila 
       
        printf("Slot: %d \n", i + 1);
        printf("Nome: %s \n", mochila[i].nome );
        printf("Tipo: %s \n", mochila[i].nome );
        printf("Quantidade: %d \n", mochila[i].quantidade );
        printf("____________________________________\n");

    }
}


void buscar() {  //função de buscar item

    char busca[30];
    int resultado = 0;


    if(contar_itens == 0){
        printf("A mochila está vazia.\n");

        return;
    }


     printf("____________________________________\n");
     printf("Buscando item:\n");
     printf("Digite o nome do item que procuras: ");
        fgets(busca, sizeof(busca), stdin);
        busca[strcspn (busca, "\n")] = '\0';


    for (int i = 0; i < contar_itens; i++)
    {
        if(strcmp(mochila[i].nome, busca) == 0 ) { 
       
        printf("Slot: %d \n", i + 1);
        printf("Nome: %s \n", mochila[i].nome );
        printf("Tipo: %s \n", mochila[i].nome );
        printf("Quantidade: %d \n", mochila[i].quantidade );
        printf("____________________________________\n");

    resultado = 1;

    break;

        }
    }
    

if (!resultado)
{
    printf("Item  não encontrado\n");
}


}


void remover() {   //Função de remover item
    char remover[30];
    int remocao = -1;

 if(contar_itens == 0){
        printf("A mochila está vazia.\n");

        return;
    }

    printf("____________________________________\n");
    printf("Remover item:\n");
    printf("Digite o nome do item que quer remover: ");
    fgets(remover, sizeof(remover), stdin);
    remover[strcspn(remover, "\n")] = '\0';


    for ( int i = 0; i < contar_itens; i++) //encontra o indice do item
    {
        if(strcmp(mochila[i].nome, remover) == 0) {

            remocao = i;

        break;

        }
    }
    
    if(remocao != -1) {    //reorganiza a mochila
        for(int i = remocao; i < contar_itens - 1; i++){
            mochila[i] = mochila[i + 1];
        }

        contar_itens--;

        printf("Item removido com sucesso!\n");
        printf("____________________________________\n");
    }else {
        printf("Item não encontrado...\n");
    }
   listar(); //listar itens restantes
}

