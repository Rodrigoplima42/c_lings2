"""Colore os exemplos de código da teoria, como um editor faria."""

import re

from terminal import amarelo, ciano, magenta, verde

# A ordem importa: dentro de um texto ou de um comentário, nada mais é colorido.
PARTES = re.compile(
    r"""
    (?P<comentario>//.*|/\*.*?\*/)
    |(?P<texto>"(?:\\.|[^"\\])*"|'(?:\\.|[^'\\])*'|(?<=\#include\ )<[^>]+>)
    |(?P<palavra>\#[ ]*\w+
        |\b(?:break|case|const|continue|default|do|else|enum|extern|false|for|goto|if|inline|return
        |sizeof|static|struct|switch|true|typedef|union|while)\b)
    |(?P<tipo>\b(?:bool|char|double|float|int|long|short|signed|unsigned|void|va_list|\w+_t|[A-Z]\w*)\b)
    |(?P<numero>\b\d\w*(?:\.\d+)?)
    """,
    re.VERBOSE,
)
CORES = {"comentario": verde, "texto": amarelo, "palavra": magenta, "tipo": ciano, "numero": amarelo}


def colorir(codigo):
    return PARTES.sub(lambda parte: CORES[parte.lastgroup](parte[0]), codigo)
