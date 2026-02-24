#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct
{
    int id_cliente;
    char nome[50];
    char endereco[50];
} Cliente;


typedef struct
{
    int id_encomenda;
    int id_cliente;
   int id_entregador;
   char produto[50];
    int status;
} Encomenda;

typedef struct
{
    int id_entregador;
   char nome_entrega[50];
    char veiculo[50]; // descriçao: moto, van, carro
} Entregador;

void limpa() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
   // Limpa buffer da entrada
}

void cadastrocliente(Cliente **lista, int *qtd)
{
    Cliente *temp = (Cliente *)realloc(*lista, (*qtd + 1) * sizeof(Cliente));

    if (temp == NULL)
    {
     printf("Erro ao alocar memória!\n");
        return;
    }

    *lista = temp;
    (*lista)[*qtd].id_cliente = *qtd + 1;

    printf("Novo Cliente:\n");
      printf("Nome: ");
    limpa();
    fgets((*lista)[*qtd].nome, 50, stdin);
    printf("Endereco: ");
      fgets((*lista)[*qtd].endereco, 50, stdin);

    (*qtd)++;
    printf("Cliente cadastrado com sucesso! ID: %d\n", (*lista)[*qtd - 1].id_cliente);
}

void listarcliente(Cliente **lista, int *qtd)
{
    if (*qtd == 0)
    {
      printf("Nenhum Cliente foi cadastrado ainda!\n");
        return;
    }

    printf("Lista de Clientes:\n");
    for (int i = 0; i < *qtd; i++)
    {
        printf("ID: %d | Nome: %s | Endereco: %s\n",
               (*lista)[i].id_cliente,
               (*lista)[i].nome,
               (*lista)[i].endereco);
    }
}

void alterarcliente(Cliente **lista, int *qtd)
{
    int id, encontrado = 0;
    listarcliente(lista, qtd);
    if (*qtd == 0) return;

    printf("\nDigite o ID do cliente para alterar: ");
    scanf("%d", &id);

    for (int i = 0; i < *qtd; i++)
    {
        if ((*lista)[i].id_cliente == id)
        {
            printf("Novo Nome: ");
            limpa();
            fgets((*lista)[i].nome, 50, stdin);

            printf("Novo Endereco: ");
            fgets((*lista)[i].endereco, 50, stdin);

            printf("Cliente atualizado com sucesso!\n");
            encontrado = 1;
            break;
        }
    }
    if (!encontrado)
        printf("ID nao encontrado!\n");
}

void removercliente(Cliente **lista, int *qtd, Encomenda *encomendas, int qtd_encomendas)
{
    int id, posicao = -1;

      listarcliente(lista, qtd);
    if (*qtd == 0) return;

     printf("\nDigite o ID do cliente para remover: ");
      scanf("%d", &id);

    for (int i = 0; i < *qtd; i++) {
        if ((*lista)[i].id_cliente == id) {
            posicao = i;
            break;
        }
    }

    if (posicao == -1) {
        printf("ID nao encontrado!\n");
        return;
    }

    for (int i = 0; i < qtd_encomendas; i++) {
        if (encomendas[i].id_cliente == id) {
            printf("Erro: o cliente tem encomendas cadastradas e nao pode ser removido.\n");
            return; // O cliente que tiver encomendas não pode ser retirado
        }
    }

    for (int i = posicao; i < *qtd - 1; i++) {
        (*lista)[i] = (*lista)[i + 1];
    }

    (*qtd)--;

    if (*qtd == 0) {
        free(*lista);
        *lista = NULL;
    } else {
        *lista = realloc(*lista, (*qtd) * sizeof(Cliente));
    }

    printf("Cliente removido com sucesso!\n");
}

void buscarID(Cliente *lista, int qtd){
      int id;
    int encontrado = 0;

    if(qtd == 0){
        printf("Cliente não encontrado.\n");
        return;
    }

    printf("Digite o Id do cliente para buscasr: ");
    scanf("%d",&id);

    for(int i=0;i<qtd;i++){
        if (lista[i].id_cliente == id) {
            printf("\n--- CLIENTE ENCONTRADO ---\n");
            printf("ID: %d\n", lista[i].id_cliente);
            printf("Nome: %s", lista[i].nome);
            printf("Endereco: %s", lista[i].endereco);
            encontrado = 1;
        }
    }
    if(!encontrado)
        printf("Cliente inexistente.\n");
}

void cadastroencomenda(Encomenda **lista, int *qtd, Cliente *clientes, int qtd_clientes, Entregador *entregadores, int qtd_entregadores)
{
     if (qtd_clientes == 0)
    {
        printf("\nErro: Cadastre um cliente antes de criar uma encomenda!\n");
        return;
    }
  if (qtd_entregadores == 0)
    {
        printf("\nErro: Cadastre um entregador antes de criar uma encomenda!\n");
        return;
    }

    Encomenda *temp = (Encomenda *)realloc(*lista, (*qtd + 1) * sizeof(Encomenda));
    if (temp == NULL)
    {
        printf("Erro ao alocar memória!\n");
        return;
    }

    *lista = temp;
    (*lista)[*qtd].id_encomenda = *qtd + 1;

    printf("Nova encomenda:\n");
    printf("Produto do cliente: ");
    limpa();
    fgets((*lista)[*qtd].produto, 50, stdin);

    int id_cliente;
    int cliente_existe = 0;
    do {
        printf("ID do cliente: ");
        scanf("%d", &id_cliente);

        for (int j = 0; j < qtd_clientes; j++) {
            if (clientes[j].id_cliente == id_cliente) {
                cliente_existe = 1;
                break;
            }
        }

        if (!cliente_existe) {
            printf("Erro: Cliente com ID %d não encontrado! Digite novamente.\n", id_cliente);
        }
    } while (!cliente_existe);

    (*lista)[*qtd].id_cliente = id_cliente;

    int id_entregador;
    int entregador_existe = 0;
    do {
        printf("ID do entregador: ");
        scanf("%d", &id_entregador);

        for (int k = 0; k < qtd_entregadores; k++) {
            if (entregadores[k].id_entregador == id_entregador) {
            entregador_existe = 1;
             break;
            }
        }

        if (!entregador_existe) {
            printf("Erro: Entregador com ID %d não encontrado! Digite novamente.\n", id_entregador);
        }
    } while (!entregador_existe);

    (*lista)[*qtd].id_entregador = id_entregador;
    (*lista)[*qtd].status = 0;

    (*qtd)++;
    printf("Encomenda cadastrada com sucesso! ID da encomenda: %d\n", (*lista)[*qtd - 1].id_encomenda);
}

void listarencomenda(Encomenda **lista, int *qtd)
{
    if (*qtd == 0)
    {
        printf("Nenhuma encomenda foi cadastrada ainda!\n");
        return;
    }

    printf("Lista de Encomendas:\n");
    for (int i = 0; i < *qtd; i++)
    {
        printf("ID do cliente: %d | ID da encomenda: %d | Produto: %s | Status: %d\n",
               (*lista)[i].id_cliente,
               (*lista)[i].id_encomenda,
               (*lista)[i].produto,
               (*lista)[i].status);
    }
}

void alterarencomenda(Encomenda **lista, int *qtd) {
      int id, encontrado = 0;
    listarencomenda(lista, qtd);
    if (*qtd == 0) return;

     printf("\nDigite o ID da encomenda para alterar: ");
    scanf("%d", &id);

    for (int i = 0; i < *qtd; i++) {
        if ((*lista)[i].id_encomenda == id) {
            printf("Novo nome do Produto: ");
            limpa();
            fgets((*lista)[i].produto, 50, stdin);

            printf("Novo Status (0=Pendente, 1=Transito, 2=Entregue): ");
            scanf("%d", &(*lista)[i].status);

        printf("Encomenda atualizada!\n");
        encontrado = 1;
            break;
        }
    }
    if (!encontrado) printf("ID nao encontrado!\n");
}

void removerencomenda(Encomenda **lista, int *qtd) {
    int id, posicao = -1;
    listarencomenda(lista, qtd);
    if (*qtd == 0) return;

    printf("\nDigite o ID da encomenda para remover: ");
    scanf("%d", &id);

    for (int i = 0; i < *qtd; i++) {
        if ((*lista)[i].id_encomenda == id) {
            posicao = i;
            break;
        }
    }

    if (posicao == -1) {
        printf("ID nao encontrado!\n");
        return;
    }

    for (int i = posicao; i < *qtd - 1; i++) {
        (*lista)[i] = (*lista)[i+1];
    }
    (*qtd)--;

    if (*qtd == 0) {
        free(*lista);
        *lista = NULL;
    } else {
        *lista = realloc(*lista, (*qtd) * sizeof(Encomenda));
    }
    printf("Encomenda removida!\n");
}
    void buscarencomendaID(Encomenda *lista,int qtd){

    int id,encontrou = 0;

       if (qtd == 0) {
        printf("Nenhuma encomenda existente.\n");
        return;
    }

    printf("Digite o ID da encomenda para buscar: ");
    scanf("%d", &id);

    for (int i = 0; i < qtd; i++) {
        if (lista[i].id_encomenda == id) {
            printf("ID  Encomenda: %d\n", lista[i].id_encomenda);
            printf("ID Cliente: %d\n", lista[i].id_cliente);
            printf("ID Entregador: %d\n", lista[i].id_entregador);
            printf("Produto : %s", lista[i].produto);
            printf("Status: %d\n", lista[i].status);
            encontrou = 1;
            break;
        }
    }

    if (!encontrou)
        printf("Encomenda inexistente.\n");
}

void cadastroentrega(Entregador **lista, int *qtd)
{
    Entregador *temp = (Entregador *)realloc(*lista, (*qtd + 1) * sizeof(Entregador));

    if (temp == NULL)
    {
        printf("Erro ao alocar memória!\n");
        return;
    }

    *lista = temp;
    (*lista)[*qtd].id_entregador = *qtd + 1;

     printf("\n--- Novo Entregador ---\n");
      printf("Nome: ");
    limpa();
    fgets((*lista)[*qtd].nome_entrega, 50, stdin);
    printf("Veiculo (Moto/Carro/Van): ");
    fgets((*lista)[*qtd].veiculo, 50, stdin);

    (*qtd)++;
    printf("Entregador cadastrado! ID do entregador: %d\n", (*lista)[*qtd - 1].id_entregador);
}

void listarentrega(Entregador **lista, int *qtd)
{
    if (*qtd == 0)
    {
        printf("\nNenhum entregador cadastrado!\n");
        return;
    }
    printf("\n--- Lista de Entregadores ---\n");
    for (int i = 0; i < *qtd; i++)
    {
        printf("ID: %d | Nome: %s | Veiculo: %s\n",
               (*lista)[i].id_entregador,
               (*lista)[i].nome_entrega,
               (*lista)[i].veiculo);
    }
}

void alterarentrega(Entregador **lista, int *qtd) {
    int id, encontrado = 0;
    listarentrega(lista, qtd);
    if (*qtd == 0) return;

    printf("\nDigite o ID do entregador para alterar: ");
    scanf("%d", &id);

    for (int i = 0; i < *qtd; i++) {
        if ((*lista)[i].id_entregador == id) {
            printf("Novo Nome: ");
        limpa();
        fgets((*lista)[i].nome_entrega, 50, stdin);

            printf("Novo Veiculo: ");
            fgets((*lista)[i].veiculo, 50, stdin);

             printf("Entregador atualizado!\n");
            encontrado = 1;
            break;
        }
    }
    if (!encontrado) printf("ID nao encontrado!\n");
}

void removerentrega(Entregador **lista, int *qtd, Encomenda *encomendas, int qtd_encomendas)
{
    int id, posicao = -1;

    listarentrega(lista, qtd);
    if (*qtd == 0) return;

    printf("\nDigite o ID do entregador para remover: ");
    scanf("%d", &id);

    for (int i = 0; i < *qtd; i++) {
        if ((*lista)[i].id_entregador == id) {
            posicao = i;
            break;
        }
    }

    if (posicao == -1) {
        printf("ID nao encontrado!\n");
        return;
    }

      for (int i = 0; i < qtd_encomendas; i++) {
        if (encomendas[i].id_entregador == id) {
            printf("Erro: entregador possui encomendas cadastradas e nao pode ser removido.\n");
            return;
        }
    }

    for (int i = posicao; i < *qtd - 1; i++) {
        (*lista)[i] = (*lista)[i + 1];
    }

    (*qtd)--;

    if (*qtd == 0) {
        free(*lista);
        *lista = NULL;
    } else {
        *lista = realloc(*lista, (*qtd) * sizeof(Entregador));
    }

    printf("Entregador removido!\n");
}

    void buscarentregadorID(Entregador  *lista, int qtd){

    {
        int id,encontrou =0;

          if (qtd == 0) {
        printf("Não existem entregadores cadastrados.\n");
        return;
    }

    printf("Digite o ID do entregador para buscar: ");
    scanf("%d", &id);

    for (int i = 0; i < qtd; i++) {
        if (lista[i].id_entregador == id) {
            printf("ID: %d\n", lista[i].id_entregador);
            printf("Nome: %s", lista[i].nome_entrega);
            printf("Veiculo: %s", lista[i].veiculo);
            encontrou = 1;
            break;
        }
    }

    if (!encontrou)
        printf("Entregador inexistente.\n");
}

    }


int main()
{
    Cliente *clientes = NULL;
      int qtd_clientes = 0;

    Encomenda *encomendas = NULL;
    int qtd_encomendas = 0;

    Entregador *entregadores = NULL;
    int qtd_entregadores = 0;

    int opcao, subopcao;

    do
    {
        printf("SISTEMA DE ENTREGAS:\n");
         printf("Escolha:\n");
         printf("1. Gerenciar Clientes:\n");
        printf("2. Gerenciar Encomendas:\n");
        printf("3. Gerenciar Entregadores:\n");
         printf("digite 0 para sair:\n");
        scanf("%d", &opcao);

        switch (opcao)
        {
        case 1:
            printf("\n--- MENU CLIENTES ---\n");
            printf("1. Cadastrar Cliente\n");
            printf("2. Listar Clientes\n");
            printf("3. Alterar Clientes\n");
            printf("4. Deletar Clientes\n");
            printf("5. Buscar Clientes por ID\n");
            printf("Opcao: ");
            scanf("%d", &subopcao);

            if (subopcao == 1)
                cadastrocliente(&clientes, &qtd_clientes);
            else if (subopcao == 2)
                listarcliente(&clientes, &qtd_clientes);
            else if (subopcao == 3)
                alterarcliente(&clientes, &qtd_clientes);
            else if (subopcao == 4)
                removercliente(&clientes, &qtd_clientes, encomendas, qtd_encomendas);
            else if (subopcao == 5)
                buscarID(clientes, qtd_clientes);
            break;

        case 2:
            printf("\n--- MENU ENCOMENDAS ---\n");
            printf("1. Nova Encomenda\n");
            printf("2. Listar Encomendas\n");
            printf("3. Alterar encomenda:\n");
            printf("4. Deletar Encomenda:\n");
            printf("5. Buscar Encomenda pelo ID\n");
            printf("Opcao: ");
            scanf("%d", &subopcao);

            if (subopcao == 1)
                cadastroencomenda(&encomendas, &qtd_encomendas, clientes, qtd_clientes, entregadores, qtd_entregadores);
            else if (subopcao == 2)
                listarencomenda(&encomendas, &qtd_encomendas);
            else if (subopcao == 3)
                alterarencomenda(&encomendas, &qtd_encomendas);
            else if (subopcao == 4)
                removerencomenda(&encomendas, &qtd_encomendas);
            else if (subopcao == 5)
                 buscarencomendaID(encomendas, qtd_encomendas);
            break;

        case 3:
            printf("\n--- MENU ENTREGADORES ---\n");
            printf("1. Cadastrar Entregador\n");
            printf("2. Listar Entregadores\n");
            printf("3. Alterar Entregadores:\n");
            printf("Deletar Entregadores:\n");
            printf("5.Buscar Entregador pela ID\n");
            printf("Opcao: ");
            scanf("%d", &subopcao);

            if (subopcao == 1)
                cadastroentrega(&entregadores, &qtd_entregadores);
            else if (subopcao == 2)
                listarentrega(&entregadores, &qtd_entregadores);
            else if (subopcao == 3)
                alterarentrega(&entregadores, &qtd_entregadores);
              else if (subopcao == 4)
                removerentrega(&entregadores, &qtd_entregadores, encomendas, qtd_encomendas);
            else if (subopcao == 5)
                buscarentregadorID(entregadores, qtd_entregadores);

                break;

        case 0:
            printf("Sistema encerrado.\n");
            break;

        default:
            printf("Opcao invalida! Tente novamente.\n");
        }

    } while (opcao != 0);

    printf("Programa encerrado!\n");
    free(clientes);
    free(encomendas);
    free(entregadores);

    return 0;
}
