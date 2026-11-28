# Fair Sequences VNS

Implementação de uma metaheurística **MS-VNS** (*Multi-Start Variable Neighborhood Search*) para resolver o **RTVP** (*Response Time Variability Problem*), utilizando uma estrutura de dados proposta por **Pereira, J. H. de A.**

O objetivo é gerar uma **sequência justa** (*fair sequence*): distribuir as ocorrências de cada símbolo ao longo de uma sequência cíclica da forma mais uniforme possível.

---

## Como funciona

O algoritmo parte de várias soluções iniciais geradas de forma aleatória ponderada e, para cada uma, aplica busca local com perturbações para escapar de ótimos locais:

- **Construção** (`lotteryScheduling`): monta a sequência inicial sorteando símbolos proporcionalmente à demanda restante.
- **Busca local** (`vnd`): aplica três movimentos de deslocamento (*shift*) em sequência até não haver melhora.
- **Perturbação** (`perturbacao`): modifica a solução em três níveis de intensidade para explorar novas regiões.
- **Multi-Start VNS** (`msVns`): reinicia o processo várias vezes dentro do limite de tempo e retorna a melhor solução encontrada.

---

## Estrutura do projeto

```text
fair_sequences_vns/
├── Makefile
├── README.md
├── src/               # Código-fonte (C++17)
│   ├── Data.h
│   ├── dataStruct.{h,cpp}
│   ├── construcao.{h,cpp}
│   ├── localSearch.{h,cpp}
│   ├── perturbacao.{h,cpp}
│   ├── main.cpp
│   └── benchmark.cpp
├── bin/               # Executáveis gerados (ignorado no git)
├── results/           # Resultados de benchmark (raw_results.csv)
└── instances_rtvp/    # Instâncias (não versionadas)
```

---

## Compilação e uso

Requisitos: compilador com suporte a **C++17** (GCC 9+, Clang 10+, etc.) e `make`.

```bash
make          # Compila bin/main e bin/benchmark
make clean    # Remove bin/
```

### Executar em uma instância

```bash
./bin/main instances_rtvp/cat1/Dat-0001.txt
```

### Benchmark

Executa as categorias `cat1` a `cat4` com limites de tempo configuráveis:

```bash
./bin/benchmark [DIR] [--instances N] [--catN-time SEGUNDOS]
```

- `DIR`: pasta raiz das instâncias (padrão: `instances_rtvp`).
- `--instances N`: roda apenas as $N$ primeiras instâncias de cada categoria.
- `--catN-time S`: define o limite de tempo em segundos para a categoria `N` (`cat1`..`cat4`).

Sem `--catN-time`, cada categoria roda com limites de $10\text{ s}$, $50\text{ s}$ e $1000\text{ s}$.

```bash
# Exemplo: 3 primeiras instâncias de cada categoria, 30 s por execução
./bin/benchmark --instances 3 --cat1-time 30 --cat2-time 30 \
                --cat3-time 30 --cat4-time 30
```

---

## Formato das instâncias

Arquivo de texto com duas linhas:

```text
D n
d_1 d_2 ... d_n
```

Onde $D$ é o tamanho total da sequência, $n$ é a quantidade de símbolos e cada $d_i$ indica quantas vezes o símbolo $i$ aparece.
