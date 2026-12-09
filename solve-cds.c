#include <stdio.h>
#include <stdlib.h>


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

    int n;
    fscanf(arquivo, "%d", &n);
    printf("%d", n);

    fclose(arquivo);
}