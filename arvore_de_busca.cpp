//arvores de busca
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

struct no {	//declaracao da estrutura do no
	int numero;
	struct no *esquerda;
	struct no *direita;
};

//funcao que insere um no na arvore
struct no *inserir(struct no *raiz, int numero) {
	//caso facil: arvore vazia
	if (raiz == NULL) {
		struct no *novoNo = (struct no *) malloc(sizeof(struct no));
		novoNo -> numero = numero;
		novoNo -> esquerda = NULL;
		novoNo -> direita = NULL;
		return novoNo;
	}
	//caso dificil: arvore NAO vazia
	if (numero < raiz -> numero) {
		raiz -> esquerda = inserir(raiz -> esquerda, numero);
	} else {
		raiz -> direita = inserir(raiz -> direita, numero);
	}
	
	return raiz;
}

//funcao que procura um numero na arvore
int contador = 0;

void procurar(struct no *raiz, int numero) {
	//caso MUITO facil: arvore vazia
	if (raiz == NULL) {
		printf("nao achei ! \n");
		contador = 0;
		return;
	}
	
	//caso facil: dei a sorte de estar procurando o numero da raiz
	if (numero == raiz -> numero) {
		printf("achei ! Em %d tentativas\n", contador);
		contador = 0;
		return;
	}
	
	//caso dificil: o numero procurado NAO esta na raiz
	contador++;
	if (numero < raiz -> numero) {
		procurar(raiz -> esquerda, numero);
	} else {
		procurar(raiz -> direita, numero);
	}
}

//funcao que navega a arvore em ordem
void navegarEmOrdem(struct no *raiz) {
	if(raiz == NULL) return;
	
	navegarEmOrdem(raiz -> esquerda);
	printf("%d, ", raiz -> numero);
	navegarEmOrdem(raiz -> direita);
}

//funcao principal de execucao do programa
int main() {
	//declaracao de variaveis
	struct no *raiz = NULL;
	int i = 0;
	int numero = 0;
	
	//inicializacao da aleatoriedade
	time_t t;
	srand(time(&t));
	
	//construcao da arvore
	int quantidade = 10;
	for (i = 0 ; i < quantidade ; i++) {
		raiz = inserir(raiz, ((quantidade * rand()) % (quantidade - 1)));
	}	
	
	//realizacao de buscas
	do {
		printf("digite um numero: ");
		scanf("%d", &numero);
		procurar(raiz, numero);
	} while (numero != -99);
	
	//impressao ordenada
	navegarEmOrdem(raiz);
}
