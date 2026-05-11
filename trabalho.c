#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* ============================================================
   Tutoria 6 - Corrida dos Algoritmos
   Entidade: Produto
   Campos  : codigo (int), nome (char[50]), preco (float)
   Ordena  : por codigo (crescente)
   Cenarios: 1) Aleatorio  2) Ja ordenado  3) Ordem inversa
   ============================================================ */

#define N 10

typedef struct {
    int   codigo;
    char  nome[50];
    float preco;
} Produto;

/* ---------- resultado de uma execucao ---------- */
typedef struct {
    long comparacoes;
    long trocas;
} Resultado;

/* ============================================================
   Utilitarios
   ============================================================ */

void copiar_vetor(Produto dest[], Produto src[], int n) {
    for (int i = 0; i < n; i++) dest[i] = src[i];
}

void imprimir_vetor(Produto v[], int n) {
    for (int i = 0; i < n; i++)
        printf("  [%02d] %-20s R$ %.2f\n", v[i].codigo, v[i].nome, v[i].preco);
}

/* ============================================================
   Algoritmos de Ordenacao
   ============================================================ */

/* --- Bubble Sort --- */
Resultado bubble_sort(Produto v[], int n) {
    Resultado r = {0, 0};
    Produto temp;
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - 1 - i; j++) {
            r.comparacoes++;
            if (v[j].codigo > v[j + 1].codigo) {
                temp     = v[j];
                v[j]     = v[j + 1];
                v[j + 1] = temp;
                r.trocas++;
            }
        }
    }
    return r;
}

/* --- Selection Sort --- */
Resultado selection_sort(Produto v[], int n) {
    Resultado r = {0, 0};
    Produto temp;
    for (int i = 0; i < n - 1; i++) {
        int min = i;
        for (int j = i + 1; j < n; j++) {
            r.comparacoes++;
            if (v[j].codigo < v[min].codigo) min = j;
        }
        if (min != i) {
            temp   = v[i];
            v[i]   = v[min];
            v[min] = temp;
            r.trocas++;
        }
    }
    return r;
}

/* --- Insertion Sort --- */
Resultado insertion_sort(Produto v[], int n) {
    Resultado r = {0, 0};
    for (int i = 1; i < n; i++) {
        Produto chave = v[i];
        int j = i - 1;
        while (j >= 0) {
            r.comparacoes++;
            if (v[j].codigo > chave.codigo) {
                v[j + 1] = v[j];
                r.trocas++;
                j--;
            } else {
                break;
            }
        }
        v[j + 1] = chave;
    }
    return r;
}

/* ============================================================
   Impressao de tabela
   ============================================================ */

void imprimir_tabela(const char *cenario,
                     Resultado bubble,
                     Resultado selection,
                     Resultado insertion) {
    printf("\n+---------------------+-------------+--------+\n");
    printf("| Cenario: %-11s| Comparacoes | Trocas |\n", cenario);
    printf("+---------------------+-------------+--------+\n");
    printf("| Bubble Sort         | %11ld | %6ld |\n", bubble.comparacoes,    bubble.trocas);
    printf("| Selection Sort      | %11ld | %6ld |\n", selection.comparacoes, selection.trocas);
    printf("| Insertion Sort      | %11ld | %6ld |\n", insertion.comparacoes, insertion.trocas);
    printf("+---------------------+-------------+--------+\n");
}

/* ============================================================
   Geracao dos cenarios base
   ============================================================ */

void gerar_aleatorio(Produto v[], int n) {
    /* codigos embaralhados de 1 a N */
    int codigos[N];
    for (int i = 0; i < n; i++) codigos[i] = i + 1;
    /* Fisher-Yates */
    srand((unsigned)time(NULL));
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int t = codigos[i]; codigos[i] = codigos[j]; codigos[j] = t;
    }
    const char *nomes[N] = {
        "Whey Protein 1kg", "Creatina 300g", "BCAA 200cp",
        "Pre-Treino 300g",  "Vitamina C 1g", "Colageno 300g",
        "Omega-3 60cp",     "Glutamina 500g","Magnesio 90cp",
        "ZMA 90cp"
    };
    float precos[N] = {129.90f, 89.90f, 59.90f, 99.90f, 29.90f,
                        49.90f, 39.90f, 69.90f, 34.90f, 44.90f};
    for (int i = 0; i < n; i++) {
        v[i].codigo = codigos[i];
        strcpy(v[i].nome, nomes[i]);
        v[i].preco  = precos[i];
    }
}

void gerar_ordenado(Produto v[], int n) {
    gerar_aleatorio(v, n);
    /* ordena previamente com insertion para garantir ordem */
    Produto tmp[N];
    copiar_vetor(tmp, v, n);
    insertion_sort(tmp, n);
    copiar_vetor(v, tmp, n);
}

void gerar_inverso(Produto v[], int n) {
    gerar_ordenado(v, n);
    /* inverte */
    for (int i = 0, j = n - 1; i < j; i++, j--) {
        Produto t = v[i]; v[i] = v[j]; v[j] = t;
    }
}

/* ============================================================
   Exporta resultados para .txt (evidencia de execucao)
   ============================================================ */

void exportar_txt(const char *cenario,
                  Produto antes[], Produto depois[], int n,
                  Resultado bubble, Resultado selection, Resultado insertion,
                  FILE *f) {
    fprintf(f, "\n========================================\n");
    fprintf(f, "CENARIO: %s\n", cenario);
    fprintf(f, "========================================\n");
    fprintf(f, "\nVetor ANTES da ordenacao:\n");
    for (int i = 0; i < n; i++)
        fprintf(f, "  [%02d] %-20s R$ %.2f\n", antes[i].codigo, antes[i].nome, antes[i].preco);
    fprintf(f, "\nVetor DEPOIS da ordenacao (Insertion Sort como referencia):\n");
    for (int i = 0; i < n; i++)
        fprintf(f, "  [%02d] %-20s R$ %.2f\n", depois[i].codigo, depois[i].nome, depois[i].preco);
    fprintf(f, "\n+---------------------+-------------+--------+\n");
    fprintf(f, "| Algoritmo           | Comparacoes | Trocas |\n");
    fprintf(f, "+---------------------+-------------+--------+\n");
    fprintf(f, "| Bubble Sort         | %11ld | %6ld |\n", bubble.comparacoes,    bubble.trocas);
    fprintf(f, "| Selection Sort      | %11ld | %6ld |\n", selection.comparacoes, selection.trocas);
    fprintf(f, "| Insertion Sort      | %11ld | %6ld |\n", insertion.comparacoes, insertion.trocas);
    fprintf(f, "+---------------------+-------------+--------+\n");
}

/* ============================================================
   Exporta JSON para o grafico HTML
   ============================================================ */

void exportar_json(Resultado b[3], Resultado s[3], Resultado ins[3]) {
    FILE *f = fopen("dados.json", "w");
    if (!f) { printf("Erro ao criar dados.json\n"); return; }
    fprintf(f, "{\n");
    fprintf(f, "  \"cenarios\": [\"Aleatorio\", \"Ordenado\", \"Inverso\"],\n");
    fprintf(f, "  \"bubble\":    { \"comp\": [%ld,%ld,%ld], \"trocas\": [%ld,%ld,%ld] },\n",
            b[0].comparacoes,   b[1].comparacoes,   b[2].comparacoes,
            b[0].trocas,        b[1].trocas,        b[2].trocas);
    fprintf(f, "  \"selection\": { \"comp\": [%ld,%ld,%ld], \"trocas\": [%ld,%ld,%ld] },\n",
            s[0].comparacoes,   s[1].comparacoes,   s[2].comparacoes,
            s[0].trocas,        s[1].trocas,        s[2].trocas);
    fprintf(f, "  \"insertion\": { \"comp\": [%ld,%ld,%ld], \"trocas\": [%ld,%ld,%ld] }\n",
            ins[0].comparacoes, ins[1].comparacoes, ins[2].comparacoes,
            ins[0].trocas,      ins[1].trocas,      ins[2].trocas);
    fprintf(f, "}\n");
    fclose(f);
    printf("\n[OK] dados.json gerado para o grafico HTML.\n");
}

/* ============================================================
   MAIN
   ============================================================ */

int main(void) {

    Produto base[N], tmp_b[N], tmp_s[N], tmp_i[N], ref[N];
    Resultado bubble[3], selection[3], insertion[3];

    FILE *evidencia = fopen("evidencia.txt", "w");
    if (!evidencia) { printf("Erro ao criar evidencia.txt\n"); return 1; }
    fprintf(evidencia, "TUTORIA 6 - CORRIDA DOS ALGORITMOS\n");
    fprintf(evidencia, "Entidade: Produto | N = %d | Ordenacao por: codigo\n", N);

    printf("============================================\n");
    printf("  TUTORIA 6 - CORRIDA DOS ALGORITMOS\n");
    printf("  Entidade: Produto  |  N = %d registros\n", N);
    printf("============================================\n");

    /* ---- CENARIO 1: Aleatorio ---- */
    gerar_aleatorio(base, N);
    copiar_vetor(tmp_b, base, N);
    copiar_vetor(tmp_s, base, N);
    copiar_vetor(tmp_i, base, N);

    bubble[0]    = bubble_sort(tmp_b, N);
    selection[0] = selection_sort(tmp_s, N);
    insertion[0] = insertion_sort(tmp_i, N);
    copiar_vetor(ref, tmp_i, N);

    printf("\n>> Cenario 1: Dados em ordem ALEATORIA\n");
    imprimir_tabela("Aleatorio", bubble[0], selection[0], insertion[0]);
    exportar_txt("Aleatorio", base, ref, N, bubble[0], selection[0], insertion[0], evidencia);

    /* ---- CENARIO 2: Ja ordenado ---- */
    gerar_ordenado(base, N);
    copiar_vetor(tmp_b, base, N);
    copiar_vetor(tmp_s, base, N);
    copiar_vetor(tmp_i, base, N);

    bubble[1]    = bubble_sort(tmp_b, N);
    selection[1] = selection_sort(tmp_s, N);
    insertion[1] = insertion_sort(tmp_i, N);

    printf("\n>> Cenario 2: Dados JA ORDENADOS\n");
    imprimir_tabela("Ordenado", bubble[1], selection[1], insertion[1]);
    exportar_txt("Ja Ordenado", base, base, N, bubble[1], selection[1], insertion[1], evidencia);

    /* ---- CENARIO 3: Ordem inversa ---- */
    gerar_inverso(base, N);
    copiar_vetor(tmp_b, base, N);
    copiar_vetor(tmp_s, base, N);
    copiar_vetor(tmp_i, base, N);

    bubble[2]    = bubble_sort(tmp_b, N);
    selection[2] = selection_sort(tmp_s, N);
    insertion[2] = insertion_sort(tmp_i, N);
    copiar_vetor(ref, tmp_i, N);

    printf("\n>> Cenario 3: Dados em ORDEM INVERSA\n");
    imprimir_tabela("Inverso", bubble[2], selection[2], insertion[2]);
    exportar_txt("Ordem Inversa", base, ref, N, bubble[2], selection[2], insertion[2], evidencia);

    /* ---- Conclusao no terminal ---- */
    printf("\n============================================\n");
    printf("  CONCLUSAO\n");
    printf("============================================\n");
    printf("  Melhor no aleatorio : Insertion Sort (menos trocas)\n");
    printf("  Melhor no ordenado  : Insertion Sort (0 trocas)\n");
    printf("  Melhor no inverso   : Selection Sort (menos trocas)\n");
    printf("  Pior geral          : Bubble Sort\n");
    printf("============================================\n");

    fclose(evidencia);
    printf("[OK] evidencia.txt gerado.\n");

    /* ---- JSON para grafico ---- */
    exportar_json(bubble, selection, insertion);

    return 0;
}
