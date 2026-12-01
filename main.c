/*******************************************
 * Leitura e impressao de grafos.
 *
 * Algoritmos em Grafos e Otimização
 * Departamento de Informática - UFPR
 * prof. Guilherme Derenievicz
 *******************************************/

#include "grafo.h"
#include "lista.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_FRAG 1000

int overlap (char *s, char *t) {
	int tams, tamt, n;
	
	tams = strlen(s);
	tamt = strlen(t);
	
	// A quantidade de caracteres contados deve ser igual a da string menor
	if (tams < tamt) {
		n = tams;
	}	else {
		n = tamt;
	}
	
	for (n; n>0; n--) {
		if (!strncmp(&s[abs(tams-n)], t, n)) {
			return n;	
		}
	}	
	return 0;
}

// Remove strings contidas uma na outra, caso sejam iguais só remove uma
int remove_contidos(char frag[][TAM_STR], int n) {
	int removido[n+1]; // Vetor que marca quais strings devem ser removidas
	int novo_n;
	
	novo_n = 0;
	// Preenche vetor de removidos com 0
	for (int i = 0; i < n; i++) {
		removido[i] = 0;
	}
	
	// Verifica se a string i deve ser removida, comparando com as outras j strings
	for (int i = 0; i < n; i++) {
		for (int j = 0; j < n; j++) {
			if ((i == j) || (removido[j] != 0)) {
				continue;
			}
			// i só está contido em j se for menor ou igual
			if ((strstr(frag[j], frag[i])) && // Se i está contido em j e
					(strlen(frag[j]) > strlen(frag[i]) || // se max(j,i) = j ou
				j < i)) { // se forem de tamanho igual retira a de maior indice, vai entrar nesse if depois
					 
				removido[i] = 1;			
				break;			
			}
		}
	}	
	
	/*
	* Verifica qual precisa ser removido e "guarda" seu indice
	* na próxima vez que encontra um que não precisa ser removido, 
	* sobreescreve sobre ultimo que precisa ser removido
	*/
	for (int i = 0; i < n; i++) {
		if (!removido[i]) {
			if (novo_n != i) {
				strcpy(frag[novo_n], frag[i]);
			}
			novo_n++;
		}
	}
	return novo_n;
}

int fecha_ciclo(int prox[], int u, int v) {
	int atual;
	
	atual = v;
	// Verifica se o u já está na lista de próximos
	while (atual) {
		if (atual == u) {
			return 1;
		}
		atual = prox[atual];
	}
	return 0;
}

void guloso_por_aresta(grafo G, int n) {
	int prox[n+1]; // Strings vão de 1 a n
	int ant[n+1];
	int u_id, v_id, ov, melhor_peso, inicio, tam;
	vertice u, v;
	aresta e, melhor;
	
	if (n == 0) {
		return;
	}
	
	for (int i = 0; i <= n; i++) {
		prox[i] = 0;
		ant[i] = 0;
	}
	
	// Procura sempre a melhor aresta que não foi selecionada ainda
	for (int k = 0; k < n-1; k++) {
		melhor = NULL;
		
		// Passa por todas as arestas de procurando a melhor valida
		for (no node = primeiro_no(arestas(G)); node; node = proximo(node)) {
			e = (aresta) conteudo(node);
			u_id = vertice_id(vertice_u(e));
			v_id = vertice_id(vertice_v(e));
			
			// ignora arestas de v0
			if (u_id == 0 || v_id == 0) {
				continue;
			}
			// Se u já tem sucessor ou v ja tem antecessor 
			// (não seleciona mesma aresta)
			if (prox[u_id] || ant[v_id]) {
				continue;
			}
			// Se fecha um ciclo não é valida
			if (fecha_ciclo(prox, u_id, v_id)) {
				continue;
			}
			
			// Encontrou melhor aresta
			if (melhor == NULL || peso(e) < melhor_peso) {
				melhor_peso = peso(e);
				melhor = e;
			}
		}
		// Escolhe a aresta
		u_id = vertice_id(vertice_u(melhor));
		v_id = vertice_id(vertice_v(melhor));
		// sucessor de u é v
		prox[u_id] = v_id;
		// antecessor de v é u
		ant[v_id] = u_id;
	}	
	
	
	// O inicio do caminho é o unico vértice sem antecessor
	inicio = 1; // vertice v0 não conta
	while (ant[inicio]) {
		inicio++;
	}
	
	printf("Caminho encontrado (ids dos vértices): ");
	for (int i = inicio; i; i = prox[i]) { // Acaba quando prox for 0 (final)
		printf("%d ", i);
	}
	printf("\n");
	
	// Monta a superstring
	v = busca_chave(inicio, vertices(G), (int_f_obj)vertice_id);
	tam = strlen(string(v));
	printf("Superstring: %s", string(v));
	
	for (int i = inicio; prox[i]; i = prox[i]) {
		u = busca_chave(i, vertices(G), (int_f_obj)vertice_id);
		v = busca_chave(prox[i], vertices(G), (int_f_obj)vertice_id);
		ov = overlap(string(u), string(v));
		printf("%s",string(v) + ov); // Imprime a string a partir da posição ov
		tam += strlen(string(v)) - ov;
	}
	printf("\nTamanho: %d\n", tam);
}

int main() {
	int id_arestas, qntd_fragmentos, p;
	char frag[MAX_FRAG][TAM_STR]; // Vetor de strings 
	
	// lê os fragmentos (strings)
	qntd_fragmentos = 0;
	while (qntd_fragmentos < MAX_FRAG && 
				scanf("%100s", frag[qntd_fragmentos]) == 1) {
		qntd_fragmentos++;
	}
	
	/* 
	* Remove strings que estejam contidas dentro de outra
	* p.ex., ACG dentro de TC(ACG)A
	*/
	qntd_fragmentos = remove_contidos(frag, qntd_fragmentos);
	
	// cria grafo vazio
	grafo G = cria_grafo();
	// Cria vértice v0
	adiciona_vertice(0, "v0", G);	
	// Adiciona um vértice para cada string
	for (int i = 0; i < qntd_fragmentos; i++) {
		adiciona_vertice(i+1, frag[i], G);
	}
	
	id_arestas = 0;
	for (int i = 0; i < qntd_fragmentos; i++) {
		// v0 -> fragmento i
		adiciona_aresta(id_arestas, 0, i+1, G, 0);
		id_arestas++;
		
		// Cria as arestas do vértice i para todos os outros vértices j
		for (int j = 0; j < qntd_fragmentos; j++) {
			if (i != j) {
				p = strlen(frag[i]) - overlap(frag[i], frag[j]);
				adiciona_aresta(id_arestas, i+1, j+1, G, p);
				id_arestas++;
			}
		}
	}
	
	
	printf("\n~~~~~~~~// Grafo Original //~~~~~~~~\n");
	//imprime_grafo(G);

	printf("\n~~~~~~~~~~~~~// Guloso //~~~~~~~~~~~~~\n\n");
	clock_t inicio, fim;
	double tempo;
	
	inicio = clock();
	guloso_por_aresta(G, qntd_fragmentos);
	fim = clock();
	
	tempo = (double)(fim - inicio) / CLOCKS_PER_SEC;

	printf("Tempo de execução: %f segundos\n", tempo);
	
	destroi_grafo(G);

	return 0;
}
