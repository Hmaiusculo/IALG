# Relatório técnico final - Sistema de Gerenciamento de Clientes

**Disciplina:** Introdução aos Algoritmos (IALG - GAC124), UFLA

**Versão do enunciado:** 2026/2

**Fonte analisada:** `projetoPratico.cpp`

## 1. Resumo do sistema

O programa cadastra, lista, busca, altera e salva clientes. Os registros ficam em um vetor alocado dinamicamente e são persistidos em arquivo texto. A busca por ID usa busca binária recursiva e o vetor principal é mantido ordenado por ID. Há listagens temporárias com Insertion Sort por nome, Selection Sort por ano e Quick Sort por limite de crédito.

## 2. Matriz de requisitos técnicos

Os requisitos abaixo seguem a entrega parcial e a entrega final descritas no enunciado 2026/2. Cada requisito de código aponta para um trecho verificável de `projetoPratico.cpp`.

### Entrega parcial: requisitos técnicos

| Requisito | Evidência no código | Situação |
|---|---|---|
| Aplicação compila e executa | `main`, linhas 394-597; compilação com `g++ -std=c++11 -Wall -Wextra -pedantic` sem diagnósticos | Atendido na verificação local |
| Menu com pelo menos três opções funcionais | Opções 1-8 e 0, linhas 425-434; operações no `switch`, linhas 450-591 | Atendido |
| Leitura de dados pelo teclado | `lerInteiroTeclado`, `lerRealTeclado` e `solicitarCliente`, linhas 311-357 | Atendido |
| Exibição de resultados e mensagens | `imprimirCliente` e `imprimirArqClientes`, linhas 359-377; mensagens nas operações do menu | Atendido |
| Pelo menos dois subprogramas além de `main` | Exemplos: `buscaBinariaRecursiva` (191), `adicionarCliente` (224), `selectionSortAno` (262) | Atendido |
| Separação entre interface e processamento | Entrada e impressão ficam em funções de interface (310-377); busca, atualização, inserção e ordenação não usam `cin`/`cout` (165-308); `main` coordena as chamadas | Atendido após revisão |
| Condicionais e repetição | `if`/`else` (p.ex. 192-206) e laços `for`/`while` (p.ex. 64, 95, 150, 167-177) | Atendido |
| Vetor para armazenar registros | Parâmetros de vetor e vetor principal `vetClientes`, linhas 407-415 | Atendido |
| Busca sequencial ou binária | `buscaBinariaRecursiva`, linhas 191-207; chamadas em 457-459, 481-483, 515-517 e 530-532 | Atendido com busca binária |
| Leitura e escrita em arquivo texto | `lerQuantidade` e `lerArqClientes`, linhas 51-140; `escreveArqClientes`, linhas 142-163 | Atendido |
| Strings com `getline()` | Leitura de nomes, endereços e entrada completa, linhas 101, 117, 314, 333, 342 e 348 | Atendido |
| Alocação dinâmica, quando aplicável | `new[]` na inicialização (407), redimensionamento (210-221), cópias de ordenação (549-578) e `delete[]` (595) | Atendido |

### Entrega final: requisitos adicionais e cumulativos

| Requisito | Evidência no código | Situação |
|---|---|---|
| Todos os conteúdos da entrega parcial | Matriz acima | Atendido no código revisado |
| `struct` com múltiplos campos | `struct cliente`, linhas 10-17 | Atendido: seis campos |
| Arquivo para persistência | Nome centralizado na constante da linha 8; leitura/escrita em 51-163 | Atendido: texto simples |
| Algoritmos de ordenação | Insertion Sort (165-177 e 247-259), Selection Sort (261-278), Quick Sort (280-308) | Atendido: três algoritmos |
| Busca binária em dados ordenados | Ordenação por ID na carga/inserção/alteração (166-177, 224-238, 415); busca em 191-207 | Atendido |
| Recursão, se aplicável | Busca binária recursiva, linhas 191-207; Quick Sort recursivo, linhas 302-308 | Atendido |
| Relatório final com requisitos e respectivos códigos | Este relatório apresenta a matriz, as referências de linha e trechos dos algoritmos | DOCX editável para revisão; exportar em PDF para entrega |
| Menu completo com as funcionalidades implementadas | Cadastro, listagem, busca, salvamento, alteração e três ordenações, linhas 425-434 e 450-591 | Atendido |
| Persistência funcionando | Leitura, gravação, validação do arquivo e confirmação ao usuário, linhas 51-163 e 493-499/581-587 | Atendido nos fluxos verificados |
| Ordenação funcionando | Algoritmos nas linhas 165-308; opções 6-8 preparam cópias e exibem, linhas 545-579 | Atendido nos fluxos verificados |
| Busca binária funcionando | Linhas 191-207; fluxo de busca no menu, linhas 474-491 | Atendido nos fluxos verificados |
| Código organizado e comentado | Funções separadas por responsabilidade e comentários antes dos algoritmos e persistência | Atendido; comentários podem ser expandidos para fins de apresentação |
| Robustez: erros tratados e sem travamentos | Conversão estrita de entrada (19-49, 311-323), validação de arquivo (71-139), IDs repetidos (417-420), duplicidade no cadastro/alteração (457-465 e 530-536), tratamento de EOF (436-448) e mensagens de falha de gravação (493-499 e 581-587) | Atendido nos casos verificados; ver limites abaixo |
| Seminário com demonstração | É uma atividade presencial; o código não comprova sua realização | Pendente da equipe |
| Entrevista individual e explicação do código | É uma avaliação individual; o código não comprova domínio de cada integrante | Pendente de cada integrante |

## 3. Trechos representativos

### Registro de cliente

```cpp
struct cliente {
    int id;
    string nome;
    int ano;
    char situacao_cadastral;
    string endereco;
    float limite_de_credito;
};
```

Origem: `projetoPratico.cpp`, linhas 10-17.

### Busca binária recursiva

```cpp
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
```

Origem: `projetoPratico.cpp`, linhas 191-207. O vetor precisa estar em ordem crescente de ID; essa condição é mantida por `ordenarPorId`.

### Ordenação por Selection Sort

```cpp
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
```

Origem: `projetoPratico.cpp`, linhas 262-278. A rotina recebe e reorganiza um vetor; não solicita nem imprime dados.

### Persistência textual

```cpp
for (int i = 0; i < quantidade; i++) {
    arquivo << vetor[i].id << '\n';
    arquivo << vetor[i].nome << '\n';
    arquivo << vetor[i].ano << '\n';
    arquivo << vetor[i].situacao_cadastral << '\n';
    arquivo << vetor[i].endereco << '\n';
    arquivo << vetor[i].limite_de_credito << '\n';
}
arquivo << quantidade << '\n';
```

Origem: `projetoPratico.cpp`, linhas 150-159. Cada registro ocupa seis linhas e a última linha registra a quantidade total.

## 4. Correções feitas nesta revisão

1. O programa agora usa o arquivo `dados_dos_clientes.txt`, igual ao nome documentado no README.
2. O formato de persistência foi documentado e validado na leitura antes de permitir alteração dos dados.
3. O arquivo antigo `dadosClientes` foi mantido sem alterações e não é carregado pelo programa. Ele tem três registros com somente ID, nome, ano e endereço, sem situação, limite ou totalizador; por isso não é compatível com o `struct` atual. Nenhum campo ausente foi inventado.
4. As rotinas de busca, inserção, atualização e ordenação não fazem entrada/saída pelo terminal. O menu coordena interface e processamento.
5. As listagens por ordenação agora operam em cópias; a ordenação da tela não altera a ordem por ID usada pela busca binária.
6. O programa valida conversões de entrada, IDs duplicados, contagem/formato do arquivo e estado da gravação. EOF no menu encerra após tentar salvar.
7. Foi incluído um arquivo de dados inicial válido com zero registros, para que o programa possa iniciar sem fabricar valores para o arquivo legado.

## 5. Verificações realizadas

- Compilação local com `g++ -std=c++11 -Wall -Wextra -pedantic`; sem mensagens de erro ou avisos.
- Execução manual em diretório temporário: cadastro de três clientes; listagem por Insertion, Selection e Quick Sort; busca por ID; alteração de ID; salvamento; reinício e recarga dos registros.
- Entrada não numérica no menu não travou o programa.
- Arquivo malformado foi recusado, e seu conteúdo permaneceu intacto.
- Entrada encerrada (EOF) foi tratada como saída, com tentativa de salvamento.

## 6. Limites e pendências antes de submissão

- Integrantes: Jhônata de Oliveira Marques e Henrique César Carvalho Aguiar.
- O arquivo legado `dadosClientes` contém nomes e endereços fictícios; ele foi preservado e não é carregado pelo programa.
- O enunciado define PDF como formato do relatório final. Este DOCX é a cópia editável para revisão e deve ser exportado em PDF antes da submissão.
- A demonstração em seminário e a entrevista individual dependem da equipe e não podem ser atestadas por inspeção do código.
- A robustez foi verificada nos fluxos listados, mas não se afirma cobertura exaustiva para qualquer arquivo ou entrada possível.
- O programa usa arquivo texto próprio, não CSV; isso é permitido pelo requisito.

## 7. Referência do enunciado

Universidade Federal de Lavras, Departamento de Computação Aplicada. *Descrição do Projeto Prático 2026/2*, Introdução aos Algoritmos (GAC124), última atualização em agosto de 2026.
