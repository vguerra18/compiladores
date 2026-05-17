# Analisador Léxico - Compilador

Um analisador léxico (lexer) implementado em C que utiliza autômatos finitos determinísticos (AFD) para reconhecer tokens de código C.

## 📋 Descrição

Este projeto implementa um analisador léxico completo que:
- Reconhece **palavras reservadas** (int, if, else, return, etc.)
- Identifica **identificadores** (nomes de variáveis e funções)
- Reconhece **números** (inteiros, decimais, binários, octais, hexadecimais)
- Detecta **operadores** (+, -, *, /, =, ==, !=, etc.)
- Processa **strings** com caracteres de escape
- Identifica **caracteres especiais** (parênteses, chaves, colchetes, etc.)
- Processa **diretivas de pré-processamento** (#include, #define, etc.)

## 🏗️ Estrutura do Projeto

```
.
├── vinicius_mariano_lexico.c       # Código principal do lexer
├── entrada.c                        # Arquivo de entrada para teste
├── makefile                         # Script de compilação
├── README.md                        # Este arquivo
│
├── reservadas/                      # Autômatos para palavras-chave
│   ├── int.txt, if.txt, else.txt, etc.
│   └── (32 palavras reservadas da linguagem C)
│
├── identificador/                   # Autômato para identificadores
│   └── identificador.txt
│
├── numeros/                         # Autômato para números
│   └── numeros.txt
│
├── operadores/                      # Autômato para operadores
│   └── operadores.txt
│
├── strings/                         # Autômato para strings
│   └── strings.txt
│
├── caractere/                       # Autômato para caracteres individuais
│   └── caracteres.txt
│
├── pre_processador/                 # Autômato para diretivas
│   └── preprocessador.txt
│
├── output/                          # Diretório para outputs (se necessário)
│
└── .vscode/                         # Configurações VS Code
```

## 🛠️ Compilação

### Usando make:

```bash
# Compilar o projeto
make

# Compilar e executar
make run

# Limpar arquivos compilados
make clean

# Limpar, recompilar e executar
make rerun
```

### Manualmente:

```bash
gcc -Wall -Wextra -std=c99 -g -c vinicius_mariano_lexico.c -o vinicius_mariano_lexico.o
gcc -Wall -Wextra -std=c99 -g -o vinicius_mariano_lexico vinicius_mariano_lexico.o
```

## 🚀 Execução

```bash
./vinicius_mariano_lexico
```

O programa lerá o arquivo `entrada.c` e exibirá todos os tokens reconhecidos com suas informações:

```
TOKEN:0     -> LEXEMA: int                  TIPO: palavra_reservada LINHA: 1 COLUNA: 1
TOKEN:1     -> LEXEMA: main                 TIPO: identificador     LINHA: 1 COLUNA: 5
TOKEN:2     -> LEXEMA: (                    TIPO: operador          LINHA: 1 COLUNA: 9
...
```

## 🔧 Como Funciona

### Autômatos Finitos Determinísticos

O projeto utiliza AFDs para reconhecer diferentes tipos de tokens. Cada autômato é definido em um arquivo de texto com o seguinte formato:

```
->s0,a,s1*
s1,b,s2*
s2,c,s3*
```

Onde:
- `->s0` indica o estado inicial
- `s0,a,s1*` significa: do estado 0, com símbolo 'a', ir para estado 1 (que é final, marcado com `*`)
- `*` indica que o estado é final (aceita o token)

### Estrutura de Dados

```c
typedef struct Transicao {
    char simbolo;
    int estado_destino;
    struct Transicao* proxima;
} Transicao;

typedef struct Estado {
    int final;
    Transicao* transicoes;
} Estado;

typedef struct Automato {
    char* tipo;
    Estado* estados;
    int total_estados;
} Automato;

typedef struct Token {
    char* lexema;
    int linha;
    int coluna;
    char* tipo_token;
} Token;
```

## 📝 Exemplo de Uso

### Arquivo de entrada (`entrada.c`):

```c
int main() {
    int a = 10;
    int b = 5;
    int soma = a + b;

    if (soma > 10) {
        soma = soma - 1;
    } else {
        soma = soma + 1;
    }

    return soma;
}
```

### Saída esperada (fragmento):

```
TOKEN:0     -> LEXEMA: int                  TIPO: palavra_reservada LINHA: 1 COLUNA: 1
TOKEN:1     -> LEXEMA: main                 TIPO: identificador     LINHA: 1 COLUNA: 5
TOKEN:2     -> LEXEMA: (                    TIPO: operador          LINHA: 1 COLUNA: 9
TOKEN:3     -> LEXEMA: )                    TIPO: operador          LINHA: 1 COLUNA: 10
TOKEN:4     -> LEXEMA: {                    TIPO: operador          LINHA: 1 COLUNA: 12
TOKEN:5     -> LEXEMA: int                  TIPO: palavra_reservada LINHA: 2 COLUNA: 5
TOKEN:6     -> LEXEMA: a                    TIPO: identificador     LINHA: 2 COLUNA: 9
TOKEN:7     -> LEXEMA: =                    TIPO: operador          LINHA: 2 COLUNA: 11
TOKEN:8     -> LEXEMA: 10                   TIPO: numero            LINHA: 2 COLUNA: 13
...
```

## 🐛 Correções Realizadas

Este projeto passou por correções importantes:

1. **Remoção de função duplicada** - `adicionar_token()` estava duplicada
2. **Limpeza de espaços em branco** - Removidos espaços ao final das linhas dos arquivos de autômatos
3. **Validação de comentários** - Adicionada verificação para pular linhas que começam com `#`
4. **Filtro de lexemas vazios** - Lexemas vazios agora são ignorados
5. **Marcação correta de estados finais** - Autômatos agora marcam corretamente estados como finais
6. **Reorganização de autômatos** - Separação clara entre operadores e caracteres

## ✨ Tipos de Tokens Reconhecidos

| Tipo | Exemplos |
|------|----------|
| **palavra_reservada** | int, float, char, if, else, while, for, return, etc. |
| **identificador** | main, soma, a, variável_nome, _underscore, etc. |
| **numero** | 10, 5, 3.14, 0b1010, 0777, 0xFF, -42, +5 |
| **operador** | +, -, *, /, %, =, ==, !=, <, >, <=, >=, &&, \|\|, etc. |
| **string** | "hello", "world", "escape\\n" |
| **caractere** | 'a', '0', '\n', '\t' |
| **pre_processador** | #include, #define, #pragma |

## 📚 Referência Técnica

### Funções Principais

- **`main()`** - Ponto de entrada, carrega autômatos e processa arquivo
- **`carrega_automatos()`** - Carrega todos os autômatos dos arquivos
- **`criar_automato()`** - Cria um autômato a partir de um arquivo de definição
- **`executar_automato()`** - Executa um autômato em um lexema para verificar aceitação
- **`analisar_codigo()`** - Analisa o arquivo de entrada e extrai tokens
- **`classificar_lexema()`** - Classifica um lexema testando-o em todos os autômatos
- **`adicionar_token()`** - Adiciona um token reconhecido à lista de tokens
- **`imprimir_lista_tokens()`** - Exibe todos os tokens na saída padrão

### Funções Auxiliares

- **`tamanho_string()`** - Calcula tamanho de uma string
- **`copia_string()`** - Realiza cópia profunda de string
- **`strings_iguais()`** - Compara duas strings
- **`e_letra()`** - Verifica se caractere é letra (a-z, A-Z)
- **`e_digito()`** - Verifica se caractere é dígito (0-9)
- **`ler_proximo_caractere()`** - Lê próximo caractere do arquivo
- **`construir_lexema()`** - Constrói um lexema caractere por caractere

## 🔍 Debugging

Para compilar com símbolos de debug e sem otimizações:

```bash
gcc -Wall -Wextra -std=c99 -g -o vinicius_mariano_lexico vinicius_mariano_lexico.c
```

Para usar com GDB:

```bash
gdb ./vinicius_mariano_lexico
```

## 📊 Performance

- **Complexidade Temporal**: O(n * m) onde n é o tamanho do arquivo e m é o número de autômatos
- **Complexidade Espacial**: O(s + t) onde s é o número de estados e t é o número de transições

## 📄 Licença

Este é um projeto acadêmico de compiladores.

## ✍️ Autor

Trabalho realizado por Vinicius Mariano para a disciplina de Compiladores.

---

**Última atualização**: 2026-05-16  
**Status**: ✅ Funcional e testado
