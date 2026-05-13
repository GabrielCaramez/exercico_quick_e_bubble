# Comparacao de algoritmos de ordenacao em C

Este programa compara dois algoritmos de ordenacao: Bubble Sort e Quick Sort.
Ele mede o tempo gasto para ordenar arrays com 1.000 e 10.000 elementos.
Tambem gera um arquivo resultados.csv para facilitar a criacao de graficos.

## Como compilar

No Windows com GCC:

```bash
gcc main.c -o ordenacao.exe
```

## Como executar

```bash
ordenacao.exe
```

Depois da execucao, o arquivo resultados.csv sera criado na mesma pasta do executavel.

## O que o programa faz

- Gera arrays com valores aleatorios.
- Usa a mesma base de dados para os dois algoritmos.
- Mede o tempo de cada ordenacao.
- Verifica se o resultado ficou ordenado.
- Exporta os resultados em CSV.
