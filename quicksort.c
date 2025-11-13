#include <stdio.h>
#include <windows.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Estrutura para armazenar os dados de focos de incêndio
typedef struct {
    long long id_bdq;
    char foco_id[40];
    double lat;
    double lon;
    char data_pas[20]; // formato: YYYY-MM-DD HH:MM:SS
    char pais[30];
    char estado[30];
    char municipio[100];
    char bioma[50];
} RegistroFoco;

// Estrutura para estatísticas
typedef struct {
    int comparacoes;
    int trocas;
    double tempo_execucao;
} Estatisticas;

// Função para trocar dois registros
void trocar(RegistroFoco* a, RegistroFoco* b, Estatisticas* stats) {
    RegistroFoco temp = *a;
    *a = *b;
    *b = temp;
    stats->trocas++;
}

//  QUICK SORT POR ID (INTEIRO) 
int particionar_id(RegistroFoco arr[], int baixo, int alto, Estatisticas* stats) {
    long long pivo = arr[alto].id_bdq;
    int i = baixo - 1;
    
    for (int j = baixo; j < alto; j++) {
        stats->comparacoes++;
        if (arr[j].id_bdq < pivo) {
            i++;
            trocar(&arr[i], &arr[j], stats);
        }
    }
    trocar(&arr[i + 1], &arr[alto], stats);
    return i + 1;
}

void quicksort_id(RegistroFoco arr[], int baixo, int alto, Estatisticas* stats) {
    if (baixo < alto) {
        int pi = particionar_id(arr, baixo, alto, stats);
        quicksort_id(arr, baixo, pi - 1, stats);
        quicksort_id(arr, pi + 1, alto, stats);
    }
}

//  QUICK SORT POR MUNICÍPIO (STRING) 
int particionar_municipio(RegistroFoco arr[], int baixo, int alto, Estatisticas* stats) {
    char pivo[100];
    strcpy(pivo, arr[alto].municipio);
    int i = baixo - 1;
    
    for (int j = baixo; j < alto; j++) {
        stats->comparacoes++;
        if (strcmp(arr[j].municipio, pivo) < 0) {
            i++;
            trocar(&arr[i], &arr[j], stats);
        }
    }
    trocar(&arr[i + 1], &arr[alto], stats);
    return i + 1;
}

void quicksort_municipio(RegistroFoco arr[], int baixo, int alto, Estatisticas* stats) {
    if (baixo < alto) {
        int pi = particionar_municipio(arr, baixo, alto, stats);
        quicksort_municipio(arr, baixo, pi - 1, stats);
        quicksort_municipio(arr, pi + 1, alto, stats);
    }
}

//  QUICK SORT POR DATA (STRING)    
// Converte YYYY-MM-DD HH:MM:SS para número comparável
long long data_para_numero(const char* data) {
    int ano, mes, dia, hora, min, seg;
    sscanf(data, "%d-%d-%d %d:%d:%d", &ano, &mes, &dia, &hora, &min, &seg);
    return (long long)ano * 10000000000LL + (long long)mes * 100000000LL + 
           (long long)dia * 1000000LL + (long long)hora * 10000LL + 
           (long long)min * 100LL + (long long)seg;
}

int particionar_data(RegistroFoco arr[], int baixo, int alto, Estatisticas* stats) {
    long long pivo = data_para_numero(arr[alto].data_pas);
    int i = baixo - 1;
    
    for (int j = baixo; j < alto; j++) {
        stats->comparacoes++;
        if (data_para_numero(arr[j].data_pas) < pivo) {
            i++;
            trocar(&arr[i], &arr[j], stats);
        }
    }
    trocar(&arr[i + 1], &arr[alto], stats);
    return i + 1;
}

void quicksort_data(RegistroFoco arr[], int baixo, int alto, Estatisticas* stats) {
    if (baixo < alto) {
        int pi = particionar_data(arr, baixo, alto, stats);
        quicksort_data(arr, baixo, pi - 1, stats);
        quicksort_data(arr, pi + 1, alto, stats);
    }
}

//  QUICK SORT POR BIOMA (STRING) 
int particionar_bioma(RegistroFoco arr[], int baixo, int alto, Estatisticas* stats) {
    char pivo[50];
    strcpy(pivo, arr[alto].bioma);
    int i = baixo - 1;
    
    for (int j = baixo; j < alto; j++) {
        stats->comparacoes++;
        if (strcmp(arr[j].bioma, pivo) < 0) {
            i++;
            trocar(&arr[i], &arr[j], stats);
        }
    }
    trocar(&arr[i + 1], &arr[alto], stats);
    return i + 1;
}

void quicksort_bioma(RegistroFoco arr[], int baixo, int alto, Estatisticas* stats) {
    if (baixo < alto) {
        int pi = particionar_bioma(arr, baixo, alto, stats);
        quicksort_bioma(arr, baixo, pi - 1, stats);
        quicksort_bioma(arr, pi + 1, alto, stats);
    }
}

//  QUICK SORT POR LATITUDE (FLOAT) 
int particionar_lat(RegistroFoco arr[], int baixo, int alto, Estatisticas* stats) {
    double pivo = arr[alto].lat;
    int i = baixo - 1;
    
    for (int j = baixo; j < alto; j++) {
        stats->comparacoes++;
        if (arr[j].lat < pivo) {
            i++;
            trocar(&arr[i], &arr[j], stats);
        }
    }
    trocar(&arr[i + 1], &arr[alto], stats);
    return i + 1;
}

void quicksort_lat(RegistroFoco arr[], int baixo, int alto, Estatisticas* stats) {
    if (baixo < alto) {
        int pi = particionar_lat(arr, baixo, alto, stats);
        quicksort_lat(arr, baixo, pi - 1, stats);
        quicksort_lat(arr, pi + 1, alto, stats);
    }
}

// FUNÇÕES AUXILIARES 
int ler_csv(const char* nome_arquivo, RegistroFoco** dados) {
    FILE* fp = fopen(nome_arquivo, "r");
    if (!fp) {
        printf("Erro ao abrir arquivo: %s\n", nome_arquivo);
        return 0;
    }
    
    char linha[500];
    fgets(linha, sizeof(linha), fp); // Pular cabeçalho
    
    int capacidade = 200;
    int tamanho = 0;
    *dados = (RegistroFoco*)malloc(capacidade * sizeof(RegistroFoco));
    
    while (fgets(linha, sizeof(linha), fp)) {
        if (tamanho >= capacidade) {
            capacidade *= 2;
            *dados = (RegistroFoco*)realloc(*dados, capacidade * sizeof(RegistroFoco));
        }
        
        // Remover espaços extras no início
        char* linha_limpa = linha;
        while (*linha_limpa == ' ') linha_limpa++;
        
        char* token;
        
        // id_bdq
        token = strtok(linha_limpa, ",");
        if (token) (*dados)[tamanho].id_bdq = atoll(token);
        
        // foco_id
        token = strtok(NULL, ",");
        if (token) {
            // Remover espaços
            while (*token == ' ') token++;
            strncpy((*dados)[tamanho].foco_id, token, 39);
            (*dados)[tamanho].foco_id[39] = '\0';
        }
        
        // lat
        token = strtok(NULL, ",");
        if (token) (*dados)[tamanho].lat = atof(token);
        
        // lon
        token = strtok(NULL, ",");
        if (token) (*dados)[tamanho].lon = atof(token);
        
        // data_pas
        token = strtok(NULL, ",");
        if (token) {
            while (*token == ' ') token++;
            strncpy((*dados)[tamanho].data_pas, token, 19);
            (*dados)[tamanho].data_pas[19] = '\0';
        }
        
        // pais
        token = strtok(NULL, ",");
        if (token) {
            while (*token == ' ') token++;
            strncpy((*dados)[tamanho].pais, token, 29);
            (*dados)[tamanho].pais[29] = '\0';
        }
        
        // estado
        token = strtok(NULL, ",");
        if (token) {
            while (*token == ' ') token++;
            strncpy((*dados)[tamanho].estado, token, 29);
            (*dados)[tamanho].estado[29] = '\0';
        }
        
        // municipio
        token = strtok(NULL, ",");
        if (token) {
            while (*token == ' ') token++;
            strncpy((*dados)[tamanho].municipio, token, 99);
            (*dados)[tamanho].municipio[99] = '\0';
        }
        
        // bioma
        token = strtok(NULL, "\n\r");
        if (token) {
            while (*token == ' ') token++;
            // Remover \n e \r do final
            int len = strlen(token);
            while (len > 0 && (token[len-1] == '\n' || token[len-1] == '\r' || token[len-1] == ' ')) {
                token[--len] = '\0';
            }
            strncpy((*dados)[tamanho].bioma, token, 49);
            (*dados)[tamanho].bioma[49] = '\0';
        }
        
        tamanho++;
    }
    
    fclose(fp);
    return tamanho;
}

void salvar_resultados(const char* nome_arquivo, RegistroFoco* dados, int tamanho) {
    FILE* fp = fopen(nome_arquivo, "w");
    if (!fp) return;
    
    // Cabeçalho CSV
    fprintf(fp, "id_bdq,foco_id,lat,lon,data_pas,pais,estado,municipio,bioma\n");
    
    // Dados ordenados
    for (int i = 0; i < tamanho; i++) {
        fprintf(fp, "%lld,%s,%.6f,%.6f,%s,%s,%s,%s,%s\n",
                dados[i].id_bdq, dados[i].foco_id, dados[i].lat, dados[i].lon,
                dados[i].data_pas, dados[i].pais, dados[i].estado, 
                dados[i].municipio, dados[i].bioma);
    }
    
    fclose(fp);
}

void salvar_estatisticas(const char* nome_arquivo, const char* criterio, Estatisticas stats, int total_registros) {
    FILE* fp = fopen(nome_arquivo, "w");
    if (!fp) return;
    
    fprintf(fp, "=== ESTATÍSTICAS DA ORDENAÇÃO ===\n\n");
    fprintf(fp, "Critério: %s\n", criterio);
    fprintf(fp, "Total de registros: %d\n", total_registros);
    fprintf(fp, "Comparações: %d\n", stats.comparacoes);
    fprintf(fp, "Trocas: %d\n", stats.trocas);
    fprintf(fp, "Tempo de execução: %.6f segundos\n", stats.tempo_execucao);
    
    fclose(fp);
}

// ============ MAIN 
int main() {
    SetConsoleOutputCP(65001);
    printf("=== QUICK SORT - FOCOS DE INCÊNDIO ALAGOAS 2023 ===\n\n");
    
    // 1. Ler dados do CSV
    const char* arquivo_csv = "focos_br_al_ref_2023.csv";
    RegistroFoco* dados = NULL;
    int tamanho = ler_csv(arquivo_csv, &dados);
    
    if (tamanho == 0) {
        printf("Erro ao carregar dados ou arquivo vazio!\n");
        return 1;
    }
    
    printf("%d registros carregados!\n", tamanho);
    
    // 2. Menu de ordenação
    int opcao;
    printf("\n=== ESCOLHA O CRITÉRIO DE ORDENAÇÃO ===\n");
    printf("1 - ID (numérico crescente)\n");
    printf("2 - Município (alfabética)\n");
    printf("3 - Data (cronológica)\n");
    printf("4 - Bioma (alfabética)\n");
    printf("5 - Latitude (crescente)\n");
    printf("Opção: ");
    scanf("%d", &opcao);
    
    // 3. Fazer uma cópia dos dados originais
    RegistroFoco* dados_ordenados = (RegistroFoco*)malloc(tamanho * sizeof(RegistroFoco));
    memcpy(dados_ordenados, dados, tamanho * sizeof(RegistroFoco));
    
    // 4. Executar ordenação escolhida
    Estatisticas stats = {0, 0, 0.0};
    clock_t inicio = clock();
    
    const char* nome_criterio = "";
    
    switch(opcao) {
        case 1:
            quicksort_id(dados_ordenados, 0, tamanho - 1, &stats);
            nome_criterio = "ID";
            break;
        case 2:
            quicksort_municipio(dados_ordenados, 0, tamanho - 1, &stats);
            nome_criterio = "MUNICÍPIO";
            break;
        case 3:
            quicksort_data(dados_ordenados, 0, tamanho - 1, &stats);
            nome_criterio = "DATA";
            break;
        case 4:
            quicksort_bioma(dados_ordenados, 0, tamanho - 1, &stats);
            nome_criterio = "BIOMA";
            break;
        case 5:
            quicksort_lat(dados_ordenados, 0, tamanho - 1, &stats);
            nome_criterio = "LATITUDE";
            break;
        default:
            printf("Opção inválida!\n");
            free(dados);
            free(dados_ordenados);
            return 1;
    }
    
    stats.tempo_execucao = (double)(clock() - inicio) / CLOCKS_PER_SEC;
    
    // Salvar apenas um arquivo CSV ordenado
    salvar_resultados("dados_ordenados.csv", dados_ordenados, tamanho);
    
    // Salvar estatísticas em arquivo separado
    salvar_estatisticas("estatisticas.txt", nome_criterio, stats, tamanho);
    
    
    printf("\nArquivos gerados:\n");
    printf("  - focos_ordenados.csv \n");
    printf("  - estatisticas.txt \n");
    
    // 6. Liberar memória
    free(dados);
    free(dados_ordenados);
    
    return 0;
}

