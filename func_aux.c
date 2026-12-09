#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "healkristin.h"
#include "tasks.h"
#include "func_aux.h"



/*
 * Nome: preencher_tl
 * Descricao: preenche a tabela das ligacoes com uso do weigthed quick union com path compresion atribuindo um pai a cada cidade
 * e calcular simultaneamente o numero de clusters
 * Argumentos:
 *   - FILE *f_saida: ponteiro para o ficheiro de saida criado no main
 *   - ligacoes *tabela: Array de estruturas que guarda as os pais de cada cidade 
 *   - int nr_cidadess: Número total de cidades no sistema
 * Retorno: int nr_clusters
 */
int preencher_tl(FILE *fp2, ligacoes *tabela, int nr_cidadess){  //preenche a tabela das ligações

    for (int i = 0; i <= nr_cidadess; i++){ //inicializa a tabela
        tabela[i].pai = i;
        tabela[i].sz = 1;
    }

    int p=0;
    int q=0;
    int i,j,t,x;

    int nr_clusters = nr_cidadess;
        while (fscanf(fp2, "%d %d", &p, &q) == 2){

            for (i = p; i!=tabela[i].pai; i = tabela[i].pai); // sobe na árvore até ao pai de p
            for (j = q; j != tabela[j].pai; j = tabela[j].pai); //sobe na árvore até o pai de q

            if (i == j) continue; //se já tiverem o mesmo pai é porque já estão conectados, avançamos
            nr_clusters --;
        if(tabela[i].sz < tabela[j].sz){ //aplica o weigthed, verifica qual o caminho mais comprido e troca pais se for necessário

            tabela[i].pai = j;
            tabela[j].sz += tabela[i].sz;
            t = j;

        }else{ //caso seja ao contrário

            tabela[j].pai = i;
            tabela[i].sz += tabela[j].sz;
            t = i;
        }
        for(i=p; i != tabela[i].pai; i=x) { //aplica o path compresion, ignora as ligações diretas 
            x = tabela[i].pai;
            tabela[i].pai=t;
            //enquanto i não for o proprio pai, continua para o de cima
        }
        for(j=q; j!=tabela[j].pai; j=x){
            x =tabela[j].pai;
            tabela[j].pai = t;
        }

    }
    
    return nr_clusters;
}

/*
 * Nome: preencher_tc
 * Descricaoo: Guarda as coordenadas no ficheiro .map numa estrutura previamente criada
 * Argumentos:
 *   - FILE *fp3: file .map onde se faz a verificação se as coordenadas de cada cidade estãod entro do limite máximo definido
 *   - coordenadas *tabela: Estrutura onde guardamos as coordenadas
 *   - int cidref: cidade de referencia lida do .quests
 *   - int xmax: limite máximo definido para o eixo x
 *   - int ymax: limite máximo definido para o eixo y
 * Retorno: 1(se as coordenadas da cidade não estiverem dentro do limite das coordenadas); 0(se todas as coordenadas estiverme dentro do limite)
 */
int preencher_tc(FILE *fp3, coordenadas *tabela, int nr_cidadess, int xmax, int ymax){  
    
    int cid = 0;//cidade a ser lida

    for (int i =0; i<= nr_cidadess; i++){//incialização a zero
        tabela[i].x = 0;
        tabela[i].y = 0;
    }

    for(int i =1; i<= nr_cidadess; i++){
        if(fscanf(fp3,"%d %d %d", &cid, &tabela[i].x, &tabela[i].y)==3){
            if(tabela[i].x > xmax || tabela[i].y>ymax || tabela[i].x < 0 || tabela[i].y < 0 || cid > nr_cidadess || cid < 1){ //verifica se a cidade é válida
                return 1;
            }
        }else{
            return 1; 
        };        
    }
    return 0;
}

 /* Nome: task5
 * Descricao: Calcula a cidade mais próxima do cluster da cidade de referencia
 * Argumentos:
 *   - coordenadas *pos: Array de estruturas que guarda as coordenadas de cada cidade
 *   - int nr_cidades: Numero total de cidades
 *   - ligacoes *mapa: Array de estruturas das ligacoes com o weighted union com path compression
 *   - int cidref: cidade de referencia lida do .quests
 *   - no **clusters_head: vetor que guarda os ponteiros head de cada lista de clusters
 *   - int nr_clsuters: numero de clusters calculado em outra função
 *   - int *dMinCluster : guarda a distancia minima de cada cluster apos a calcular
 * Retorno: cidmin - cidade com distancia minima do cluster da cidade de referencia 
 */

int preencher_grafo(coordenadas *pos, int nr_cidades, no **clusters_head, Aresta* vetor_arestas){
  
    int nr_arestas = 0;

    // Percorrer todos os pares de clusters (i e j)
    for (int i = 1; i <= nr_cidades; i++) {
        if (clusters_head[i] == NULL) continue; // avanca ate estar na raiz do cluster i
    
        for (int j = i + 1; j <= nr_cidades; j++) {
            if (clusters_head[j] == NULL) continue; // avanca ate estar na raiz do cluster j
        
            double d_min_par = INFINITY; //para guardar a distancia minima 
            int melhor_cid_i = -1;
            int melhor_cid_j = -1;
        
            //calculamos a distancia de todas as cidades do cluster j ao cluster i
            for (no *atual_i = clusters_head[i]; atual_i != NULL; atual_i = atual_i->next) { //percorre a lista do cluster i
                int cid_i = atual_i->nr_cid;
                int xi = pos[cid_i].x;
                int yi = pos[cid_i].y;
            
                for (no *atual_j = clusters_head[j]; atual_j != NULL; atual_j = atual_j->next) { //percorre a lsita do cluster j
                    int cid_j = atual_j->nr_cid;
                    int xj = pos[cid_j].x;
                    int yj = pos[cid_j].y;
                
                    //calcular distancia euclidiana
                    double d = pow((xi - xj), 2) + pow((yi - yj), 2);

                    int menor_cid = (cid_i < cid_j) ? cid_i : cid_j;
                    int maior_cid = (cid_i < cid_j) ? cid_j : cid_i;
                
                    if (d < d_min_par) { //guarda apenas a menor distância entre os clusters
                        d_min_par = d;
                        //faz logo com que a cidade 1 seja a de menor indice como pedido no enunciado
                        if (cid_i < cid_j) {
                            melhor_cid_i = cid_i; 
                            melhor_cid_j = cid_j;
                        } else {
                            melhor_cid_i = cid_j; 
                            melhor_cid_j = cid_i;
                        }
                    }else if(d == d_min_par){ //se tiverem a mesma distancia
                        if(menor_cid < melhor_cid_i || (menor_cid == melhor_cid_i && maior_cid < melhor_cid_j)){
                            melhor_cid_i = menor_cid;
                            melhor_cid_j = maior_cid;                  
                        }
                    } 

                }
            }
        
            
            if (d_min_par != INFINITY) {
                vetor_arestas[nr_arestas].cid1 = melhor_cid_i;
                vetor_arestas[nr_arestas].cid2 = melhor_cid_j;
                vetor_arestas[nr_arestas].dist = sqrt(d_min_par); //queremos a distancia sem ser euclidiana
                nr_arestas++;
            }
        }
    }


    return nr_arestas;
}

 /* Nome: task5
 * Descricao: Calcula a cidade mais próxima do cluster da cidade de referencia
 * Argumentos:
 *   - coordenadas *pos: Array de estruturas que guarda as coordenadas de cada cidade
 *   - int nr_cidades: Numero total de cidades
 *   - ligacoes *mapa: Array de estruturas das ligacoes com o weighted union com path compression
 *   - int cidref: cidade de referencia lida do .quests
 *   - no **clusters_head: vetor que guarda os ponteiros head de cada lista de clusters
 *   - int nr_clsuters: numero de clusters calculado em outra função
 *   - int *dMinCluster : guarda a distancia minima de cada cluster apos a calcular
 * Retorno: cidmin - cidade com distancia minima do cluster da cidade de referencia 
 */
int comparar2(const void *a, const void *b) { //para fazer com que a saida fica pela ordem que queremos
    Aresta *arestaA = (Aresta *)a;
    Aresta *arestaB = (Aresta *)b;
    
    if (arestaA->cid1 != arestaB->cid1) {
        return arestaA->cid1 - arestaB->cid1;
    }
    return arestaA->cid2 - arestaB->cid2;
}

 /* Nome: task5
 * Descricao: Calcula a cidade mais próxima do cluster da cidade de referencia
 * Argumentos:
 *   - coordenadas *pos: Array de estruturas que guarda as coordenadas de cada cidade
 *   - int nr_cidades: Numero total de cidades
 *   - ligacoes *mapa: Array de estruturas das ligacoes com o weighted union com path compression
 *   - int cidref: cidade de referencia lida do .quests
 *   - no **clusters_head: vetor que guarda os ponteiros head de cada lista de clusters
 *   - int nr_clsuters: numero de clusters calculado em outra função
 *   - int *dMinCluster : guarda a distancia minima de cada cluster apos a calcular
 * Retorno: cidmin - cidade com distancia minima do cluster da cidade de referencia 
 */
int comparar1(const void *a, const void *b){

    Aresta *arestaA = (Aresta *)a;
    Aresta *arestaB = (Aresta *)b;
    
    if (arestaA->dist < arestaB->dist) return -1;
    if (arestaA->dist > arestaB->dist) return 1;
    
    //caso tenham distancia diferentes vemos pela cidade 1
    if (arestaA->cid1 != arestaB->cid1) {
        return arestaA->cid1 - arestaB->cid1;
    }
    //se a cidade 1 tiverem a mesma distancia fazemos pela cidade 2
    return arestaA->cid2 - arestaB->cid2;
}

 /* Nome: task5
 * Descricao: Calcula a cidade mais próxima do cluster da cidade de referencia
 * Argumentos:
 *   - coordenadas *pos: Array de estruturas que guarda as coordenadas de cada cidade
 *   - int nr_cidades: Numero total de cidades
 *   - ligacoes *mapa: Array de estruturas das ligacoes com o weighted union com path compression
 *   - int cidref: cidade de referencia lida do .quests
 *   - no **clusters_head: vetor que guarda os ponteiros head de cada lista de clusters
 *   - int nr_clsuters: numero de clusters calculado em outra função
 *   - int *dMinCluster : guarda a distancia minima de cada cluster apos a calcular
 * Retorno: cidmin - cidade com distancia minima do cluster da cidade de referencia 
 */
int UFfind(ligacoes *tabela, int i){
    int raiz = i;
    while (raiz != tabela[raiz].pai){
        raiz = tabela[raiz].pai;
    }

    int atual = i;
    while(atual != raiz){
        int proximo = tabela[atual].pai;
        tabela[atual].pai = raiz;
        atual = proximo;
    }
    return raiz;
}

 /* Nome: task5
 * Descricao: Calcula a cidade mais próxima do cluster da cidade de referencia
 * Argumentos:
 *   - coordenadas *pos: Array de estruturas que guarda as coordenadas de cada cidade
 *   - int nr_cidades: Numero total de cidades
 *   - ligacoes *mapa: Array de estruturas das ligacoes com o weighted union com path compression
 *   - int cidref: cidade de referencia lida do .quests
 *   - no **clusters_head: vetor que guarda os ponteiros head de cada lista de clusters
 *   - int nr_clsuters: numero de clusters calculado em outra função
 *   - int *dMinCluster : guarda a distancia minima de cada cluster apos a calcular
 * Retorno: cidmin - cidade com distancia minima do cluster da cidade de referencia 
 */
void UFunion(ligacoes *tabela, int raiz1, int raiz2){
    if(tabela[raiz1].sz < tabela[raiz2].sz){
        tabela[raiz1].pai = raiz2;
        tabela[raiz2].sz += tabela[raiz1].sz;
    }else{
        tabela[raiz2].pai = raiz1;
        tabela[raiz1].sz += tabela[raiz2].sz;
    }
    return;
}

 /* Nome: cal_dist
 * Descricao: Calcula a distância entre duas cidades
 * Argumentos:
 *   - coordenadas *pos: Array de estruturas que guarda as coordenadas de cada cidade
 *   - int cid1: primeira cidade para o cálculo da distância
 *   - int cid2: segunda cidade para o cálculo da distância
 * Retorno: dist_final - distância entre as duas cidades  
 */
 double calc_dist (coordenadas *pos, int cid1, int cid2){
    double dist = pow((pos[cid1].x - pos[cid2].x),2) + pow((pos[cid1].y - pos[cid2].y),2);
    double dist_final = sqrt(dist);
    return dist_final;
 }