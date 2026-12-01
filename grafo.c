/*******************************************
 * Implementação de biblioteca para grafos.
 *
 * Algoritmos em Grafos e Otimização
 * Departamento de Informática - UFPR
 * prof. Guilherme Derenievicz
 *******************************************/

#include "grafo.h"
#include <stdio.h>
#include <stdlib.h>

//---------------------------------------------------------
// getters:

int vertice_id(vertice v) {
  return v->id;
};
lista fronteira(vertice v) {
  return v->fronteira;
};
int aresta_id(aresta e) {
  return e->id;
};
vertice vertice_u(aresta e) {
  return e->u;
};
vertice vertice_v(aresta e) {
  return e->v;
};
lista vertices(grafo G) {
  return G->vertices;
};
lista arestas(grafo G) {
  return G->arestas;
};
int peso(aresta e) {
	return e->peso;
}
char *string(vertice v) {
	return v->string;
}

//---------------------------------------------------------
// funcoes para construcao/desconstrucao do grafo:

// cria grafo vazio e o retorna
grafo cria_grafo() {
    grafo G = (grafo) malloc(sizeof(t_grafo));
    if (!G)
        exit(_ERRO_MALLOC_);
    G->vertices = cria_lista();
    G->arestas = cria_lista();
    return G;
}

void __destruir_lista(lista L) {
    while(!vazio(L)) desempilha(L);
    free(L);
}

// destroi grafo G (desaloca toda a memoria)
void destroi_grafo(grafo G) {
    while(!vazio(arestas(G))) {
        aresta primeiraAresta = (aresta) topo(arestas(G));
        remove_aresta(primeiraAresta->id, G);
    }

    while(!vazio(vertices(G))) {
        vertice primeiroVertice = (vertice) topo(vertices(G));
        __destruir_lista(primeiroVertice->fronteira);
        remove_vertice(primeiroVertice->id, G);
    }

    __destruir_lista(arestas(G));
    __destruir_lista(vertices(G));
    free(G);
}

// cria novo vertice com id <id> e adiciona ao grafo G
vertice __cria_vertice(int id, char string[]) {
    vertice novoVertice = (vertice) malloc(sizeof(struct t_vertice));

    if (!novoVertice)
        exit(_ERRO_MALLOC_);

    novoVertice->id = id;
    strcpy(novoVertice->string, string);     //novoVertice->string = string;
    novoVertice->fronteira = cria_lista();
		
    return novoVertice;
}

void adiciona_vertice(int id, char string[], grafo G) {
    lista verticesGrafo = vertices(G);
    vertice novoVertice = __cria_vertice(id, string);

    empilha(
        (void_f_obj) novoVertice,
        verticesGrafo
    );
}

// remove vertice com id <id> do grafo G e o destroi
// [deve remover e destruir tambem as arestas incidentes]
void remove_vertice(int id, grafo G) {
    lista verticesGrafo = vertices(G);

    obj objeto = remove_chave(id, verticesGrafo, (int_f_obj)vertice_id);
    if (objeto) free(objeto);
}

// Criar aresta
aresta __cria_aresta(int id, vertice u, vertice d, int p) {
    aresta novaAresta = (aresta) malloc(sizeof(struct t_aresta));

    if (!novaAresta)
        exit(_ERRO_MALLOC_);

    novaAresta->id = id;
    novaAresta->u = u;
    novaAresta->v = d;
    novaAresta->peso = p;

    return novaAresta;
}

// cria aresta com id <id> incidente a vertices com
// ids <u_id> e <v_id> e adiciona ao grafo G
void adiciona_aresta(int id, int u_id, int v_id, grafo G, int p) {
    lista arestasGrafo = arestas(G);

    vertice verticeU = busca_chave(u_id, vertices(G), (int_f_obj)vertice_id);
    vertice verticeV = busca_chave(v_id, vertices(G), (int_f_obj)vertice_id);

    if (!verticeU || !verticeV) {
        printf("ERRO: Aresta não achou os vertices: (%d, %d)\n", u_id, v_id);
        return;
    }

    aresta novaAresta = __cria_aresta(id, verticeU, verticeV, p);

    empilha((void_f_obj) novaAresta, arestasGrafo);
    empilha((void_f_obj) novaAresta, verticeU->fronteira);
    empilha((void_f_obj) novaAresta, verticeV->fronteira);
}

// remove aresta com id <id> do grafo G e a destroi
void remove_aresta(int id, grafo G) {
    lista arestasGrafo = arestas(G);
    obj objeto = remove_chave(id, arestasGrafo, (int_f_obj)aresta_id);
    if (objeto) free(objeto);
}

//---------------------------------------------------------
// funcoes para operacoes com o grafo pronto:

// calcula e devolve o grau do vertice v
int grau(vertice v) {
    int d_v = 0;
    for (no n = primeiro_no(fronteira(v)); n; n = proximo(n))
        ++d_v;
    return d_v;
}

// imprime o grafo G
void imprime_grafo(grafo G) {
    printf("\nVertices: <id> - [grau]( <fronteira> )");
    printf("\nVertices: ");
    imprime_lista(vertices(G), (void_f_obj) imprime_vertice);
    printf("\nArestas: <id>:{u,v}(peso)[soma dos graus]");
    printf("\nArestas: ");
    imprime_lista(arestas(G), (void_f_obj) imprime_aresta);
    printf("\n");
}

// imprime o vertice v
void imprime_vertice(vertice v) {
    printf("\n\t%d - [%d](", vertice_id(v), grau(v));
    imprime_lista(fronteira(v), (void_f_obj) imprime_aresta);
    printf(")");
}

// imprime a aresta e
void imprime_aresta(aresta e) {
    vertice verticeU = vertice_u(e);
    vertice verticeV = vertice_v(e);

    int u_id = vertice_id(verticeU);
    int v_id = vertice_id(verticeV);

    printf("\n\t\t%d:{%d,%d}(%d)[%d]",
           aresta_id(e),
           u_id, v_id,
           e->peso,
           (grau(verticeU) + grau(verticeV))
          );
}
