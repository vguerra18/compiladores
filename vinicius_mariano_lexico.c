#include <stdio.h>
#include <stdlib.h>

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

typedef struct elementoToken {
    Token token;
    struct elementoToken* proximo;
} elementoToken;

elementoToken* lista_tokens = NULL;
Automato** automatos = NULL;
int num_automatos = 0;

int executar_automato(Automato* automato, const char* lexema);

int e_letra(char c) {
    return (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z');
}

int e_digito(char c) {
    return c >= '0' && c <= '9';
}

int tamanho_string(const char* str) {
    int tamanho = 0;
    while (str[tamanho] != '\0') tamanho++;
    return tamanho;
}

char* copia_string(const char* str) {
    int tamanho = tamanho_string(str);
    char* copia = malloc(tamanho + 1);
    for (int i = 0; i <= tamanho; i++) copia[i] = str[i];
    return copia;
}

int strings_iguais(const char* str1, const char* str2) {
    while (*str1 && *str2 && *str1 == *str2) {
        str1++;
        str2++;
    }
    return *str1 == *str2;
}

void adicionar_token(const char* lexema, int linha, int coluna, const char* tipo_token) {
    if (lexema[0] == '\0') {
        return;
    }
    elementoToken* novo_no = malloc(sizeof(elementoToken));
    novo_no->token.lexema = copia_string(lexema);
    novo_no->token.linha = linha;
    novo_no->token.coluna = coluna;
    novo_no->token.tipo_token = copia_string(tipo_token);
    novo_no->proximo = NULL;

    if (lista_tokens == NULL) {
        lista_tokens = novo_no;
    } else {
        elementoToken* atual = lista_tokens;
        while (atual->proximo != NULL) {
            atual = atual->proximo;
        }
        atual->proximo = novo_no;
    }
}

char ler_proximo_caractere(FILE* arquivo) {
    return fgetc(arquivo);
}

void construir_lexema(char* lexema, int* pos, char caractere) {
    lexema[(*pos)++] = caractere;
    lexema[*pos] = '\0';
}

void classificar_lexema(char* lexema, int linha, int coluna_inicio) {
    if (lexema[0] == '\0') {
        return;
    }
    for (int i = 0; i < num_automatos; i++) {
        if (executar_automato(automatos[i], lexema)) {
            adicionar_token(lexema, linha, coluna_inicio, automatos[i]->tipo);
            return;
        }
    }
    printf("Erro léxico: '%s' na linha %d, coluna %d\n", lexema, linha, coluna_inicio);
}

int lexema_validado(const char* lexema) {
    for (int i = 0; i < num_automatos; i++) {
        if (executar_automato(automatos[i], lexema)) {
            return 1;
        }
    }
    return 0;
}

Automato* criar_automato(const char* arquivo, const char* tipo) {
    FILE* arquivo_aberto = fopen(arquivo, "r");
    if (!arquivo_aberto) {
        fprintf(stderr, "Erro ao abrir arquivo: %s\n", arquivo);
        return NULL;
    }

    Automato* automato = malloc(sizeof(Automato));
    if (!automato) {
        perror("Erro de alocação de memória");
        fclose(arquivo_aberto);
        return NULL;
    }

    automato->tipo = copia_string(tipo);
    automato->estados = NULL;
    automato->total_estados = 0;

    char linha[512];
    while (fgets(linha, sizeof(linha), arquivo_aberto)) {
        int comprimento = tamanho_string(linha);
        if (comprimento > 0 && linha[comprimento - 1] == '\n') linha[comprimento - 1] = '\0';

        // Ignora linhas em branco e comentários
        if (comprimento == 0 || linha[0] == '#') {
            continue;
        }

        char partes[3][256];
        int indice_parte = 0, indice_char = 0;
        for (int i = 0; linha[i] != '\0'; i++) {
            if (linha[i] == ',') {
                partes[indice_parte][indice_char] = '\0';
                indice_parte++;
                indice_char = 0;
            } else {
                partes[indice_parte][indice_char++] = linha[i];
            }
        }
        partes[indice_parte][indice_char] = '\0';

        int estado_origem = atoi(partes[0] + 1);
        char simbolo = partes[1][0];
        int estado_destino = atoi(partes[2] + 1);
        int final = (partes[2][tamanho_string(partes[2]) - 1] == '*');

        if (estado_origem >= automato->total_estados || estado_destino >= automato->total_estados) {
            int novo_tamanho = (estado_destino + 1 > estado_origem + 1) ? estado_destino + 1 : estado_origem + 1;
            automato->estados = realloc(automato->estados, novo_tamanho * sizeof(Estado));
            if (!automato->estados) {
                perror("Erro de realocação de memória");
                fclose(arquivo_aberto);
                free(automato->tipo);
                free(automato);
                return NULL;
            }
            for (int i = automato->total_estados; i < novo_tamanho; i++) {
                automato->estados[i].transicoes = NULL;
                automato->estados[i].final = 0;
            }
            automato->total_estados = novo_tamanho;
        }

        Transicao* nova_transicao = malloc(sizeof(Transicao));
        if (!nova_transicao) {
            perror("Erro de alocação de memória");
            fclose(arquivo_aberto);
            for (int i = 0; i < automato->total_estados; i++) {
                Transicao* t = automato->estados[i].transicoes;
                while (t) {
                    Transicao* temp = t;
                    t = t->proxima;
                    free(temp);
                }
            }
            free(automato->estados);
            free(automato->tipo);
            free(automato);
            return NULL;
        }

        nova_transicao->simbolo = simbolo;
        nova_transicao->estado_destino = estado_destino;
        nova_transicao->proxima = automato->estados[estado_origem].transicoes;
        automato->estados[estado_origem].transicoes = nova_transicao;

        if (final) {
            automato->estados[estado_destino].final = 1;
        }
    }

    fclose(arquivo_aberto);
    return automato;
}

void carrega_automatos() {
    const char* reservadas[] = {
        "auto", "break", "case", "char", "const",
        "continue", "default", "do", "double", "else",
        "enum", "extern", "float", "for", "goto",
        "if", "int", "long", "register", "return",
        "short", "signed", "sizeof", "static", "struct",
        "switch", "typedef", "union", "unsigned", "void",
        "volatile", "while"
    };

    for (int i = 0; i < 32; i++) {
        char nome_arquivo[256];
        snprintf(nome_arquivo, sizeof(nome_arquivo), "./automatos/reservadas/%s.txt", reservadas[i]);
        Automato* a = criar_automato(nome_arquivo, "palavra_reservada");
        if (a) {
            automatos = realloc(automatos, (num_automatos + 1) * sizeof(Automato*));
            automatos[num_automatos++] = a;
        }
    }

    automatos = realloc(automatos, (num_automatos + 6) * sizeof(Automato*));
    automatos[num_automatos++] = criar_automato("./automatos/numeros/numeros.txt", "numero");
    automatos[num_automatos++] = criar_automato("./automatos/strings/strings.txt", "string");
    automatos[num_automatos++] = criar_automato("./automatos/identificador/identificador.txt", "identificador");
    automatos[num_automatos++] = criar_automato("./automatos/operadores/operadores.txt", "operador");
    automatos[num_automatos++] = criar_automato("./pre_processador/preprocessador.txt", "pre_processador");
    automatos[num_automatos++] = criar_automato("./automatos/caractere/caracteres.txt", "caractere");
}

int executar_automato(Automato* automato, const char* lexema) {
    int estado_atual = 0;
    int escape = 0;

    for (int i = 0; lexema[i] != '\0'; i++) {
        char simbolo = lexema[i];
        Transicao* transicao = automato->estados[estado_atual].transicoes;
        int encontrado = 0;

        if (escape) {
            simbolo = lexema[i];
            escape = 0;
        } else if (simbolo == '\\') {
            escape = 1;
            continue;
        }

        while (transicao) {
            if (transicao->simbolo == '*' && simbolo != '"') {
                estado_atual = transicao->estado_destino;
                encontrado = 1;
                break;
            } else if (transicao->simbolo == simbolo) {
                estado_atual = transicao->estado_destino;
                encontrado = 1;
                break;
            }
            transicao = transicao->proxima;
        }

        if (!encontrado && !escape) {
            return 0;
        }
    }
    return automato->estados[estado_atual].final;
}



void analisar_codigo(FILE* arquivo) {
    int linha = 1, coluna = 1, coluna_inicio = 1;
    char lexema[256];
    int pos = 0;
    char c;

    while ((c = ler_proximo_caractere(arquivo)) != EOF) {
        if (c == ' ' || c == '\t') { coluna++; continue; }
        if (c == '\n') { linha++; coluna = 1; continue; }

        coluna_inicio = coluna;
        pos = 0;
        construir_lexema(lexema, &pos, c);

        if (e_letra(c) || e_digito(c)) {
            while ((c = ler_proximo_caractere(arquivo)) != EOF && (e_letra(c) || e_digito(c))) {
                coluna++;
                construir_lexema(lexema, &pos, c);
            }
            ungetc(c, arquivo);
        }

        classificar_lexema(lexema, linha, coluna_inicio);
        coluna++;
    }
}

void liberar_automato(Automato* automato) {
    if (!automato) return;
    for (int i = 0; i < automato->total_estados; i++) {
        Transicao* t = automato->estados[i].transicoes;
        while (t) {
            Transicao* temp = t;
            t = t->proxima;
            free(temp);
        }
    }
    free(automato->estados);
    free(automato->tipo);
    free(automato);
}

void liberar_lista_tokens() {
    elementoToken* atual = lista_tokens;
    while (atual != NULL) {
        elementoToken* proximo = atual->proximo;
        free(atual->token.lexema);
        free(atual->token.tipo_token);
        free(atual);
        atual = proximo;
    }
    lista_tokens = NULL;
}

void imprimir_lista_tokens() {
    elementoToken* atual = lista_tokens;
    int numero_token = 0;
    while (atual != NULL) {
        printf("TOKEN:%-5d -> LEXEMA: %-20s TIPO: %-15s LINHA: %d COLUNA: %d\n",
               numero_token++, atual->token.lexema, atual->token.tipo_token,
               atual->token.linha, atual->token.coluna);
        atual = atual->proximo;
    }
}

void liberar_tudo() {
    for (int i = 0; i < num_automatos; i++) {
        liberar_automato(automatos[i]);
    }
    free(automatos);
}

int main() {
    carrega_automatos();
    FILE* arquivo = fopen("entrada.c", "r");
    if (!arquivo) {
        fprintf(stderr, "Erro ao abrir arquivo\n");
        return 1;
    }
    analisar_codigo(arquivo);
    fclose(arquivo);
    imprimir_lista_tokens();
    liberar_lista_tokens();
    liberar_tudo();
    return 0;
}