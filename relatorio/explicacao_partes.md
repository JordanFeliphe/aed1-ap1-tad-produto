# TAD Produto — Explicação das Partes 1, 2 e 3

> Atividade Prática 1 — Tipos Abstratos de Dados
> Algoritmos e Estruturas de Dados I — IFMA
> Documento de estudo: explica passo a passo o **porquê** de cada decisão no código.

---

# PARTE 1 — O TAD Produto

## 1. O que é um TAD, em uma frase

**TAD = Tipo Abstrato de Dados.** É quando você cria seu próprio "tipo" novo (tipo `Produto`) que se comporta como se fosse algo nativo do C (como `int`), e quem usa esse tipo **não precisa saber como ele funciona por dentro** — só sabe quais operações pode fazer com ele.

Analogia: você usa um controle de TV sem saber o circuito interno. O controle expõe botões (interface), o circuito fica escondido (implementação). Se trocarem o circuito, seus botões continuam funcionando igual.

## 2. Por que dois arquivos: `.h` e `.c`?

Em C, quando um projeto cresce, separamos em dois tipos de arquivo:

- **`.h` (header / cabeçalho)** = a **placa do lado de fora** da loja. Diz **o que** existe e **como chamar**, mas não mostra os bastidores.
- **`.c` (source / fonte)** = a **cozinha** da loja. Tem todo o trabalho real escondido lá dentro.

Quem **usa** o TAD inclui só o `.h` (`#include "produto.h"`). Quem **implementa** o TAD escreve o `.c`.

## 3. Lendo o `produto.h` linha por linha

### 3.1 Os "guardas" do header

```c
#ifndef PRODUTO_H
#define PRODUTO_H
...
#endif
```

Isso se chama **include guard**. Serve pra impedir que o mesmo header seja incluído duas vezes no mesmo programa (o que daria erro de "redefinição"). Funciona assim:

- `#ifndef PRODUTO_H` = "se ainda não foi definido o símbolo `PRODUTO_H`..."
- `#define PRODUTO_H` = "...então defina ele agora..."
- `...código...`
- `#endif` = "...e termine o bloco aqui."

Na primeira vez que o compilador vê esse header, `PRODUTO_H` não existe ainda, então ele entra no bloco e define. Na segunda vez, `PRODUTO_H` já existe, então o bloco inteiro é pulado. Toda biblioteca em C usa esse padrão — copia e cola sempre.

### 3.2 O tipo opaco

```c
typedef struct Produto Produto;
```

Essa linha é o **coração do encapsulamento**. Ela diz:

> "Existe uma struct chamada `Produto`. Você (programa de fora) pode declarar variáveis do tipo `Produto`, mas **não pode acessar os campos dela**, porque eu não vou te contar o que tem dentro."

Quebrando:
- `struct Produto` → declara que existe **alguma** struct com esse nome (sem dizer o conteúdo).
- `typedef ... Produto` → cria um apelido pra você não precisar escrever `struct Produto` toda vez, só `Produto`.

Isso se chama **forward declaration** (declaração antecipada). É como dizer "tem uma caixa chamada Produto", sem abrir a caixa.

**Por que isso é "opaco"?** Porque quem inclui o `.h` enxerga só o nome `Produto`, não consegue ver os campos `codigo`, `nome`, etc. A caixa está fechada — opaca, não transparente.

### 3.3 As assinaturas das funções

```c
Produto* produto_criar(const char* codigo, const char* nome, double preco, int quantidade, int estoque_min);
void produto_destruir(Produto* p);
void produto_imprimir(const Produto* p);
const char* produto_get_codigo(const Produto* p);
int produto_get_quantidade(const Produto* p);
int produto_adicionar_estoque(Produto* p, int qtd);
int produto_estoque_baixo(const Produto* p);
```

Cada linha é uma **promessa**: "essa função existe, recebe esses parâmetros, devolve esse tipo, e está implementada no `.c`". O `.h` **não** tem o corpo das funções (`{ ... }`) — só o cabeçalho seguido de `;`.

Detalhes importantes em cada assinatura:

| Pedaço | O que significa |
|---|---|
| `Produto*` | "ponteiro para um Produto" — porque a struct é opaca, você só pode trabalhar com **endereços** dela |
| `const char*` | "ponteiro para char que eu prometo não modificar" — usado em strings de leitura |
| `const Produto* p` | "ponteiro pra Produto que esta função NÃO vai modificar" — útil em getters e impressão |
| `void` em `produto_destruir` | "não devolve nada" |

O **`const`** é uma promessa pro compilador: "vou só ler, não vou mexer". Se você tentar modificar dentro da função, o compilador reclama. É uma rede de segurança.

## 4. Lendo o `produto.c` linha por linha

### 4.1 Os includes

```c
#include <stdio.h>    // printf, fprintf
#include <stdlib.h>   // malloc, free
#include <string.h>   // strncpy
#include "produto.h"  // a interface que estamos implementando
```

Diferença: `<stdio.h>` (com `<>`) é biblioteca padrão; `"produto.h"` (com aspas) é arquivo do projeto.

### 4.2 A definição **real** da struct

```c
struct Produto {
    char codigo[20];
    char nome[100];
    double preco;
    int quantidade;
    int estoque_min;
};
```

**ESSA é a parte secreta.** Repare onde ela está: dentro do `.c`, **não** no `.h`. Por isso só este arquivo enxerga os campos. Se algum outro `.c` do projeto tentar fazer `p->quantidade = 5`, o compilador vai dizer "não sei o que tem dentro de `Produto`, recuso compilar". Esse erro **é** o encapsulamento funcionando.

Os 5 campos formam a "memória" de cada produto. Quando você cria um produto, o C separa um pedaço de memória do tamanho exato pra caber tudo isso (mais ou menos 136 bytes com padding).

### 4.3 O construtor — `produto_criar`

```c
Produto* p = (Produto*) malloc(sizeof(Produto));
if (p == NULL) {
    fprintf(stderr, "Erro: falha ao alocar memoria para Produto.\n");
    return NULL;
}
```

**`malloc(sizeof(Produto))`** — pede ao sistema operacional um pedaço de memória do tamanho de um `Produto`. `malloc` significa "memory allocate". Devolve um endereço (ponteiro) pra esse pedaço, ou `NULL` se não conseguiu.

**`(Produto*)`** — cast (conversão). `malloc` devolve um `void*` (ponteiro genérico), e a gente "força" ele a ser tratado como `Produto*`.

**`if (p == NULL)`** — verifica se deu ruim. Se a memória acabou, avisa no `stderr` e devolve `NULL`.

```c
strncpy(p->codigo, codigo, sizeof(p->codigo) - 1);
p->codigo[sizeof(p->codigo) - 1] = '\0';
```

Aqui copia a string `codigo` recebida como parâmetro **para dentro** do campo `p->codigo`.

**Por que `strncpy` e não `strcpy`?** Porque `strcpy` copia até achar o `\0` da string original — se a string for maior que o destino, **estoura o buffer** (escreve fora do espaço alocado, corrompendo memória). É uma das maiores fontes de bugs e falhas de segurança em C.

`strncpy(destino, origem, n)` copia **no máximo** `n` bytes. Limitamos com `sizeof(p->codigo) - 1` (19 bytes), e forçamos o último a ser `'\0'` pra garantir terminação. Mesmo que alguém passe um código de 500 caracteres, só os primeiros 19 entram, sem corromper nada.

`p->codigo` (o `->`) = "campo `codigo` da struct apontada por `p`".

### 4.4 O destrutor — `produto_destruir`

```c
void produto_destruir(Produto* p) {
    if (p != NULL) {
        free(p);
    }
}
```

`free(p)` devolve a memória ao sistema operacional. **Sempre que você fez `malloc`, em algum momento precisa fazer `free`** — senão, o programa vaza memória (memory leak).

Depois do `free(p)`, mexer no ponteiro `p` é "use after free" — bug clássico.

### 4.5 Impressão — `produto_imprimir`

Usa `printf` com formatadores: `%s` = string, `%d` = inteiro, `%.2f` = double com 2 casas decimais. O parâmetro `const Produto*` garante que a função só vai ler, nunca modificar.

### 4.6 Os getters

```c
const char* produto_get_codigo(const Produto* p) {
    if (p == NULL) return NULL;
    return p->codigo;
}
```

**Por que existem getters?** Porque quem está de fora **não pode** acessar `p->codigo` diretamente (lembra do encapsulamento?). Então a gente cria uma função pública que faz isso por você. É a **única porta** pra ler aquele campo.

### 4.7 O modificador — `produto_adicionar_estoque`

```c
int produto_adicionar_estoque(Produto* p, int qtd) {
    if (p == NULL) return 0;
    if (qtd <= 0) return 0;
    p->quantidade += qtd;
    return 1;
}
```

Aqui **não** tem `const`, porque a função **modifica** o produto.

A regra de negócio "só aceita valor positivo" está embutida aqui dentro. **Esse é o ponto-chave do encapsulamento:** a regra fica **junto** dos dados, e ninguém consegue burlar. Se o campo `quantidade` fosse público, qualquer um poderia escrever `p->quantidade += -50` e quebrar a regra.

### 4.8 O predicado — `produto_estoque_baixo`

```c
int produto_estoque_baixo(const Produto* p) {
    if (p == NULL) return 0;
    return (p->quantidade < p->estoque_min);
}
```

**Predicado** = função que devolve "sim ou não" (em C, 1 ou 0). A expressão `p->quantidade < p->estoque_min` já é uma comparação que dá 1 ou 0 automaticamente.

## 5. Os 3 conceitos da Parte 1 que valem ouro

1. **Tipo opaco** = a struct é declarada no `.h` sem revelar os campos; só o `.c` enxerga o conteúdo. Isso obriga todo mundo a usar as funções públicas.
2. **Construtor + destrutor** = todo TAD que usa memória dinâmica precisa de uma função pra criar (`malloc`) e uma pra destruir (`free`). Quem chamou o construtor é responsável por chamar o destrutor.
3. **Operações públicas (getters, modificadores, predicados)** = são a única "porta de entrada" pros campos. As regras de negócio (validações) ficam **dentro** dessas funções, garantindo que ninguém consiga quebrar o estado do TAD.

---

# PARTE 2 — Testes com fixtures e `assert`

## 1. Por que escrever testes?

Quando você termina uma função, como sabe que ela funciona? A tentação é abrir o programa, digitar um valor e olhar a tela. Mas isso tem 3 problemas:

- É **manual** — você precisa lembrar de testar tudo de novo a cada mudança.
- É **subjetivo** — você "acha" que tá certo olhando a tela.
- **Não cobre casos de erro** — você esquece de testar valor negativo, ponteiro nulo, etc.

A solução é escrever **outro programa** que chama suas funções com dados conhecidos e verifica automaticamente se o resultado bate com o esperado. Você roda ele uma vez e ele te diz "passou tudo" ou "falhou na linha tal".

## 2. O que é uma fixture?

**Fixture = dados fixos preparados antes do teste.** Vem do inglês "to fix" (fixar). É um conjunto de valores conhecidos que você declara no início do teste pra que cada execução parta do mesmo estado.

```c
void teste_get_quantidade(void) {
    Produto* p = produto_criar("PRD-0100", "Argamassa AC-III 20kg", 29.50, 200, 50);
    // FIXTURE: dados conhecidos, escritos no código, nunca lidos do teclado
    assert(produto_get_quantidade(p) == 200);
    produto_destruir(p);
    printf("teste_get_quantidade: OK\n");
}
```

A fixture aqui é o produto criado com aqueles 5 valores específicos. **Não vem de `scanf`** — é literal no código. Quem lê o teste consegue prever o resultado **só de olhar**: "criou com 200 unidades, então `get_quantidade` deve devolver 200".

## 3. O que é `assert`?

`assert` é uma macro da biblioteca `<assert.h>`. Funciona assim:

```c
assert(EXPRESSAO);
```

- Se `EXPRESSAO` for **verdadeira** (≠ 0) → não faz nada, o programa segue.
- Se for **falsa** (== 0) → o programa **aborta na hora** e imprime no terminal:
  ```
  Assertion failed: produto_get_quantidade(p) == 200, file teste_produto.c, line 31
  ```

Ou seja: `assert` é o "fiscal" do teste. Se a função produzir o valor esperado, ele cala a boca. Se produzir errado, ele para tudo e te diz exatamente **qual linha** falhou.

A grande vantagem: você **não precisa de framework de teste** (JUnit, pytest, etc.). É só `assert` + `printf` e tá feito.

## 4. A estrutura padrão de um teste — sempre os mesmos 5 passos

```c
void teste_alguma_coisa(void) {
    // 1. FIXTURE: prepare dados conhecidos
    Produto* p = produto_criar("PRD-0005", "Parafuso", 12.00, 80, 20);

    // 2. AÇÃO: chame a operação que você quer testar
    int resultado = produto_adicionar_estoque(p, 50);

    // 3. VERIFICAÇÃO: confirme o que esperava
    assert(resultado == 1);
    assert(produto_get_quantidade(p) == 130);

    // 4. LIMPEZA: libere a memória pra não vazar
    produto_destruir(p);

    // 5. CONFIRMAÇÃO VISUAL: avise que passou
    printf("teste_adicionar_estoque_valido: OK\n");
}
```

Esse padrão tem nome em testes profissionais: **AAA — Arrange, Act, Assert** (Preparar, Agir, Verificar). Memoriza isso, vai te servir pelo resto da vida em qualquer linguagem.

## 5. O que cada teste do nosso arquivo verifica

| Teste | O que está sendo verificado |
|---|---|
| `teste_criar_e_destruir` | Construtor não devolve `NULL` e destrutor não trava |
| `teste_get_codigo` | A chave única é guardada e devolvida intacta |
| `teste_get_quantidade` | O segundo getter funciona |
| `teste_adicionar_estoque_valido` | **Caminho feliz:** 80 + 50 = 130 e devolve 1 |
| `teste_adicionar_estoque_invalido` | **Casos de erro:** valor negativo e zero são rejeitados, quantidade NÃO muda |
| `teste_estoque_baixo_sim` | Quando quantidade (5) < mínimo (20), devolve 1 |
| `teste_estoque_baixo_nao` | Quando quantidade (100) ≥ mínimo (30), devolve 0 |
| `teste_imprimir` | Executa sem crash (verificação visual) |

## 6. Por que testar **caminho feliz E caminho de erro**?

```c
int resultado = produto_adicionar_estoque(p, -10);
assert(resultado == 0);                     // a função rejeitou? ✓
assert(produto_get_quantidade(p) == 60);    // a quantidade NÃO mudou? ✓
```

Isso testa **duas coisas ao mesmo tempo**:
1. A função sinalizou erro (devolveu 0).
2. A função **não estragou o estado** do produto.

Imagine que alguém um dia muda a implementação pra somar antes de validar. A primeira `assert` ainda passaria (devolveu 0). Mas a segunda `assert` falharia (`60 + (-10) = 50`, não 60). É assim que `assert` pega bugs sutis: **testando consequências invisíveis**.

## 7. O `main` que orquestra tudo

O `main` só chama os testes em ordem. Se **todos** passarem, ele chega no `printf` final ("TODOS OS TESTES PASSARAM"). Se **algum** falhar, o `assert` aborta no meio e essa mensagem nunca aparece — você sabe que tem coisa quebrada.

**Ideia central:** o sucesso é silencioso (só vê `OK OK OK`) e a falha é barulhenta (programa morre com mensagem). Esse é o jeito C de fazer TDD simplificado.

---

# PARTE 3 — Leitura de arquivo

## 1. Por que ler de arquivo em vez de digitar no código?

Na Parte 2, todos os dados estavam **fixos no código** (fixtures). Isso é ótimo pra teste, mas péssimo pra uso real: se você quiser cadastrar 1000 produtos, você não vai recompilar o programa 1000 vezes. **Os dados precisam vir de fora.**

A forma mais simples é um arquivo `.txt` com um produto por linha. O programa abre o arquivo, lê linha por linha, cria um produto pra cada uma e usa as funções do TAD da Parte 1.

## 2. O formato do `dados.txt`

```
PRD-0001;Cimento CP-II 50kg;38.90;120;30
PRD-0042;Tinta Latex 18L;189.90;45;10
PRD-0100;Argamassa AC-III 20kg;29.50;8;50
PRD-0005;Parafuso 5mm (caixa);12.00;80;20
PRD-0010;Lixa d'agua 220;3.50;5;20
```

Cada linha tem 5 campos separados por **`;`** (ponto-e-vírgula), na mesma ordem dos parâmetros do `produto_criar`:

```
codigo ; nome ; preco ; quantidade ; estoque_min
```

**Por que `;` e não vírgula?** Porque o nome do produto pode conter vírgula natural ("Parafuso 5mm, galvanizado") e isso quebraria o parser. O `;` raramente aparece em texto normal, então é um delimitador mais seguro.

## 3. Por que NÃO usar `scanf`?

- `scanf("%s", ...)` **para no primeiro espaço** — então "Cimento CP-II 50kg" viraria só "Cimento", e o resto bagunçaria a próxima leitura.
- `scanf` não tem proteção contra **buffer overflow** por padrão.
- `scanf` deixa caracteres no buffer de entrada (como o `\n`) que atrapalham leituras seguintes — bug clássico em iniciantes.

A alternativa profissional é **`fgets` + `strtok` + `atoi`/`atof`**. Mais verboso, mas robusto.

## 4. Lendo o `teste_arquivo.c` linha por linha

### 4.1 Abrindo o arquivo

```c
FILE* arquivo = fopen("dados.txt", "r");
if (arquivo == NULL) {
    fprintf(stderr, "Erro: nao foi possivel abrir o arquivo 'dados.txt'.\n");
    return 1;
}
```

**`FILE*`** = ponteiro pra estrutura interna que representa um arquivo aberto. Você não mexe nessa struct, só passa ela pras funções de I/O.

**`fopen(nome, modo)`** abre o arquivo. Modos comuns:
- `"r"` = leitura (read)
- `"w"` = escrita, apaga conteúdo anterior (write)
- `"a"` = escrita no final (append)

Se o arquivo **não existir**, `fopen` devolve `NULL`. **Sempre verifique isso** — esquecer dessa checagem é um dos erros mais comuns em C.

**`fprintf(stderr, ...)`** é como `printf`, mas escreve no fluxo de erros (`stderr`) em vez do fluxo padrão (`stdout`). Convenção: mensagens normais no `stdout`, erros no `stderr`.

**`return 1`** encerra o programa com código de erro **1** (em vez do habitual `0` que significa sucesso).

### 4.2 O loop de leitura

```c
char linha[MAX_LINHA];
int contador = 0;

while (fgets(linha, MAX_LINHA, arquivo) != NULL) {
    ...
}
```

**`char linha[MAX_LINHA]`** cria um buffer de 256 chars. Cada iteração do loop sobrescreve esse buffer com uma linha nova.

**`fgets(buffer, tamanho, arquivo)`** lê até:
- Achar uma quebra de linha (`\n`) — e **inclui** o `\n` no buffer.
- Ler `tamanho - 1` caracteres (deixando 1 pro `\0` final).
- Chegar no fim do arquivo (EOF).

Devolve o ponteiro do buffer em sucesso ou `NULL` quando não há mais nada.

### 4.3 Removendo o `\n` do final

```c
linha[strcspn(linha, "\n")] = '\0';
```

`fgets` deixa o `\n` no final do buffer. Se a gente não tirar, ele vai grudar no último campo.

**`strcspn(s, "\n")`** ("complement span") devolve o índice do primeiro caractere de `s` que está em `"\n"`. A gente sobrescreve essa posição com `'\0'`, terminando a string ali. Resultado: o `\n` desapareceu.

### 4.4 Quebrando a linha em campos com `strtok`

```c
char* codigo    = strtok(linha, ";");
char* nome      = strtok(NULL, ";");
char* s_preco   = strtok(NULL, ";");
char* s_qtd     = strtok(NULL, ";");
char* s_est_min = strtok(NULL, ";");
```

**`strtok(string, delim)`** ("string token") quebra uma string em pedaços usando os caracteres de `delim` como separadores. Funciona em **etapas**:

1. **Primeira chamada:** `strtok(linha, ";")` — começa do início da `linha`, procura o primeiro `;`, **substitui ele por `\0`** e devolve um ponteiro pro início (que agora é uma string terminada). Internamente, guarda onde parou.

2. **Chamadas seguintes:** `strtok(NULL, ";")` — passando `NULL`, ela diz "continua de onde parou da última vez". Acha o próximo `;`, troca por `\0`, devolve o ponteiro pro próximo pedaço.

3. **Quando não há mais `;`**, devolve `NULL`.

Visualmente, com a linha `"PRD-0001;Cimento;38.90;120;30"`:

```
Antes:  P R D - 0 0 0 1 ; C i m e n t o ; 3 8 . 9 0 ; 1 2 0 ; 3 0 \0
Depois: P R D - 0 0 0 1 \0 C i m e n t o \0 3 8 . 9 0 \0 1 2 0 \0 3 0 \0
        ↑codigo          ↑nome           ↑s_preco    ↑s_qtd  ↑s_est_min
```

`strtok` **modifica a string original** (escreve `\0` no lugar dos delimitadores). Por isso os ponteiros `codigo`, `nome`, etc. todos apontam pra dentro do `linha` — eles não são strings novas, são pedaços do `linha` recortados.

### 4.5 Validação contra linhas mal formatadas

```c
if (codigo == NULL || nome == NULL || s_preco == NULL || s_qtd == NULL || s_est_min == NULL) {
    fprintf(stderr, "Aviso: linha mal formatada, pulando.\n");
    continue;
}
```

Se alguma chamada de `strtok` voltou `NULL`, é porque a linha tem menos de 5 campos — formato errado. A gente **não** quebra o programa; só avisa e usa `continue` pra pular pro próximo `while`. Robustez: arquivos ruins não derrubam o programa todo.

### 4.6 Convertendo strings em números

```c
double preco = atof(s_preco);
int quantidade = atoi(s_qtd);
int estoque_min = atoi(s_est_min);
```

Os campos numéricos vieram do `strtok` como **strings** (ex.: `"38.90"`). Pra usar como número, precisam ser convertidos:

- **`atoi(s)`** = "ASCII to integer" — converte string em `int`. `"120"` → `120`.
- **`atof(s)`** = "ASCII to float" — converte string em `double`. `"38.90"` → `38.90`.

Se a string não for um número válido, devolvem `0`.

### 4.7 Criando e usando o produto

```c
Produto* p = produto_criar(codigo, nome, preco, quantidade, estoque_min);
if (p != NULL) {
    produto_imprimir(p);
    if (produto_estoque_baixo(p)) {
        printf("  *** ATENCAO: estoque abaixo do minimo! ***\n");
    }
    printf("\n");
    produto_destruir(p);
    contador++;
}
```

Aqui é o **encontro entre a Parte 1 e a Parte 3**: usamos as funções do TAD pra criar, imprimir, consultar e destruir o produto. A Parte 3 não conhece os campos — só usa a interface pública. Esse é o ponto de **toda** a atividade: o TAD construído na Parte 1 é reutilizável em qualquer contexto (testes manuais na Parte 2, leitura de arquivo na Parte 3, e poderia ser banco de dados, rede, etc.).

### 4.8 Fechando o arquivo

```c
fclose(arquivo);
```

**`fclose`** sempre vem ao final. Igual ao `free` da memória dinâmica: se você abriu, é sua responsabilidade fechar. Esquecer pode causar perda de dados (em modo escrita) ou consumo de descritores de arquivo do sistema.

## 5. Os 3 conceitos da Parte 3 que valem ouro

1. **`fopen` + `fclose` sempre em par** — toda chamada bem-sucedida de `fopen` exige um `fclose` correspondente.
2. **`fgets` + `strtok` é o padrão profissional** pra ler arquivos texto delimitados em C. Esquece `scanf`.
3. **Trate erro no `fopen`** — sempre verifique se devolveu `NULL`. É a primeira linha de defesa contra arquivos ausentes.

---

# Resumo geral em uma frase

A **Parte 1** cria um tipo `Produto` com encapsulamento por ponteiro opaco. A **Parte 2** garante que esse tipo funciona usando dados fixos e `assert`. A **Parte 3** mostra que o mesmo tipo funciona com dados reais lidos de um arquivo. Os três pedaços formam um sistema completo: definir → testar → usar.
