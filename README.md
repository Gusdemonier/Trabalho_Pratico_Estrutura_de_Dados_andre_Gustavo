# Fechando o Campeonato

Este trabalho implementa em linguagem C um sistema de processamento e consolidação da classificação de um campeonato esportivo a partir de dados carregados de arquivos CSV. O programa lê os times e as partidas disputadas, calcula estatísticas e critérios de desempate sob demanda, ordena a classificação final, exibe a tabela formatada e o resumo do campeonato no terminal e grava o resultado em `classificacao.csv`.

## Integrantes

- **Gustavo Brommonschenkel Demonier de Sousa** — Matrícula: `20252bsi0275`
- **Andre Fernandes de Souza Araujo** — Matrícula: `20252bsi0160`

## Estrutura do Repositório

```text
├── Makefile          # Automação de compilação e limpeza do projeto
├── main.c            # Ponto de entrada, leitura de CSV, ordenação e geração de relatórios
├── team.h / team.c   # TAD Team e operações sobre estatísticas de cada time
├── teamlist.h / teamlist.c # TAD TeamList para gerenciamento da coleção e ordenação dos times
├── match.h / match.c # TAD Match para representação e acesso aos dados de cada partida
├── matchlist.h / matchlist.c # TAD MatchList para gerenciamento da coleção de partidas
└── classificacao.csv # Arquivo de saída gerado com a classificação final (10 colunas)
```

## Sobre os Arquivos
- Arquivos CSV de entrada (times.csv e partidas.csv): Fornecem os dados dos clubes participantes e os resultados das partidas disputadas no campeonato.

- classificacao.csv: Arquivo CSV gerado na execução com cabeçalho Pos,ID,Time,V,E,D,GM,GS,S,PG e uma linha por equipe na ordem final da classificação.

- Makefile: Gerencia a compilação modular dos arquivos objeto e a geração do executável ./campeonato, além da limpeza com make clean.

- main.c: Coordena o fluxo principal do programa, carrega os dados, dispara o processamento da classificação, imprime a tabela e o resumo no terminal e grava classificacao.csv.

- team.c / team.h: Implementam e declaram o TAD Team e suas funções de consulta/atualização de vitórias, empates, derrotas, gols marcados, gols sofridos, saldo de gols e pontos.

- teamlist.c / teamlist.h: Implementam e declaram o TAD TeamList para armazenar os times e ordená-los segundo os critérios oficiais do campeonato.

- match.c / match.h: Implementam e declaram o TAD Match para manipular os registros das partidas.

- matchlist.c / matchlist.h: Implementam e declaram o TAD MatchList para armazenar e percorrer as partidas carregadas.

## TADs Utilizados
O projeto é estruturado em quatro Tipos Abstratos de Dados com encapsulamento via struct opaca:

- Team (team.h / team.c): Representa uma equipe e suas estatísticas na competição (identificador, nome, vitórias, empates, derrotas, gols marcados, gols sofridos, saldo de gols e pontos ganhos).

- TeamList (teamlist.h / teamlist.c): Gerencia a coleção de instâncias de Team, permitindo acesso indexado, consulta de tamanho e ordenação da tabela.

- Match (match.h / match.c): Representa uma partida disputada entre equipes com seus respectivos dados e placar.

- MatchList (matchlist.h / matchlist.c): Gerencia a coleção de instâncias de Match carregadas a partir do arquivo de partidas.

## Instruções para Execução
### 1. Pré-requisitos
- Compilador C compatível (ex.: gcc) e utilitário make.

- Arquivos CSV de entrada (times.csv e partidas.csv) disponíveis no diretório de execução.

### 2. Compilar
```Bash
 make
```
### 3. Executar o programa
```Bash
 ./campeonato
```
### 4. Limpeza dos arquivos objeto e executável
```Bash
 make clean
```
## Principais Decisões de Implementação
- Encapsulamento com struct opaca: Os quatro TADs (Team, TeamList, Match e MatchList) expõem apenas interfaces pelas funções nos respectivos .h, ocultando a representação interna nas implementações .c.

- Cálculo sob demanda: Saldo de gols (S) e pontuação (PG) são obtidos por meio das consultas do TAD Team a partir das estatísticas acumuladas.

- Critério estrito de ordenação: A classificação dos times segue exatamente a ordem de prioridades (PG, V, S, GM, ID).

- Saída dupla (terminal e CSV): A execução apresenta no terminal a tabela alinhada e o resumo do campeonato (partidas disputadas, campeão, melhor ataque, melhor defesa e maior goleada) e exporta o resultado padronizado para classificacao.csv.

