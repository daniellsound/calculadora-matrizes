# Calculadora de Matrizes em C

Avaliação de Desenvolvimento de Algoritmos e Programação em C - Questão 01

Autor: SEU NOME AQUI


## Objetivo

Programa em linguagem C que permite cadastrar duas ou mais matrizes e fazer operações matemáticas entre elas: adição, subtração, multiplicação e divisão matricial. O resultado é mostrado em linhas e colunas, e o programa avisa quando a operação não pode ser feita.


## Funcionalidades

- Cadastro de 2 a 10 matrizes, informando para cada uma as linhas, as colunas e cada elemento individualmente.
- Cada matriz pode ter no máximo 10 linhas e 10 colunas.
- Menu interativo com as opções:
  1 - Adição
  2 - Subtração
  3 - Multiplicação
  4 - Divisão matricial
  5 - Cadastrar novas matrizes
  0 - Sair
- As operações usam as matrizes na ordem em que foram cadastradas. Com três ou mais matrizes, o cálculo vai da esquerda para a direita: (M1 op M2) op M3 ...
- A matriz resultante é mostrada alinhada, com duas casas decimais.
- Depois de cada operação o menu volta, então dá para fazer quantas operações quiser ou encerrar.


## Regras matemáticas

- Adição e subtração: as matrizes precisam ter as mesmas dimensões.
- Multiplicação: o número de colunas da primeira precisa ser igual ao número de linhas da segunda, em cada etapa.
- Divisão: A / B = A x (inversa de B). A matriz B precisa ser quadrada, ter inversa e dimensões compatíveis com A. A inversa é calculada pelo método de Gauss-Jordan.
- Se a matriz divisora for singular (sem inversa), o programa avisa e não gera resultado.


## Validações

- Quantidade de matrizes, linhas, colunas e opção do menu são conferidas e pedidas de novo se estiverem fora do limite.
- Se o usuário digitar letra no lugar de número, o programa mostra uma mensagem e pede de novo, sem travar.
- Operações impossíveis (dimensões incompatíveis ou matriz singular) mostram uma mensagem de erro com o motivo.


## Como compilar e executar

É preciso ter o compilador gcc instalado.

Compilar:

```
gcc main.c -o calculadora
```

Executar:

```
./calculadora
```

No Windows, use calculadora.exe. Também dá para abrir o main.c no Code::Blocks ou em um compilador online (como o OnlineGDB) e rodar direto.


## Funções implementadas

- limparBuffer: descarta o que sobrou no teclado quando o usuário digita algo inválido.
- ehZero: verifica se um número é praticamente zero.
- lerInteiro: lê um inteiro dentro de um intervalo, repetindo até ser válido.
- lerMatriz: lê os elementos de uma matriz, um por um.
- cadastrarMatrizes: pergunta a quantidade de matrizes e cadastra cada uma.
- exibirMatriz: mostra uma matriz organizada em linhas e colunas.
- exibirMatrizesCadastradas: mostra todas as matrizes cadastradas.
- exibirMenu: mostra o menu de opções.
- copiarMatriz: copia o conteúdo de uma matriz para outra.
- somar: adição de duas matrizes, conferindo as dimensões.
- subtrair: subtração de duas matrizes, conferindo as dimensões.
- multiplicar: multiplicação de duas matrizes, conferindo colunas e linhas.
- inverter: calcula a inversa de uma matriz quadrada (Gauss-Jordan).
- dividir: faz A x (inversa de B), conferindo se B é quadrada, compatível e inversível.
- executarOperacao: aplica a operação escolhida em todas as matrizes, em sequência.
- main: coordena o fluxo do programa (cadastro, menu e repetição).

As operações devolvem 1 quando dão certo e 0 quando não foi possível executar.


## Exemplos de utilização

Exemplo 1: multiplicação de uma matriz 2x3 por uma 3x2

Entradas: matriz 1 = [1 2 3; 4 5 6], matriz 2 = [7 8; 9 10; 11 12], opção 3.

```
Resultado (2x2):
    58.00     64.00
   139.00    154.00
```

Exemplo 2: divisão por uma matriz singular

Entradas: matriz 1 = [1 2; 3 4], matriz 2 = [1 2; 2 4], opção 4.

```
Erro: a matriz divisora e singular (nao tem inversa).
A operacao falhou na etapa com a matriz 2.
```

A matriz 2 é singular porque a segunda linha é o dobro da primeira (determinante zero).

Exemplo 3: adição com dimensões diferentes

Entradas: matriz 1 com 2 linhas e 2 colunas, matriz 2 com 2 linhas e 3 colunas, opção 1.

```
Erro: adicao exige matrizes com as mesmas dimensoes (2x2 e 2x3).
A operacao falhou na etapa com a matriz 2.
```

Exemplo 4: divisão válida

Entradas: matriz 1 = [1 2; 3 4], matriz 2 = [2 0; 0 2], opção 4.

```
Resultado (2x2):
     0.50      1.00
     1.50      2.00
```
