#pragma once

// A verificação usada pelos exercícios:
//
//   igual(soma(2, 3), 5);
//
// O primeiro valor que não for o esperado encerra o programa.

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Escolhe a função pelo tipo do valor. Um inteiro de qualquer tamanho cai no default.
#define igual(obtido, esperado)      \
    _Generic((obtido),               \
        char *: teste_texto,         \
        const char *: teste_texto,   \
        float: teste_real,           \
        double: teste_real,          \
        char: teste_letra,           \
        bool: teste_bool,            \
        void *: teste_ponteiro,      \
        default: teste_inteiro)(#obtido, obtido, esperado)

static inline void teste_mostrar(bool passou, const char *descricao, const char *esperado, const char *obtido) {
    if (passou) {
        printf("✓ %s\n", descricao);
        return;
    }
    printf("✗ %s\n    esperado: %s\n    obtido:   %s\n", descricao, esperado, obtido);
    fflush(stdout);
    _Exit(1);
}

static inline void teste_inteiro(const char *descricao, long long obtido, long long esperado) {
    char a[32], b[32];
    snprintf(a, sizeof a, "%lld", esperado);
    snprintf(b, sizeof b, "%lld", obtido);
    teste_mostrar(obtido == esperado, descricao, a, b);
}

static inline void teste_real(const char *descricao, double obtido, double esperado) {
    char a[64], b[64];
    snprintf(a, sizeof a, "%.10g", esperado);
    snprintf(b, sizeof b, "%.10g", obtido);
    double diferenca = obtido - esperado;
    teste_mostrar(diferenca < 1e-6 && diferenca > -1e-6, descricao, a, b);
}

static inline void teste_letra(const char *descricao, char obtido, char esperado) {
    char a[16], b[16];
    snprintf(a, sizeof a, esperado ? "'%c'" : "'\\0'", esperado);
    snprintf(b, sizeof b, obtido ? "'%c'" : "'\\0'", obtido);
    teste_mostrar(obtido == esperado, descricao, a, b);
}

static inline void teste_bool(const char *descricao, bool obtido, bool esperado) {
    teste_mostrar(obtido == esperado, descricao, esperado ? "true" : "false", obtido ? "true" : "false");
}

static inline void teste_texto(const char *descricao, const char *obtido, const char *esperado) {
    char a[512], b[512];
    snprintf(a, sizeof a, esperado ? "\"%s\"" : "NULL", esperado);
    snprintf(b, sizeof b, obtido ? "\"%s\"" : "NULL", obtido);
    bool iguais = obtido && esperado ? strcmp(obtido, esperado) == 0 : obtido == esperado;
    teste_mostrar(iguais, descricao, a, b);
}

static inline void teste_ponteiro(const char *descricao, const void *obtido, const void *esperado) {
    const char *a = esperado ? "um endereço específico" : "NULL";
    const char *b = obtido ? "outro endereço" : "NULL";
    teste_mostrar(obtido == esperado, descricao, a, b);
}
