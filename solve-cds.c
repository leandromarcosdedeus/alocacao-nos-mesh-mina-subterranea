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

int verificaConectividade(Grafo g)
{
    int matriz_aux[g.n][g.n];

    for(int i =0; i < g.n; i++){
        for(int j = 0; j < g.n; j++){
            matriz_aux[i][j] = g.adj[i][j];
        }
    }

    //pra verificar alteração na matriz
    int mudou = 1;

    while(mudou)
    {
        mudou = 0;
        for(int i = 0; i < g.n; i++){
            for(int j = 0; j < g.n; j++){
                                   
                if(matriz_aux[i][j] == 1){

                for(int k = 0; k < g.n; k++){
                        if(matriz_aux[j][k] == 1 && matriz_aux[i][k] == 0){
                            matriz_aux[i][k] = 1;
                            mudou = 1;
                        }
                    }
                }
            }
        }

    
        }

        for(int i = 0; i < g.n; i++){
            for(int j = 0; j < g.n; j++){
                if(i != j && matriz_aux[i][j] == 0){
                    return 0;
                }
            }
        }
        return 1;
}

void heuristicaCDS(Grafo g)
{
    int estados[g.n];
    int nCobertos = g.n;
    int vetorAux[g.n];
    //colocando pesos na semente
    for(int i = 0;i < g.n; i++)
    {
        vetorAux[i] = 0;
        for(int j = 0; j < g.n; j++)
        {
            if(g.adj[i][j] == 1){
                vetorAux[i] = vetorAux[i] + 1;
            }
        }
    }

    int semente = 0;
    //escolhendo a semente
    for(int i = 0; i < g.n; i++){
        if(vetorAux[i] > vetorAux[semente]){
            semente = i; 
        }
    }

    for(int i = 0; i < g.n; i++){
        estados[i] = 0;
    }
    estados[semente] = 2;
    nCobertos--;


   for(int i = 0; i < g.n; i++){
    if(g.adj[semente][i] == 1 && estados[i] == 0){
       estados[i] = 1;
       nCobertos--;
    }
    }


    //melhor cand, cand cds, cobrir vizihos do cand
    while(nCobertos > 0){

    }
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

    fclose(arquivo);


    g.adj = malloc(g.n * sizeof(int *));

    //preenchendo matriz de adj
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

    if(verificaConectividade(g) == 1){
        printf("Grafo conex");
        heuristicaCDS(g);
    }else{
        printf("desc");
    }
}