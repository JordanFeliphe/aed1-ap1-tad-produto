# TAD Produto — Atividade Prática 1

Disciplina: Algoritmos e Estruturas de Dados I — IFMA / Sistemas de Informação
Professor: Josenildo Silva

## Estrutura do projeto

```
tad_produto/
├── README.md              Este arquivo
├── Makefile               Compilacao automatizada
├── parte1_tad/            Parte 1: implementacao do TAD
│   ├── produto.h          Interface (tipo opaco + assinaturas)
│   └── produto.c          Implementacao (struct + funcoes)
├── parte2_testes/         Parte 2: testes com fixtures
│   └── teste_produto.c
├── parte3_arquivo/        Parte 3: leitura de arquivo
│   ├── teste_arquivo.c
│   └── dados.txt
└── relatorio/             Parte 4: relatorio
    └── relatorio.md
```

## Como compilar e rodar

A partir da pasta `tad_produto/`:

### Com Makefile (recomendado)

```bash
make all          # compila tudo
make run_testes   # roda os testes da Parte 2
make run_arquivo  # roda a leitura da Parte 3
make clean        # apaga binarios
```

### Sem Makefile (gcc direto)

```bash
gcc -Wall -Wextra -std=c99 -Iparte1_tad parte1_tad/produto.c parte2_testes/teste_produto.c -o teste_produto.exe
gcc -Wall -Wextra -std=c99 -Iparte1_tad parte1_tad/produto.c parte3_arquivo/teste_arquivo.c -o teste_arquivo.exe

./teste_produto.exe
cd parte3_arquivo && ../teste_arquivo.exe && cd ..
```

> **Observação:** o `teste_arquivo` precisa rodar **de dentro de `parte3_arquivo/`**
> porque ele abre `dados.txt` com caminho relativo.

## Saida esperada

`./teste_produto.exe` deve terminar com:

```
========== TODOS OS TESTES PASSARAM ==========
```

`./teste_arquivo.exe` deve imprimir os 5 produtos do `dados.txt` e marcar
com `*** ATENCAO: estoque abaixo do minimo! ***` aqueles cuja quantidade
estiver abaixo do estoque minimo configurado.
