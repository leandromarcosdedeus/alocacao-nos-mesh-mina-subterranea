#include <stdio.h>
#include <stdlib.h>

typedef struct{
    int n;
    char **nomes;
    double **matriz;
    int **adj;

} Grafo;


Grafo lerGrafo(FILE *arquivo)
{
    Grafo g;
    fscanf(arquivo, "%d", &g.n);

    g.nomes = malloc(g.n * sizeof(char *));
    g.matriz = malloc(g.n * sizeof(double *));

    int id;

    for(int i = 0;i < g.n; i++)
    {
        g.nomes[i] = malloc(100 * sizeof(char));
        fscanf(arquivo, "%d %99s", &id, g.nomes[i]);
    
    }

    for(int i = 0; i < g.n; i++)
    {
        g.matriz[i] = malloc(g.n * sizeof(double));
        for(int j = 0; j < g.n; j++){
            //pra garantir que é double
            fscanf(arquivo, "%lf", &g.matriz[i][j]);
        }
    }
    return g;
}

int main(int argc, char **argv)
{
    char *strEntrada;
    char *strSaida;
    double limiteAlcance;
    
    if(argc != 4)
    {
        printf("\nErro de Sintaxe\n");
        printf("Usar: ./solve-cds.bin <arq-dist> <limite> <arq-saida.dot>\n\n");
        exit(1);
    }

    strEntrada = argv[1];
    limiteAlcance = atof(argv[2]);
    strSaida = argv[3];

    FILE *arquivo = fopen(strEntrada, "r");
    if(arquivo == NULL){
        printf("\nErro ao abrir arquivo\n");
        exit(1);
    }

    Grafo g = lerGrafo(arquivo);

    printf("%s", g.nomes[1]);
   // printf("%s", g.nomes[0]);
    fclose(arquivo);


    g.adj = malloc(g.n * sizeof(int *));

    for(int i = 0;i < g.n; i++)
    {
        g.adj[i] = malloc(g.n * sizeof(int));

        for(int j = 0; j < g.n; j++)
        {
            if(i != j && g.matriz[i][j] <= limiteAlcance)
            {
                g.adj[i][j] = 1;
            }else{
                g.adj[i][j] = 0;
            }
        }
    }
}