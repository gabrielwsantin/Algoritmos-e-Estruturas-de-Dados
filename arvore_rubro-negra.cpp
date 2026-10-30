//programa que implementa uma arvore rubro-negra
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//declaracao da estrutura do no
struct no {
	int numero;
	struct no *esquerda;
	struct no *direita;
	int vermelho;
};

//funcao que executa uma rotacao a esquerda
struct no *rotacionarEsquerda(struct no *raizVelha) {
	
	//correcao dos ponteiros
	struct no *raizNova = raizVelha -> direita;
	raizVelha -> direita = raizNova -> esquerda;
	raizNova -> esquerda = raizVelha;
	//correcao das cores
	raizNova -> vermelho = raizVelha -> vermelho;
	raizVelha -> vermelho = 1;
	//retorno da raiz nova
	return raizNova;
}

struct no *rotacionarDireita(struct no *raizVelha) {
	
	//correcao dos ponteiros
	struct no *raizNova = raizVelha -> esquerda;
	raizVelha -> esquerda = raizNova -> direita;
	raizNova -> direita = raizVelha;
	//correcao das cores
	raizNova -> vermelho = raizVelha -> vermelho;
	raizVelha -> vermelho = 1;
	//retorno da raiz nova
	return raizNova;
}

//funcao que executa a subida do vermelho
void subirVermelho(struct no *raiz) {
	raiz -> vermelho = 1;
	raiz -> esquerda -> vermelho = 0;
	raiz -> direita -> vermelho = 0;
}

//funcao que avalia a cor do no
int isVermelho(struct no *raiz) {
	if (raiz == NULL) return 0;
	return raiz -> vermelho;
}

//funcao que insere um no na arvore
struct no *inserir(struct no *raiz, int numero) {
	//cenario facil: arvore vazia
	if (raiz == NULL) {
		struct no *novoNo = (struct no *) malloc(sizeof(struct no));
		novoNo -> numero = numero;
		novoNo -> esquerda = NULL;
		novoNo -> direita = NULL;
		novoNo -> vermelho = 1;
		return novoNo;
	}
	
	//cenario dificil: arvore NAO vazia
	if (numero < raiz -> numero) {
		raiz -> esquerda = inserir(raiz -> esquerda, numero);
	} else {
		raiz -> direita = inserir(raiz -> direita, numero);
	}
	
	//correcoes de balanceamento
	if ((! isVermelho(raiz -> esquerda)) && (isVermelho(raiz -> direita))) {
		raiz = rotacionarEsquerda(raiz);
		
	}
	if ((isVermelho(raiz -> esquerda)) && (isVermelho(raiz -> esquerda -> esquerda))) {
		raiz = rotacionarDireita(raiz);
		
	}
	if ((isVermelho(raiz -> esquerda)) && (isVermelho(raiz -> direita))) {
		subirVermelho(raiz);
		
	}
	
	return raiz;
}

//funcao que imprime a arvore
void imprimir(struct no *raiz, char *indentacao) {
	if (raiz == NULL) return;
	
	printf("%s%d\n", indentacao, raiz -> numero);
	
	char *temp = (char *) malloc (1024 *sizeof(char));
	strcpy(temp, indentacao);
	strcat(temp, "---");
	
	imprimir(raiz -> esquerda, temp);
	imprimir(raiz -> direita, temp);
}

//funcao principal de execucao do programa
int main() {
	//declaracao de variaveis
	struct no *raiz = NULL;
	int i = 0;
	
	//construcao da arvore
	for (i = 0 ; i < 10 ; i++) {
		raiz = inserir(raiz, i);
	}
	raiz -> vermelho = 0;
	
	//impressao da arvore
	imprimir(raiz, "");
}


