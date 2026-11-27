# Calculadora de Matrizes

Projeto acadêmico desenvolvido em linguagem C para cadastrar duas ou mais matrizes e realizar operações matemáticas sequenciais.

## Objetivo

Construir uma aplicação interativa de terminal que permita cadastrar matrizes, validar dimensões e executar adição, subtração, multiplicação e divisão matricial.

## Funcionalidades

- Cadastro de 2 a 10 matrizes.
- Definição individual da quantidade de linhas e colunas.
- Leitura de cada elemento, aceitando números inteiros e decimais.
- Exibição das matrizes cadastradas.
- Adição e subtração sequenciais, da esquerda para a direita.
- Multiplicação sequencial, da esquerda para a direita.
- Divisão matricial definida como `A x B^-1 x C^-1 x ...`.
- Cálculo da inversa pelo método de Gauss-Jordan com pivoteamento parcial.
- Verificação de dimensões incompatíveis, matrizes não quadradas e matrizes singulares.
- Validação de entradas e liberação da memória alocada.

## Requisitos

- Compilador C, como GCC.
- Terminal ou prompt de comando.

O programa utiliza somente a biblioteca padrão do C e a biblioteca matemática (`math.h`).

## Organização do projeto

```text
calculadora-de-matrizes/
├── include/
│   ├── matriz.h
│   ├── operacoes.h
│   └── utilidades.h
├── src/
│   ├── main.c
│   ├── matriz.c
│   ├── operacoes.c
│   └── utilidades.c
├── README.md
├── Makefile
└── .gitignore
```

## Compilação

Na pasta raiz do projeto, execute:

```bash
gcc -Wall -Wextra -std=c11 -Iinclude src/*.c -o calculadora -lm
```

## Execução

Linux/macOS:

```bash
./calculadora
```

Windows (Prompt de Comando):

```bash
calculadora.exe
```

No Windows, caso esteja usando GCC/MinGW, compile com:

```bash
gcc -Wall -Wextra -std=c11 -Iinclude src/*.c -o calculadora.exe -lm
```

## Funções implementadas

### `main.c`

- `main()`: coordena o cadastro, o menu, a execução das operações e a finalização.
- `exibir_menu()`: apresenta as opções disponíveis.
- `exibir_matrizes()`: mostra todas as matrizes cadastradas.
- `executar_operacao()`: aplica a operação escolhida sequencialmente às matrizes.

### `matriz.c`

- `matriz_criar()`: aloca uma matriz dinamicamente.
- `matriz_clonar()`: cria uma cópia de uma matriz.
- `matriz_liberar()`: libera a memória de uma matriz.
- `matriz_ler()`: solicita os elementos ao usuário.
- `matriz_exibir()`: apresenta os elementos em formato de linhas e colunas.

### `operacoes.c`

- `matriz_somar()`: soma duas matrizes de mesmas dimensões.
- `matriz_subtrair()`: subtrai duas matrizes de mesmas dimensões.
- `matriz_multiplicar()`: multiplica matrizes com dimensões compatíveis.
- `matriz_inverter()`: calcula a inversa de uma matriz quadrada pelo método de Gauss-Jordan.

### `utilidades.c`

- `ler_inteiro()`: lê e valida valores inteiros dentro de um intervalo.
- `ler_decimal()`: lê e valida valores numéricos.
- `limpar_tela_logica()`: adiciona uma separação visual no terminal.
- `exibir_cabecalho()`: imprime títulos padronizados.

## Regras matemáticas

- **Adição e subtração:** todas as matrizes precisam ter o mesmo número de linhas e colunas.
- **Multiplicação:** o número de colunas da matriz à esquerda deve ser igual ao número de linhas da matriz à direita.
- **Divisão:** para esta atividade, `A / B` é calculada como `A x B^-1`. A matriz divisora deve ser quadrada, inversível e compatível com o resultado acumulado.
- Com três ou mais matrizes, as operações são executadas da esquerda para a direita.

O programa limita o cadastro a 10 matrizes, com até 10 linhas e 10 colunas por matriz, para manter o uso de memória previsível.

## Exemplo de utilização

Considere duas matrizes:

```text
A = | 1  2 |
    | 3  4 |

B = | 5  6 |
    | 7  8 |
```

Na opção de adição, o resultado será:

```text
| 6   8  |
| 10  12 |
```

Na opção de multiplicação, o resultado será:

```text
| 19  22 |
| 43  50 |
```

A divisão só poderá ser executada se a matriz divisora for quadrada e possuir inversa. O programa informa quando as condições matemáticas não forem atendidas.

## Observações

- Os resultados são apresentados com três casas decimais.
- Use ponto como separador decimal (exemplo: `2.5`).
- Entradas inválidas são solicitadas novamente.
- A memória dinâmica é liberada ao encerrar o programa.

## Autor
### Pedro Luiz 
Projeto desenvolvido para fins acadêmicos. O código é livre para quem quiser usar
