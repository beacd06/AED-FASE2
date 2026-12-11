#ifndef FUNC_AUX_H
#define FUNC_AUX_H
#include <stdio.h>
#include "healkristin.h"
#include "tasks.h"


int preencher_tl(FILE *fp2, ligacoes *tabela, int nr_cidadess);
int preencher_tc(FILE *fp3, coordenadas *tabela, int nr_cidadess, int xmax, int ymax);
int preencher_grafo(coordenadas *pos, int nr_cidades, no **clusters_head, Aresta* vetor_arestas);
int comparar2(const void *a, const void *b);
int comparar1(const void *a, const void *b);
int UFfind(ligacoes *tabela, int i);
void UFunion(ligacoes *tabela, int raiz1, int raiz2);
double calc_dist (coordenadas *pos, int cid1, int cid2);
double dmin_inicial(int cidref, int nr_rotas, Aresta *rotas, coordenadas *pos, Caminho *rota_final, int *nr_caminhos);


#endif