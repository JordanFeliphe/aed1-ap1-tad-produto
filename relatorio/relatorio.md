# Atividade Prática 1 — Tipos Abstratos de Dados

**Curso:** Sistemas de Informação
**Disciplina:** Algoritmos e Estruturas de Dados I
**Professor:** Josenildo Silva
**Instituição:** Instituto Federal do Maranhão — IFMA
**Atividade:** Atividade Prática 1 — TAD em C
**Aluno:** _[seu nome completo]_
**Matrícula:** _[sua matrícula]_

---

## 1. Descrição do TAD

O TAD escolhido foi o **Produto**, que representa um item em um sistema
simples de controle de estoque. A escolha veio de um domínio prático e
familiar: qualquer comércio (mercearia, loja de material de construção,
papelaria) precisa saber quantas unidades de cada item ainda restam para
decidir quando comprar mais.

Cada produto é identificado por um **código único** (string) e guarda
seu nome, preço unitário, quantidade em estoque e a quantidade mínima
desejada (o ponto em que o produto precisa ser reposto).

### Exemplos concretos de instâncias

| Código    | Nome                 | Preço     | Quantidade | Mínimo | Situação        |
|-----------|----------------------|-----------|------------|--------|-----------------|
| PRD-0001  | Cimento CP-II 50kg   | R$ 38,90  | 120        | 30     | Estoque normal  |
| PRD-0042  | Tinta Látex 18L      | R$ 189,90 | 45         | 10     | Estoque normal  |
| PRD-0010  | Lixa d'água 220      | R$ 3,50   | 5          | 20     | Estoque baixo   |

O último exemplo mostra a utilidade do campo `estoque_min`: a operação
`produto_estoque_baixo` consegue alertar que aquele produto precisa ser
reposto, pois 5 < 20.

---

## 2. Detalhes de implementação

### 2.1 Parte 1 — TAD (`produto.h` e `produto.c`)

**Escolha dos campos (5 campos):**

| Campo         | Tipo        | Justificativa                                                 |
|---------------|-------------|---------------------------------------------------------------|
| `codigo`      | `char[20]`  | Chave única — identifica o produto sem ambiguidade            |
| `nome`        | `char[100]` | Descrição legível para o usuário                              |
| `preco`       | `double`    | Valor unitário em reais                                       |
| `quantidade`  | `int`       | Estado atual do estoque                                       |
| `estoque_min` | `int`       | Limite mínimo desejado — define quando o produto está crítico |

**Escolha das operações (7 operações):**

| Categoria   | Função                          | Por que existe                                |
|-------------|---------------------------------|-----------------------------------------------|
| Construtor  | `produto_criar`                 | Aloca e inicializa o produto                  |
| Destrutor   | `produto_destruir`              | Libera a memória alocada                      |
| Impressão   | `produto_imprimir`              | Exibe todos os campos formatados              |
| Consultor   | `produto_get_codigo`            | Retorna a chave única (obrigatório)           |
| Consultor   | `produto_get_quantidade`        | Retorna o estoque atual                       |
| Modificador | `produto_adicionar_estoque`     | Adiciona unidades ao estoque (só valor > 0)   |
| Predicado   | `produto_estoque_baixo`         | Verifica se o estoque está abaixo do mínimo   |

**Como o encapsulamento foi garantido:**

A regra do ponteiro opaco foi seguida à risca:

- O arquivo `produto.h` contém **apenas** o `typedef struct Produto Produto;`
  e as assinaturas das funções públicas. Quem inclui esse cabeçalho
  enxerga o nome `Produto`, mas **não** os campos internos.
- A definição da struct (`struct Produto { char codigo[20]; ... };`) está
  **somente** dentro de `produto.c`. Como nenhum outro arquivo enxerga essa
  definição, é impossível acessar `p->preco` ou `p->quantidade` diretamente
  fora de `produto.c` — o compilador recusaria a compilação.
- Toda manipulação dos campos passa obrigatoriamente pelas funções
  `get` e modificadoras, exatamente como no exemplo `ContaBancaria`
  visto em aula.

**Decisões adicionais:**

- Usei `strncpy` (em vez de `strcpy`) na cópia das strings, com o tamanho
  limitado ao tamanho do campo de destino e o `'\0'` final forçado. Isso
  evita estouro de buffer caso a string de entrada seja maior que o campo.
- A função `produto_adicionar_estoque` rejeita valores `<= 0` e devolve `0`
  nesse caso. Não faz sentido "adicionar" zero ou um valor negativo —
  isso virou uma regra de negócio explícita do TAD, testada na Parte 2.
- Todas as funções verificam se o ponteiro recebido é `NULL` antes de
  desreferenciá-lo, evitando segmentation fault.

### 2.2 Parte 2 — Testes (`teste_produto.c`)

Cada operação tem **pelo menos um teste** com a estrutura:

1. **Fixture** — variáveis com valores fixos e conhecidos no início da
   função (ex.: `Produto* p = produto_criar("PRD-0005", "Parafuso 5mm",
   12.00, 80, 20);`).
2. **Ação** — chamada da operação a ser testada.
3. **Verificação** — `assert` comparando o resultado com o valor esperado.
4. **Liberação** — `produto_destruir` para não vazar memória.
5. **Confirmação** — `printf("nome_do_teste: OK\n")`.

Foram escritos **8 testes**:

| Teste                              | O que verifica                                       |
|------------------------------------|------------------------------------------------------|
| `teste_criar_e_destruir`           | Construtor não devolve `NULL`                        |
| `teste_get_codigo`                 | Consultor da chave única                             |
| `teste_get_quantidade`             | Segundo consultor                                    |
| `teste_adicionar_estoque_valido`   | Modificador no caminho feliz (80 + 50 = 130)         |
| `teste_adicionar_estoque_invalido` | Modificador rejeita valor negativo e zero            |
| `teste_estoque_baixo_sim`          | Predicado retorna 1 quando quantidade < mínimo       |
| `teste_estoque_baixo_nao`          | Predicado retorna 0 quando quantidade ≥ mínimo       |
| `teste_imprimir`                   | Impressão executa sem erro (verificação visual)      |

Nenhum teste usa `scanf` — os dados são literais no próprio código,
exatamente como pede a especificação. Se qualquer `assert` falhar, o
programa aborta e o `stderr` mostra o arquivo e a linha do erro, o que
torna o diagnóstico imediato.

### 2.3 Parte 3 — Leitura de arquivo (`teste_arquivo.c` e `dados.txt`)

**Estrutura do `dados.txt`:**

Escolhi o `;` como delimitador (em vez de vírgula) porque o nome do
produto pode conter vírgulas naturais. Cada linha tem cinco campos na
mesma ordem do construtor:

```
codigo;nome;preco;quantidade;estoque_min
```

O arquivo tem **5 registros**, propositalmente incluindo dois com
estoque baixo para exercitar o alerta.

**Como a leitura foi feita:**

1. `fopen("dados.txt", "r")` — se falhar, imprime erro no `stderr` e
   retorna `1` (encerramento limpo, conforme pedido).
2. `fgets(linha, MAX_LINHA, arquivo)` lê uma linha por vez, evitando os
   problemas de `scanf` com strings que contêm espaços.
3. `linha[strcspn(linha, "\n")] = '\0'` remove o `\n` final, se houver.
4. `strtok(linha, ";")` quebra a linha em tokens. As chamadas
   subsequentes usam `strtok(NULL, ";")` para pegar os campos seguintes.
5. `atof` e `atoi` convertem os campos numéricos de string para
   `double` e `int`.
6. Se algum token vier `NULL` (linha mal formatada), o programa imprime
   um aviso e pula a linha em vez de quebrar.
7. Para cada produto válido, chama `produto_criar`, `produto_imprimir` e
   — como bônus — `produto_estoque_baixo` para destacar quem precisa de
   reposição.
8. `fclose(arquivo)` ao final, sempre.

---

## 3. Reflexão

### O que aprendi

Foi a primeira vez que pratiquei o conceito de **interface separada da
implementação** em C de forma deliberada. Antes, eu tendia a colocar
tudo no mesmo arquivo — a separação `.h` / `.c` parecia burocrática.
Agora ficou claro o valor: o `.h` é o "contrato" público que outros
arquivos enxergam, e o `.c` esconde os detalhes que podem mudar. Se
amanhã eu trocar `int quantidade` por `long`, ninguém de fora precisa
saber, desde que as assinaturas das funções continuem iguais.

Também consolidei o entendimento de **TDD simplificado com `assert`**:
escrever os testes antes (ou junto) da implementação me forçou a pensar
nos casos de borda — especialmente o `teste_adicionar_estoque_invalido`,
que me lembrou de validar a entrada antes de modificar o campo.

### Maior desafio

O maior desafio foi **lidar com a leitura do arquivo sem `scanf`**.
Eu estava acostumado a `scanf("%s %d", ...)`, que tem vários problemas
silenciosos (não lê espaços, pode estourar buffer). Tive que aprender o
fluxo `fgets` → `strtok` → `atoi`/`atof`, que parece mais verboso, mas
é muito mais previsível. O detalhe que mais me pegou foi lembrar de
remover o `\n` do final da linha lida pelo `fgets` — sem o `strcspn`, o
`\n` ficava grudado no último campo e quebrava a conversão.

### Como pretendo aplicar

A separação interface/implementação é diretamente aplicável em qualquer
disciplina futura que use C ou C++ (Estruturas de Dados II, Sistemas
Operacionais, Compiladores). O hábito de criar testes com `assert`
antes de declarar uma função "pronta" também serve para qualquer
linguagem — em Python vira `unittest`, em Java vira `JUnit`, mas a
ideia é a mesma: nunca confiar em que o código funciona só porque
"parece certo".
