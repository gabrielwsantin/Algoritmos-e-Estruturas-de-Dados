// programa que implementa um grafo

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// declaracao de constantes 

#define QTD_VERTICES 4

// funcao que constroi o grafo

void construir(int matrizAdjacencias[QTD_VERTICES][QTD_VERTICES], int aleatorio) {
	int adjacencia = 0;
	int i = 0;
	int j = 0;
	char *leitor = (char *) malloc (1024 * sizeof(char));
	
	for (i = 0; i < (QTD_VERTICES - 1) ; i++) { //penultimo
		for (j = (i + 1) ; j < QTD_VERTICES ; j++) {
			if (aleatorio) {
				adjacencia = (rand() % 2);
			} else {
				printf("digite <s> se %d for adjacente ao %d: ", i, j);
				scanf("%s", leitor);
				adjacencia = (strcmp(leitor, "s") == 0);
			}
			matrizAdjacencias[i][j] = adjacencia;
			matrizAdjacencias[j][i] = adjacencia;
		}
	}
}

// funcao que imprime o grafo na tela

void imprimir(int matrizAdjacencias[QTD_VERTICES][QTD_VERTICES]) {
	int i = 0;
	int j = 0;
	
	printf("Vertice \t Vizinhanca\n");
	for (i = 0 ; i < QTD_VERTICES ; i++) {
		printf("%d \t\t", i);
		for (j = 0 ; j < QTD_VERTICES ; j++) {
			if (matrizAdjacencias[i][j]) {
				printf("%d, ", j);
			}
		}
		printf("\n");
	}
}

//funcao que procura o vertice que tem maior grau

void procuraMaiorGrau(int matrizAdjacencias[QTD_VERTICES][QTD_VERTICES]) {
	int i = 0;
	int j = 0;
	int contador = 0;
	int maiorGrau = 0;
	int vertice = 0;
	
	for (i = 0 ; i < QTD_VERTICES ; i++) {
		contador = 0;
		
		for(j = 0; j < QTD_VERTICES ; j++) {
			if(matrizAdjacencias[i][j]) {
				contador++;
			}
			if (contador > maiorGrau) {
				vertice = i;
				maiorGrau = contador;
			}
		}
	}
	printf("O vertice mais popular e %d com grau %d\n", vertice, maiorGrau);
}

// funcao que executa o programa

int main() {
	//declaracao de variaveis
	int grafo[QTD_VERTICES][QTD_VERTICES];
	int i;
	int j;
	
	//inicializacao da aleatoriedade
	time_t t;
	srand(time(&t));
	
	//limpeza do grafo
	for (i = 0 ; i < QTD_VERTICES ; i++) {
		for (j = 0 ; j < QTD_VERTICES ; j++) {
			grafo[i][j] = 0;
		}
	}
	//construcao
	construir(grafo, 0);
	
	//impressao
	imprimir(grafo);
	
	//descobertado maior grau
	procuraMaiorGrau(grafo);
}
