PROJETO PRATICO - SISTEMA DE GERENCIAMENTO DE CLIENTES
Disciplina: Introducao aos Algoritmos (IALG - GAC124), UFLA

INTEGRANTES DO GRUPO
1. Jhônata de Oliveira Marques
2. Henrique César Carvalho Aguiar

COMPILACAO
g++ -std=c++11 -Wall -Wextra -pedantic projetoPratico.cpp -o projetoPratico

EXECUCAO
Linux/macOS: ./projetoPratico
Windows (MinGW): projetoPratico.exe

DADOS
O programa le e grava os registros no arquivo texto dados_dos_clientes.txt.
Cada cliente ocupa seis linhas: ID, nome, ano de nascimento, situacao cadastral,
endereco e limite de credito. A ultima linha informa a quantidade de clientes.
O arquivo inicial contem 0 registros. Ao escolher a opcao 0, o programa salva
os dados e encerra.

O arquivo legado dadosClientes nao e usado pelo programa. Seus nomes e
enderecos sao dados ficticios.

FUNCOES
Cadastro, listagem, busca por ID, alteracao, salvamento e listagens ordenadas
por nome (Insertion Sort), ano (Selection Sort) e limite de credito (Quick Sort).
A busca por ID e binaria e recursiva. O vetor de clientes usa alocacao dinamica.

RELATORIO
relatorio_final_IALG.docx contem a matriz de requisitos e os trechos de codigo.
O enunciado pede PDF para a submissao final; este DOCX e a versao editavel
para revisao.
