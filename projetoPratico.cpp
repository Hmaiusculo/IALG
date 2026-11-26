
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
using namespace std;

struct cliente {
    int id;
    string nome;
    int ano;
    char situacao_cadastral;
    string endereco;
    float limite_de_credito;
};

int lerQuantidade() {
    ifstream arquivo("dados_dos_clientes");

    if (!arquivo.is_open()) {
        return 0;
    }

    string linha;
    string ultimaLinha;
    int linhas = 0;

    while (getline(arquivo, linha)) {
        ultimaLinha = linha;
        linhas++;
    }

    arquivo.close();

    if (linhas == 0) {
        return 0;
    }

    stringstream conversao(ultimaLinha);
    int quantidade = 0;

    if (!(conversao >> quantidade) || quantidade < 0) {
        return 0;
    }

    if (linhas != quantidade * 6 + 1) {
        return 0;
    }

    return quantidade;
}

void lerArqClientes(cliente vetor[], int quantidade) {
    ifstream arquivo("dados_dos_clientes");

    if (!arquivo.is_open()) {
        return;
    }

    for (int i = 0; i < quantidade; i++) {
        arquivo >> vetor[i].id;
        arquivo.ignore();

        getline(arquivo, vetor[i].nome);

        arquivo >> vetor[i].ano;
        arquivo >> vetor[i].situacao_cadastral;
        arquivo.ignore();

        getline(arquivo, vetor[i].endereco);

        arquivo >> vetor[i].limite_de_credito;
        arquivo.ignore();
    }

    arquivo.close();
}

void escreveArqClientes(cliente vetor[], int quantidade) {
    ofstream arquivo("dados_dos_clientes");

    if (!arquivo.is_open()) {
        cout << endl << "Erro ao salvar o arquivo." << endl;
        return;
    }

    for (int i = 0; i < quantidade; i++) {
        arquivo << vetor[i].id << endl;
        arquivo << vetor[i].nome << endl;
        arquivo << vetor[i].ano << endl;
        arquivo << vetor[i].situacao_cadastral << endl;
        arquivo << vetor[i].endereco << endl;
        arquivo << vetor[i].limite_de_credito << endl;
    }

    arquivo << quantidade << endl;

    arquivo.close();
}

void ordenarPorId(cliente vetor[], int quantidade) {
    for (int i = 1; i < quantidade; i++) {
        cliente auxiliar = vetor[i];
        int j = i - 1;

        while (j >= 0 && vetor[j].id > auxiliar.id) {
            vetor[j + 1] = vetor[j];
            j--;
        }

        vetor[j + 1] = auxiliar;
    }
}

int buscaBinariaRecursiva(cliente vetor[], int inicio, int fim, int id) {
    if (inicio > fim) {
        return -1;
    }

    int meio = (inicio + fim) / 2;

    if (vetor[meio].id == id) {
        return meio;
    }

    if (id < vetor[meio].id) {
        return buscaBinariaRecursiva(vetor, inicio, meio - 1, id);
    }

    return buscaBinariaRecursiva(vetor, meio + 1, fim, id);
}

void redimensionarVetor(cliente *&vetor, int &capacidade) {
    int novaCapacidade = capacidade * 2;

    cliente *novoVetor = new cliente[novaCapacidade];

    for (int i = 0; i < capacidade; i++) {
        novoVetor[i] = vetor[i];
    }

    delete[] vetor;

    vetor = novoVetor;
    capacidade = novaCapacidade;
}

void adicionarCliente(cliente *&vetor, int &quantidade, int &capacidade, cliente novo) {
    if (quantidade == capacidade) {
        redimensionarVetor(vetor, capacidade);
    }

    vetor[quantidade] = novo;
    quantidade++;

    ordenarPorId(vetor, quantidade);
}

void alterarCliente(cliente vetor[], int quantidade) {
    if (quantidade == 0) {
        cout << endl << "Nenhum cliente cadastrado." << endl;
        return;
    }

    int id;

    cout << endl << "Digite o ID do cliente que deseja alterar: ";
    cin >> id;

    if (!cin) {
        cin.clear();
        cin.ignore();
        cout << endl << "ID invalido." << endl;
        return;
    }

    cin.ignore();

    int posicao = buscaBinariaRecursiva(vetor, 0, quantidade - 1, id);

    if (posicao == -1) {
        cout << endl << "Cliente nao encontrado." << endl;
        return;
    }

    cliente atualizado = vetor[posicao];

    cout << endl << "Cliente encontrado!" << endl;
    cout << "Digite os novos dados." << endl;

    cout << "Novo ID: ";
    cin >> atualizado.id;

    if (!cin) {
        cin.clear();
        cin.ignore();
        cout << endl << "Entrada invalida. Alteracao cancelada." << endl;
        return;
    }

    cin.ignore();

    int posicaoID = buscaBinariaRecursiva(
        vetor, 0, quantidade - 1, atualizado.id
    );

    if (posicaoID != -1 && posicaoID != posicao) {
        cout << endl << "Ja existe outro cliente com esse ID." << endl;
        return;
    }

    cout << "Novo nome: ";
    getline(cin, atualizado.nome);

    cout << "Novo ano: ";
    cin >> atualizado.ano;

    if (!cin) {
        cin.clear();
        cin.ignore();
        cout << endl << "Entrada invalida. Alteracao cancelada." << endl;
        return;
    }

    cout << "Nova situacao cadastral: ";
    cin >> atualizado.situacao_cadastral;
    cin.ignore();

    cout << "Novo endereco: ";
    getline(cin, atualizado.endereco);

    cout << "Novo limite de credito: ";
    cin >> atualizado.limite_de_credito;

    if (!cin) {
        cin.clear();
        cin.ignore();
        cout << endl << "Entrada invalida. Alteracao cancelada." << endl;
        return;
    }

    cin.ignore();

    vetor[posicao] = atualizado;

    ordenarPorId(vetor, quantidade);

    cout << endl << "Dados do cliente alterados com sucesso!" << endl;
}

void imprimirCliente(cliente c) {
    cout << endl << "ID: " << c.id << endl;
    cout << "Nome: " << c.nome << endl;
    cout << "Ano: " << c.ano << endl;
    cout << "Situacao cadastral: " << c.situacao_cadastral << endl;
    cout << "Endereco: " << c.endereco << endl;
    cout << "Limite de credito: " << c.limite_de_credito << endl;
}

void imprimirArqClientes(cliente vetor[], int quantidade) {
    if (quantidade == 0) {
        cout << endl << "Nenhum cliente cadastrado." << endl;
        return;
    }

    for (int i = 0; i < quantidade; i++) {
        imprimirCliente(vetor[i]);
    }
}

void copiarVetor(cliente original[], cliente copia[], int quantidade) {
    for (int i = 0; i < quantidade; i++) {
        copia[i] = original[i];
    }
}

void insertionSortNome(cliente vetor[], int quantidade) {
    for (int i = 1; i < quantidade; i++) {
        cliente auxiliar = vetor[i];
        int j = i - 1;

        while (j >= 0 && vetor[j].nome > auxiliar.nome) {
            vetor[j + 1] = vetor[j];
            j--;
        }

        vetor[j + 1] = auxiliar;
    }
}

void selectionSortAno(cliente vetor[], int quantidade) {
    for (int i = 0; i < quantidade - 1; i++) {
        int menor = i;

        for (int j = i + 1; j < quantidade; j++) {
            if (vetor[j].ano < vetor[menor].ano) {
                menor = j;
            }
        }

        if (menor != i) {
            cliente auxiliar = vetor[i];
            vetor[i] = vetor[menor];
            vetor[menor] = auxiliar;
        }
    }
}

int particionarLimite(cliente vetor[], int inicio, int fim) {
    float pivo = vetor[fim].limite_de_credito;
    int i = inicio - 1;

    for (int j = inicio; j < fim; j++) {
        if (vetor[j].limite_de_credito <= pivo) {
            i++;

            cliente auxiliar = vetor[i];
            vetor[i] = vetor[j];
            vetor[j] = auxiliar;
        }
    }

    cliente auxiliar = vetor[i + 1];
    vetor[i + 1] = vetor[fim];
    vetor[fim] = auxiliar;

    return i + 1;
}

void quickSortLimite(cliente vetor[], int inicio, int fim) {
    if (inicio < fim) {
        int pivo = particionarLimite(vetor, inicio, fim);

        quickSortLimite(vetor, inicio, pivo - 1);
        quickSortLimite(vetor, pivo + 1, fim);
    }
}

void listarPorNome(cliente vetor[], int quantidade) {
    if (quantidade == 0) {
        cout << endl << "Nenhum cliente cadastrado." << endl;
        return;
    }

    cliente *copia = new cliente[quantidade];

    copiarVetor(vetor, copia, quantidade);
    insertionSortNome(copia, quantidade);

    cout << endl << "===== CLIENTES ORDENADOS POR NOME =====" << endl;

    imprimirArqClientes(copia, quantidade);

    delete[] copia;
}

void listarPorAno(cliente vetor[], int quantidade) {
    if (quantidade == 0) {
        cout << endl << "Nenhum cliente cadastrado." << endl;
        return;
    }

    cliente *copia = new cliente[quantidade];

    copiarVetor(vetor, copia, quantidade);
    selectionSortAno(copia, quantidade);

    cout << endl << "===== CLIENTES ORDENADOS POR ANO =====" << endl;

    imprimirArqClientes(copia, quantidade);

    delete[] copia;
}

void listarPorLimite(cliente vetor[], int quantidade) {
    if (quantidade == 0) {
        cout << endl << "Nenhum cliente cadastrado." << endl;
        return;
    }

    cliente *copia = new cliente[quantidade];

    copiarVetor(vetor, copia, quantidade);
    quickSortLimite(copia, 0, quantidade - 1);

    cout << endl << "===== CLIENTES ORDENADOS POR LIMITE DE CREDITO =====" << endl;

    imprimirArqClientes(copia, quantidade);

    delete[] copia;
}

int main() {
    int quantidade = lerQuantidade();

    int capacidade = quantidade;

    if (capacidade < 2) {
        capacidade = 2;
    }

    cliente *vetClientes = new cliente[capacidade];

    lerArqClientes(vetClientes, quantidade);

    ordenarPorId(vetClientes, quantidade);

    int opcao;

    do {
        cout << endl << "===== MENU DE CLIENTES =====" << endl;
        cout << "1 - Cadastrar cliente" << endl;
        cout << "2 - Listar clientes" << endl;
        cout << "3 - Buscar cliente por ID" << endl;
        cout << "4 - Salvar registros" << endl;
        cout << "5 - Alterar dados de cliente" << endl;
        cout << "6 - Listar clientes por nome (Insertion Sort)" << endl;
        cout << "7 - Listar clientes por ano (Selection Sort)" << endl;
        cout << "8 - Listar clientes por limite (Quick Sort)" << endl;
        cout << "0 - Sair" << endl;
        cout << "Escolha uma opcao: ";

        if (!(cin >> opcao)) {
            cin.clear();
            cin.ignore();
            opcao = -1;
        } else {
            cin.ignore();
        }

        switch (opcao) {

            case 1: {
                cliente novo;

                cout << endl << "ID: ";
                cin >> novo.id;

                if (!cin) {
                    cin.clear();
                    cin.ignore();
                    cout << endl << "Entrada invalida. Cadastro cancelado." << endl;
                    break;
                }

                cin.ignore();

                int posicao = buscaBinariaRecursiva(
                    vetClientes, 0, quantidade - 1, novo.id
                );

                if (posicao != -1) {
                    cout << endl << "Ja existe um cliente com esse ID." << endl;
                    break;
                }

                cout << "Nome: ";
                getline(cin, novo.nome);

                cout << "Ano: ";
                cin >> novo.ano;

                if (!cin) {
                    cin.clear();
                    cin.ignore();
                    cout << endl << "Entrada invalida. Cadastro cancelado." << endl;
                    break;
                }

                cout << "Situacao cadastral: ";
                cin >> novo.situacao_cadastral;
                cin.ignore();

                cout << "Endereco: ";
                getline(cin, novo.endereco);

                cout << "Limite de credito: ";
                cin >> novo.limite_de_credito;

                if (!cin) {
                    cin.clear();
                    cin.ignore();
                    cout << endl << "Entrada invalida. Cadastro cancelado." << endl;
                    break;
                }

                cin.ignore();

                adicionarCliente(
                    vetClientes, quantidade, capacidade, novo
                );

                cout << endl << "Cliente cadastrado com sucesso!" << endl;

                break;
            }

            case 2:
                imprimirArqClientes(vetClientes, quantidade);
                break;

            case 3: {
                if (quantidade == 0) {
                    cout << endl << "Nenhum cliente cadastrado." << endl;
                    break;
                }

                int id;

                cout << endl << "Digite o ID do cliente: ";
                cin >> id;

                if (!cin) {
                    cin.clear();
                    cin.ignore();
                    cout << endl << "ID invalido." << endl;
                    break;
                }

                cin.ignore();

                int posicao = buscaBinariaRecursiva(
                    vetClientes, 0, quantidade - 1, id
                );

                if (posicao != -1) {
                    cout << endl << "Cliente encontrado!" << endl;
                    imprimirCliente(vetClientes[posicao]);
                } else {
                    cout << endl << "Cliente nao encontrado." << endl;
                }

                break;
            }

            case 4:
                escreveArqClientes(vetClientes, quantidade);
                cout << endl << "Registros salvos!" << endl;
                break;

            case 5:
                alterarCliente(vetClientes, quantidade);
                break;

            case 6:
                listarPorNome(vetClientes, quantidade);
                break;

            case 7:
                listarPorAno(vetClientes, quantidade);
                break;

            case 8:
                listarPorLimite(vetClientes, quantidade);
                break;

            case 0:
                escreveArqClientes(vetClientes, quantidade);
                cout << endl << "Registros salvos. Encerrando o programa..." << endl;
                break;

            default:
                cout << endl << "Opcao invalida. Tente novamente." << endl;
        }

    } while (opcao != 0);

    delete[] vetClientes;

    return 0;
}
