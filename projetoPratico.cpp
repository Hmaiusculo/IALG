#include <iostream>
#include <fstream>
#include <string>
#include <sstream>

using namespace std;

const char NOME_ARQUIVO[] = "dados_dos_clientes.txt";

struct cliente {
    int id;
    string nome;
    int ano;
    char situacao_cadastral;
    string endereco;
    float limite_de_credito;
};

// Converte uma linha inteira para inteiro. Recusa caracteres extras.
bool converterInteiro(string linha, int &valor) {
    stringstream conversao(linha);
    char caractereExtra;

    if (!(conversao >> valor)) {
        return false;
    }

    if (conversao >> caractereExtra) {
        return false;
    }

    return true;
}

// Converte uma linha inteira para numero real. Recusa caracteres extras.
bool converterReal(string linha, float &valor) {
    stringstream conversao(linha);
    char caractereExtra;

    if (!(conversao >> valor)) {
        return false;
    }

    if (conversao >> caractereExtra) {
        return false;
    }

    return true;
}

// Le a quantidade indicada no fim do arquivo e confere o total de linhas.
int lerQuantidade() {
    ifstream arquivo(NOME_ARQUIVO);

    // Um arquivo ainda inexistente representa um cadastro vazio.
    if (!arquivo.is_open()) {
        return 0;
    }

    string linha;
    string ultimaLinha;
    int totalLinhas = 0;

    while (getline(arquivo, linha)) {
        ultimaLinha = linha;
        totalLinhas++;
    }

    arquivo.close();

    int quantidade;

    if (totalLinhas == 0 || !converterInteiro(ultimaLinha, quantidade)) {
        return -1;
    }

    if (quantidade < 0 || (totalLinhas - 1) % 6 != 0
        || (totalLinhas - 1) / 6 != quantidade) {
        return -1;
    }

    return quantidade;
}

// Le os registros do arquivo. O arquivo guarda seis linhas por cliente.
bool lerArqClientes(cliente vetor[], int quantidade) {
    ifstream arquivo(NOME_ARQUIVO);

    if (!arquivo.is_open()) {
        return quantidade == 0;
    }

    string linha;

    for (int i = 0; i < quantidade; i++) {
        if (!getline(arquivo, linha) || !converterInteiro(linha, vetor[i].id)) {
            arquivo.close();
            return false;
        }

        if (!getline(arquivo, vetor[i].nome)) {
            arquivo.close();
            return false;
        }

        if (!getline(arquivo, linha) || !converterInteiro(linha, vetor[i].ano)) {
            arquivo.close();
            return false;
        }

        if (!getline(arquivo, linha) || linha.length() != 1) {
            arquivo.close();
            return false;
        }
        vetor[i].situacao_cadastral = linha[0];

        if (!getline(arquivo, vetor[i].endereco)) {
            arquivo.close();
            return false;
        }

        if (!getline(arquivo, linha) || !converterReal(linha, vetor[i].limite_de_credito)) {
            arquivo.close();
            return false;
        }
    }

    // A ultima linha precisa repetir a quantidade lida no inicio.
    if (!getline(arquivo, linha)) {
        arquivo.close();
        return false;
    }

    int quantidadeFinal;
    bool quantidadeConfere = converterInteiro(linha, quantidadeFinal)
                          && quantidadeFinal == quantidade;

    arquivo.close();
    return quantidadeConfere;
}

// Grava os registros em texto e informa ao chamador se a gravacao funcionou.
bool escreveArqClientes(cliente vetor[], int quantidade) {
    ofstream arquivo(NOME_ARQUIVO);

    if (!arquivo.is_open()) {
        return false;
    }

    for (int i = 0; i < quantidade; i++) {
        arquivo << vetor[i].id << '\n';
        arquivo << vetor[i].nome << '\n';
        arquivo << vetor[i].ano << '\n';
        arquivo << vetor[i].situacao_cadastral << '\n';
        arquivo << vetor[i].endereco << '\n';
        arquivo << vetor[i].limite_de_credito << '\n';
    }

    arquivo << quantidade << '\n';
    arquivo.close();

    return !arquivo.fail();
}

// Insertion Sort mantem os clientes em ordem crescente de ID.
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

bool idsUnicos(cliente vetor[], int quantidade) {
    for (int i = 1; i < quantidade; i++) {
        if (vetor[i - 1].id == vetor[i].id) {
            return false;
        }
    }

    return true;
}

// Busca binaria recursiva: o vetor precisa estar ordenado por ID.
int buscaBinariaRecursiva(cliente vetor[], int inicio, int fim, int id) {
    if (inicio > fim) {
        return -1;
    }

    int meio = inicio + (fim - inicio) / 2;

    if (vetor[meio].id == id) {
        return meio;
    }

    if (id < vetor[meio].id) {
        return buscaBinariaRecursiva(vetor, inicio, meio - 1, id);
    }

    return buscaBinariaRecursiva(vetor, meio + 1, fim, id);
}

// Aumenta a capacidade do vetor dinamico quando ele fica cheio.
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

// Adiciona um registro sem executar entrada ou saida de dados.
void adicionarCliente(cliente *&vetor, int &quantidade, int &capacidade, cliente novo) {
    if (quantidade == capacidade) {
        redimensionarVetor(vetor, capacidade);
    }

    vetor[quantidade] = novo;
    quantidade++;
    ordenarPorId(vetor, quantidade);
}

// Substitui um registro e restaura a ordem exigida pela busca binaria.
void atualizarCliente(cliente vetor[], int quantidade, int posicao, cliente atualizado) {
    vetor[posicao] = atualizado;
    ordenarPorId(vetor, quantidade);
}

void copiarVetor(cliente original[], cliente copia[], int quantidade) {
    for (int i = 0; i < quantidade; i++) {
        copia[i] = original[i];
    }
}

// Insertion Sort para nomes, sem entrada ou saida de dados.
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

// Selection Sort para anos de nascimento.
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

// Particiona o vetor para o Quick Sort por limite de credito.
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

// Entrada de usuario: mantem prompts fora das funcoes de processamento.
bool lerInteiroTeclado(string mensagem, int &valor) {
    string linha;
    cout << mensagem;
    getline(cin, linha);
    return converterInteiro(linha, valor);
}

bool lerRealTeclado(string mensagem, float &valor) {
    string linha;
    cout << mensagem;
    getline(cin, linha);
    return converterReal(linha, valor);
}

bool solicitarCliente(cliente &novo) {
    string linha;

    if (!lerInteiroTeclado("ID: ", novo.id)) {
        return false;
    }

    cout << "Nome: ";
    if (!getline(cin, novo.nome) || novo.nome.empty()) {
        return false;
    }

    if (!lerInteiroTeclado("Ano de nascimento: ", novo.ano)) {
        return false;
    }

    cout << "Situacao cadastral (um caractere): ";
    if (!getline(cin, linha) || linha.length() != 1) {
        return false;
    }
    novo.situacao_cadastral = linha[0];

    cout << "Endereco: ";
    if (!getline(cin, novo.endereco) || novo.endereco.empty()) {
        return false;
    }

    if (!lerRealTeclado("Limite de credito: ", novo.limite_de_credito)) {
        return false;
    }

    return true;
}

void imprimirCliente(cliente c) {
    cout << endl << "ID: " << c.id << endl;
    cout << "Nome: " << c.nome << endl;
    cout << "Ano de nascimento: " << c.ano << endl;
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

void prepararListaPorNome(cliente vetor[], cliente copia[], int quantidade) {
    copiarVetor(vetor, copia, quantidade);
    insertionSortNome(copia, quantidade);
}

void prepararListaPorAno(cliente vetor[], cliente copia[], int quantidade) {
    copiarVetor(vetor, copia, quantidade);
    selectionSortAno(copia, quantidade);
}

void prepararListaPorLimite(cliente vetor[], cliente copia[], int quantidade) {
    copiarVetor(vetor, copia, quantidade);
    quickSortLimite(copia, 0, quantidade - 1);
}

int main() {
    int quantidade = lerQuantidade();

    if (quantidade < 0) {
        cout << "Arquivo de dados invalido. Nenhum dado foi alterado." << endl;
        return 1;
    }

    int capacidade = quantidade;
    if (capacidade < 2) {
        capacidade = 2;
    }

    cliente *vetClientes = new cliente[capacidade];

    if (!lerArqClientes(vetClientes, quantidade)) {
        cout << "Nao foi possivel ler os dados. O arquivo foi preservado." << endl;
        delete[] vetClientes;
        return 1;
    }

    ordenarPorId(vetClientes, quantidade);

    if (!idsUnicos(vetClientes, quantidade)) {
        cout << "Arquivo contem IDs repetidos. Nenhum dado foi alterado." << endl;
        delete[] vetClientes;
        return 1;
    }

    int opcao = -1;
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
        cout << "0 - Salvar e sair" << endl;

        if (!lerInteiroTeclado("Escolha uma opcao: ", opcao)) {
            if (cin.eof()) {
                cout << endl << "Entrada encerrada. Salvando e saindo." << endl;
                if (escreveArqClientes(vetClientes, quantidade)) {
                    cout << "Registros salvos." << endl;
                } else {
                    cout << "Erro ao salvar os registros." << endl;
                }
                opcao = 0;
            } else {
                cout << endl << "Opcao invalida." << endl;
                opcao = -1;
            }
        } else {
            switch (opcao) {
                case 1: {
                    cliente novo;
                    cout << endl << "Digite os dados do cliente." << endl;

                    if (!solicitarCliente(novo)) {
                        cout << endl << "Dados invalidos. Cadastro cancelado." << endl;
                    } else if (buscaBinariaRecursiva(
                                   vetClientes, 0, quantidade - 1, novo.id
                               ) != -1) {
                        cout << endl << "Ja existe um cliente com esse ID." << endl;
                    } else {
                        adicionarCliente(
                            vetClientes, quantidade, capacidade, novo
                        );
                        cout << endl << "Cliente cadastrado com sucesso." << endl;
                    }
                    break;
                }

                case 2:
                    imprimirArqClientes(vetClientes, quantidade);
                    break;

                case 3: {
                    int id;
                    if (!lerInteiroTeclado("Digite o ID do cliente: ", id)) {
                        cout << endl << "ID invalido." << endl;
                        break;
                    }

                    int posicao = buscaBinariaRecursiva(
                        vetClientes, 0, quantidade - 1, id
                    );
                    if (posicao == -1) {
                        cout << endl << "Cliente nao encontrado." << endl;
                    } else {
                        cout << endl << "Cliente encontrado." << endl;
                        imprimirCliente(vetClientes[posicao]);
                    }
                    break;
                }

                case 4:
                    if (escreveArqClientes(vetClientes, quantidade)) {
                        cout << endl << "Registros salvos." << endl;
                    } else {
                        cout << endl << "Erro ao salvar os registros." << endl;
                    }
                    break;

                case 5: {
                    if (quantidade == 0) {
                        cout << endl << "Nenhum cliente cadastrado." << endl;
                        break;
                    }

                    int id;
                    if (!lerInteiroTeclado(
                            "Digite o ID do cliente que deseja alterar: ", id
                        )) {
                        cout << endl << "ID invalido." << endl;
                        break;
                    }

                    int posicao = buscaBinariaRecursiva(
                        vetClientes, 0, quantidade - 1, id
                    );
                    if (posicao == -1) {
                        cout << endl << "Cliente nao encontrado." << endl;
                        break;
                    }

                    cliente atualizado;
                    cout << endl << "Digite os novos dados do cliente." << endl;
                    if (!solicitarCliente(atualizado)) {
                        cout << endl << "Dados invalidos. Alteracao cancelada." << endl;
                        break;
                    }

                    int outraPosicao = buscaBinariaRecursiva(
                        vetClientes, 0, quantidade - 1, atualizado.id
                    );
                    if (outraPosicao != -1 && outraPosicao != posicao) {
                        cout << endl << "Ja existe outro cliente com esse ID." << endl;
                        break;
                    }

                    atualizarCliente(
                        vetClientes, quantidade, posicao, atualizado
                    );
                    cout << endl << "Dados do cliente alterados com sucesso." << endl;
                    break;
                }

                case 6:
                    if (quantidade == 0) {
                        cout << endl << "Nenhum cliente cadastrado." << endl;
                    } else {
                        cliente *copia = new cliente[quantidade];
                        prepararListaPorNome(vetClientes, copia, quantidade);
                        cout << endl << "===== CLIENTES ORDENADOS POR NOME =====" << endl;
                        imprimirArqClientes(copia, quantidade);
                        delete[] copia;
                    }
                    break;

                case 7:
                    if (quantidade == 0) {
                        cout << endl << "Nenhum cliente cadastrado." << endl;
                    } else {
                        cliente *copia = new cliente[quantidade];
                        prepararListaPorAno(vetClientes, copia, quantidade);
                        cout << endl << "===== CLIENTES ORDENADOS POR ANO =====" << endl;
                        imprimirArqClientes(copia, quantidade);
                        delete[] copia;
                    }
                    break;

                case 8:
                    if (quantidade == 0) {
                        cout << endl << "Nenhum cliente cadastrado." << endl;
                    } else {
                        cliente *copia = new cliente[quantidade];
                        prepararListaPorLimite(vetClientes, copia, quantidade);
                        cout << endl << "===== CLIENTES ORDENADOS POR LIMITE DE CREDITO =====" << endl;
                        imprimirArqClientes(copia, quantidade);
                        delete[] copia;
                    }
                    break;

                case 0:
                    if (escreveArqClientes(vetClientes, quantidade)) {
                        cout << endl << "Registros salvos. Encerrando." << endl;
                    } else {
                        cout << endl << "Erro ao salvar os registros." << endl;
                    }
                    break;

                default:
                    cout << endl << "Opcao invalida. Tente novamente." << endl;
            }
        }
    } while (opcao != 0);

    delete[] vetClientes;
    return 0;
}
