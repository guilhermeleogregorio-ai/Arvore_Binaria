# Autor: Guilherme Leonardo Gregorio SC3054497

# Árvore Binária

Trabalho Prático 05 de Estrutura de Dados.

## Sobre o projeto

Este programa em C implementa um Tipo Abstrato de Dados (TAD) de **Árvore Binária (`t_binary_tree`)** dinâmica construída a partir de uma expressão textual aninhada em parênteses.

Por meio de um interpretador interativo de comandos, é possível validar e montar a estrutura em memória, realizar os principais percursos recursivos (pré-ordem, in-ordem e pós-ordem), consultar a altura de qualquer nó e visualizar a hierarquia da árvore no terminal.

## Comandos aceitos

* `create <expressao>` — Cria a árvore a partir de parênteses, por exemplo `create (A,(B,(),()),(C,(F,(),()),()))`. Imprime `invalid` caso a expressão esteja mal formada.
* `pre` — Exibe o percurso em pré-ordem.
* `in` — Exibe o percurso em in-ordem.
* `post` — Exibe o percurso em pós-ordem.
* `height <no>` — Exibe a altura do nó informado (folhas possuem altura `0`).
* `print` — Imprime a árvore deitada no terminal, com a raiz à esquerda.
* `exit` — Encerra o programa e libera a memória alocada.

## Como testar

Para compilar e executar no **Linux/macOS**, abra um terminal na pasta do projeto e execute:

```bash
make
./arvore
```

No **Windows**, usando MinGW:

```powershell
mingw32-make
.\arvore.exe
```

Para remover os arquivos compilados:

```bash
make clean
```
