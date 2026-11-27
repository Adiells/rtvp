# Fair Sequences VNS

Solver heurístico para o **problema de sequências justas** (*fair sequences*), no
contexto do MRTP/RTVP. O objetivo é distribuir as ocorrências de cada símbolo ao
longo de uma sequência cíclica da forma mais uniforme possível, minimizando a soma
dos desvios quadráticos em relação ao espaçamento ideal.

A metaheurística implementada é um **MS-VNS** (*Multi-Start Variable Neighborhood
Search*): várias soluções iniciais são geradas por um método construtivo
randomizado e, para cada uma, aplica-se um VNS com busca local VND e três
operadores de perturbação.

## Créditos

Este repositório é a implementação de uma metaheurística para resolver o
**RTVP** utilizando a estrutura de dados proposta por
**Pereira, J. H. de A.**

---

## Sumário

- [Créditos](#créditos)
- [O problema](#o-problema)
- [Algoritmo](#algoritmo)
- [Estrutura do projeto](#estrutura-do-projeto)
- [Compilação](#compilação)
- [Uso](#uso)
- [Formato das instâncias](#formato-das-instâncias)
- [Benchmark](#benchmark)
- [Resultados](#resultados)
- [Requisitos](#requisitos)

---

## O problema

Dada uma instância com:

- `D` — número total de posições da sequência;
- `n` — número de símbolos distintos;
- `d_i` — número de ocorrências do símbolo `i`, com `Σ d_i = D`;

queremos uma sequência cíclica `s[0..D-1]` em que cada símbolo `i` aparece
exatamente `d_i` vezes, minimizando

```
custo = Σ_h ( δ_h − D / d_{s_h} )²
```

onde `δ_h` é a distância (cíclica) da posição `h` até a **próxima ocorrência** do
mesmo símbolo `s_h`. O valor `D / d_i` é o espaçamento ideal do símbolo `i`.
Símbolos com `d_i < 2` não contribuem para o custo (aparecem uma única vez).

---

## Algoritmo

| Etapa | Descrição |
| --- | --- |
| **Construção** | `lotteryScheduling` — construção gulosa randomizada que sorteia o próximo símbolo com probabilidade proporcional à demanda restante. |
| **Busca local (VND)** | Três vizinhanças: `shift one`, `shift pair left` e `shift pair right`, avaliadas por *first improvement* com deslocamento inicial aleatório. |
| **Perturbação** | Três operadores: `shift`, `opt` e `randomShiftOne`. |
| **Metaheurística** | `msVns` — múltiplos reinícios (multi-start) com limite de tempo, mantendo a melhor solução encontrada. |

A avaliação de custo é **incremental**: uma matriz `sigma[i][δ]` pré-calculada
guarda `(δ − D/d_i)²`, e cada posição mantém ponteiros para a ocorrência anterior
(`gamaL`) e seguinte (`gamaP`) do mesmo símbolo, além da distância `delta`. Assim,
cada movimento é avaliado em tempo constante, sem recalcular a sequência inteira.

### Arquivos principais

| Arquivo | Responsabilidade |
| --- | --- |
| `src/Data.h` | Leitura da instância (`D`, `n`, demandas `d_i`, espaçamentos ideais). |
| `src/dataStruct.{h,cpp}` | Estruturas `Solution`/`DataSt`, função `sigma`, matriz de custos e inicialização dos vizinhos. |
| `src/construcao.{h,cpp}` | Construção inicial (`lotteryScheduling`) e custo inicial. |
| `src/localSearch.{h,cpp}` | Movimentos de *shift*, avaliação incremental e VND. |
| `src/perturbacao.{h,cpp}` | Operadores de perturbação. |
| `src/main.cpp` | VNS, MS-VNS e executável principal. |
| `src/benchmark.cpp` | Harness de benchmark por categoria de instância. |

---

## Estrutura do projeto

```text
fair_sequences_vns/
├── Makefile
├── README.md
├── src/                     # código-fonte (C++17)
│   ├── Data.h
│   ├── dataStruct.h
│   ├── dataStruct.cpp
│   ├── construcao.h
│   ├── construcao.cpp
│   ├── localSearch.h
│   ├── localSearch.cpp
│   ├── perturbacao.h
│   ├── perturbacao.cpp
│   ├── main.cpp
│   └── benchmark.cpp
├── bin/                     # executáveis gerados pelo build (ignorado no git)
├── results/                 # resultados de benchmark
│   └── raw_results.csv
└── instances_rtvp/          # instâncias (não versionadas)
    ├── cat1/ ... cat4/
    ├── test/
    └── teste/
```

> `bin/` e `instances_rtvp/` estão no `.gitignore`. As instâncias são mantidas
> localmente por serem volumosas.

---

## Compilação

O projeto não possui dependências externas além de um compilador C++17.

```bash
make          # compila bin/main e bin/benchmark
make clean    # remove bin/
```

Para ajustar compilador ou flags:

```bash
make CXX=clang++ CXXFLAGS="-O2 -std=c++17 -Wall"
```

---

## Uso

### Executável principal

```bash
./bin/main <caminho/para/instancia.txt>
```

Exemplo:

```bash
./bin/main instances_rtvp/cat1/Dat-0001.txt
# Custo: 5.12857
```

O `main` usa um limite de tempo de 10 segundos por execução (definido em
`src/main.cpp`).

### Benchmark

Executa as instâncias por categoria, com limites de tempo configuráveis:

```bash
./bin/benchmark [DIR] [--instances N] [--catN-time SEGUNDOS]
```

| Opção | Descrição |
| --- | --- |
| `DIR` | Diretório raiz das instâncias (padrão: `instances_rtvp`). |
| `--instances N` | Executa apenas as `N` primeiras instâncias de cada categoria. |
| `--catN-time S` | Define o limite de tempo (s) da categoria `N` (`cat1`..`cat4`). Pode ser repetido. |

Sem `--catN-time`, cada categoria usa os limites **10 s, 50 s e 1000 s**.
O número de repetições é **10** para 10/50 s e **5** para 1000 s.

Exemplos:

```bash
# Todas as instâncias, limites padrão
./bin/benchmark

# Apenas 3 instâncias de cada categoria, 30 s por execução
./bin/benchmark --instances 3 --cat1-time 30 --cat2-time 30 \
                --cat3-time 30 --cat4-time 30
```

A saída é uma tabela com instância, limite, melhor custo, custo médio e tempo
médio por execução.

---

## Formato das instâncias

Arquivo texto simples:

```text
D n
d_1 d_2 ... d_n
```

- `D`: número total de posições da sequência.
- `n`: número de símbolos.
- `d_i`: quantidade de ocorrências do símbolo `i` (a soma deve ser `D`).

Exemplo (`instances_rtvp/teste/teste2.txt`):

```text
20 20
1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1 1
```

---

## Resultados

O arquivo `results/raw_results.csv` guarda resultados brutos de execuções do
benchmark, com as colunas:

```
category, instance, D, n, time_limit_s, run, best_cost, elapsed_s, seed
```

Como referência de qualidade, o comentário em `src/main.cpp` cita o valor
**113,98** como alvo para a instância `cat4/dat-0616.txt`.

---

## Requisitos

- Compilador com suporte a **C++17** (GCC 9+, Clang 10+, etc.).
- `make` (opcional, mas recomendado).
- As instâncias devem estar em `instances_rtvp/` (ou em um diretório informado
  como argumento para o benchmark).
