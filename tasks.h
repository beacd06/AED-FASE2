#ifndef TASKS_H
#define TASKS_H 
#include <stdio.h>
#include "healkristin.h"


void task2(ligacoes *tabela, FILE *f_saida, int nr_cid, int nr_clusters, no **clusters_head, no **clusters_cauda, int *ordem_clusters);
int task3(coordenadas *pos, int nr_cidades, ligacoes *mapa, int cidref, no **clusters_head);
int task4(coordenadas *pos, int nr_cidades, ligacoes *mapa, int cidref, no **clusters_head, int nr_clusters, int *dMinCluster);
int preencher_grafo(coordenadas *pos, int nr_cidades, no **clusters_head, Aresta* vetor_arestas);
int comparar2(const void *a, const void *b);
int comparar1(const void *a, const void *b);
int UFfind(ligacoes *tabela, int i);
void UFunion(ligacoes *tabela, int raiz1, int raiz2);
Aresta* task5(coordenadas *pos, int nr_cidades, ligacoes *mapa, Aresta* vetor_aresta, int nr_arestas, int *quant_cabo, double *total_cabo);
double calc_dist (coordenadas *pos, int cid1, int cid2);

void task6(int i, int nr_reparacoes, double *d_min, int cidref, int cid_atual,int *visitadas, int nr_rotas, double d_atual, Aresta *rotas,ligacoes *mapa, coordenadas *pos, Caminho *rota_final,Caminho *rota_atual, int *nr_caminhos,double *d_volta_min, double *min_entrada);

#endif