# Sistema de Gerenciamento de Clientes

Projeto prático da disciplina Introdução aos Algoritmos (IALG - GAC124), UFLA.

## Funcionalidades

- Cadastrar, listar, buscar por ID e alterar clientes.
- Salvar e carregar os registros em arquivo texto.
- Manter os registros em vetor dinamicamente alocado.
- Buscar ID por busca binária recursiva; o vetor permanece ordenado por ID.
- Listar cópias dos registros por nome (Insertion Sort), ano de nascimento (Selection Sort) ou limite de crédito (Quick Sort).

## Campos do registro

`id` (int), `nome` (string), `ano` (int), `situacao_cadastral` (char), `endereco` (string) e `limite_de_credito` (float).

## Compilação e execução

No terminal, na pasta do projeto:

```sh
g++ -std=c++11 -Wall -Wextra -pedantic projetoPratico.cpp -o projetoPratico
./projetoPratico
```

O programa cria `dados_dos_clientes.txt` quando os registros são salvos pela primeira vez. Não apague esse arquivo se quiser manter os dados cadastrados.

## Formato do arquivo de dados

Cada cliente ocupa seis linhas, nesta ordem: ID, nome, ano de nascimento, situação cadastral, endereço e limite de crédito. A última linha contém a quantidade de clientes. O arquivo incluído contém apenas `0`, ou seja, começa sem registros.

`dadosClientes` preserva o arquivo antigo. Ele não é carregado pelo programa porque não contém situação cadastral, limite de crédito nem a quantidade de registros no formato esperado. Os nomes e endereços desse arquivo são dados fictícios.

## Relatório técnico

`relatorio_final_IALG.docx` relaciona os requisitos da versão 2026/2 aos trechos do código e registra as verificações realizadas. O enunciado pede PDF para a submissão final; este DOCX é a versão editável para revisão.

## Integrantes

Jhônata de Oliveira Marques e Henrique César Carvalho Aguiar.
