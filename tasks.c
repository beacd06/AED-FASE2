#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "healkristin.h"
#include "func_aux.h"

/*
 * Nome: task2
 * Descricao: Preenche a lista de cada cluster e os vetores com os ponteiros da head e da cauda
 * Argumentos:
 *   - ligacoes *tabela: Array de estruturas que guarda as os pais de cada cidade 
 *   - FILE *f_saida: ponteiro para o ficheiro de saida criado no main 
 *   - int nr_cid: Número total de cidades no sistema
 *   - int nr_clsuters: numero de clusters calculado em outra função
 *   - no **clusters_head: vetor que guarda os ponteiros head de cada lista de clusters
 *   - no **clusters_cauda: vetor que guarda os ponterios cauda de cada lista de clusters
 *   - int *ordem_clusters: vetor que guarda a ordem dos clusters de foma crescente pela cidade de menor indice
 * 
 * Retorno: void
 */

void task2(ligacoes *tabela, FILE *f_saida, int nr_cid, int nr_clusters, no **clusters_head, no **clusters_cauda, int *ordem_clusters){
   
    if(clusters_head == NULL || clusters_cauda == NULL){
        exit(1);
    }
   
    if(ordem_clusters == NULL){
        exit(1);
    }

    int pai_atual = 0;
    int j = 0;
    int ordem = 0;

    for (int i =1; i<= nr_cid; i++){ //sobe pela tabela pai a pai ate chegar a raiz do cluster ao qual i pertence
        pai_atual = tabela[i].pai;
        j=i;
        while(pai_atual != j){ 
            j = pai_atual;
            pai_atual = tabela[j].pai;
        }

        no *novo_no = (no *)malloc(sizeof(no)); //cria um novo no na lista para adicionar
        novo_no ->nr_cid =i;
        novo_no->next = NULL;

        if(clusters_head[pai_atual] == NULL) {  //verifica se o array dos ponteiros para os clusters tem algum ponteiro no idx correspondente a raiz que queremos
            ordem_clusters[ordem] = pai_atual; //caso nao tenha adiciona o clsuter ao array com a ordem
            ordem++;
            clusters_head[pai_atual]= novo_no; //caso seja o primeiro numero de cluster adiciona um ponteiro para esse valor, pois esse vai ser o head
        }else {
            clusters_cauda[pai_atual]->next = novo_no; //caso não seja a primeira aparencia a cauda passa a apontar esse novo no
        }
        clusters_cauda[pai_atual] = novo_no; //adiciona sempre o ponteiro do novo no ao ponteiro das caudas
        
    }

    return;
}

/*
 * Nome: task3
 * Descricaoo: Calcula a cidade mais próxima da cidade de refencia fora do seu cluster
 * Argumentos:
 *   - coordenadas *pos: Array de estruturas que guarda as coordenadas de cada cidade
 *   - int nr_cidades: Numero total de cidades
 *   - ligacoes *mapa: Array de estruturas das ligacoes com o weighted union com path compression
 *   - int cidref: cidade de referencia lida do .quests
 *   - no **clusters_head: vetor que guarda os ponteiros head de cada lista de clusters
 * Retorno: cidmin - cidade com distancia minima da cidade de referencia pertencente a outro cluster
 */
int task3(coordenadas *pos, int nr_cidades, ligacoes *mapa, int cidref, no **clusters_head){

    double d_min = INFINITY;
    int xref = pos[cidref].x; //coordenada x da cidade de referencia
    int yref = pos[cidref].y; //coordenada y da cidade de referencia
    int cidmin = -1; //varivel onde se guadara a cidade mais proxima de cidref
    int pairef=cidref; 


    //subimos nas ligações até encontrar o cluster da cidade de referencia
    while(mapa[pairef].pai != pairef){
        pairef = mapa[pairef].pai; 
    }

    for(int i = 1; i <= nr_cidades; i++){
        if(clusters_head[i] == NULL || i == pairef){
            continue;
        }   
            for(no *atual = clusters_head[i]; atual != NULL; atual = atual -> next){ //percorre as cidades da lista que não são a do cluster da cidade de referência
            
                int cid = atual -> nr_cid;
                //coordenadas da cidade a ser analisada
                int xcid = pos[cid].x; 
                int ycid = pos[cid].y;

                //calculo da distancia
                double d = pow((xcid-xref),2) + pow((ycid-yref),2);
                if(d<d_min){
                    d_min = d;
                    cidmin = cid;
                } else if(d==d_min){
                    if(cid<cidmin){cidmin=cid;}
                }
            }
    }

    return cidmin;
}

/*
 * Nome: task4
 * Descricaoo: Calcula a cidade mais próxima do cluster da cidade de referencia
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
int task4(coordenadas *pos, int nr_cidades, ligacoes *mapa, int cidref, no **clusters_head, int nr_clusters, int *dMinCluster){
    
    
    double d_min = INFINITY;
    int cidmin = -1;

    int pairef = cidref;
    //encontramos o pai da cidade de referencia
    while(mapa[pairef].pai != pairef){
        pairef = mapa[pairef].pai;
    }

    if(dMinCluster[pairef]!= 0 && dMinCluster != NULL){
        return dMinCluster[pairef];
    }

    for(no *atualref = clusters_head[pairef]; atualref != NULL; atualref = atualref -> next){
        //encontrar as coordenadas da cidade dentro do cluster de referência
        int cidClusRef = atualref -> nr_cid;
        int xref = pos[cidClusRef].x;
        int yref = pos[cidClusRef].y;
        
        for(int i=1; i<=nr_cidades;i++){
            if(i == pairef || clusters_head[i] == NULL){continue;}
            //corre as listas dos outros clusters
            for( no *atualcid = clusters_head[i]; atualcid != NULL; atualcid = atualcid -> next){
                int cid = atualcid -> nr_cid;
                int xcid = pos[cid].x;
                int ycid = pos[cid].y;
                
                //calculo da distancia euclidiana
                double d = pow((xref-xcid),2) + pow((yref-ycid),2);
                if (d<d_min){
                    d_min = d;
                    cidmin = cid;
                } else if (d_min == d){ //verificacao para ficar com o menor indice
                    if(cid<cidmin){cidmin = cid;}
                }
            }
        }
    }
    
    
    dMinCluster[pairef] = cidmin;

    return cidmin;

}


/*
 * Nome: task5
 * Descricao: Aplica o algoritmo de Kruskal para determinar o comprimento minimo total de cabo necessario para interligar todos os clusters
 * Argumentos:
 *   - coordenadas *pos: Array de estruturas que guarda as coordenadas de cada cidade
 *   - int nr_cidades: Numero total de cidades
 *   - ligacoes *mapa: Array de estruturas das ligacoes com o weighted union com path compression
 *   - Aresta* vetor_arestas: vetor onde guardamos cada aresta criada
 *   - int nr_arestas: numero de arestas no veto_aresta
 *   - int *quant_cabo: Ponteiro onde e guardado o numero de cabos (arestas) usados na solucao
 *   - double *cabo_total: Ponteiro onde e guardado o comprimento minimo total de cabo necessario
 * Retorno: usadas - ponteiro para o vetor de estruturas aresta 
 */

 Aresta* task5(coordenadas *pos, int nr_cidades, ligacoes *mapa, Aresta* vetor_aresta, int nr_arestas, int *quant_cabo, double *cabo_total){
   
    ligacoes *tabela_kruskal = (ligacoes*)malloc((nr_cidades + 1)*sizeof(ligacoes));

    for(int i = 0; i<=nr_cidades; i++){
        tabela_kruskal[i].pai = mapa[i].pai;
        tabela_kruskal[i].sz = mapa[i].sz;
    }

    Aresta *usadas = (Aresta *)malloc(nr_cidades * sizeof(Aresta));
    int nr_cabos = 0;
    double total_cabo = 0.0;

    qsort(vetor_aresta, nr_arestas, sizeof(Aresta), comparar1);

    for (int i=0; i<nr_arestas; i++){
        int raiz1 = UFfind(tabela_kruskal, vetor_aresta[i].cid1);
        int raiz2 = UFfind(tabela_kruskal, vetor_aresta[i].cid2);

        if(raiz1 != raiz2){ //Verifica se ja ligamos esses clusters
            UFunion(tabela_kruskal, raiz1, raiz2);

            usadas[nr_cabos] = vetor_aresta[i];
            total_cabo += vetor_aresta[i].dist;
            nr_cabos ++;
        }
    }

    qsort(usadas, nr_cabos, sizeof(Aresta), comparar2);


    free(tabela_kruskal);
    *quant_cabo = nr_cabos;
    *cabo_total = total_cabo;
    return usadas;
 }


/* Nome: task6
 * Descricao: Função recursiva que calcula a melhor rota (menor distância percorrida) para conseguir reparar as ligações dadas pela task5
 * Argumentos:
 * - int i: indice atual no vetor rota_atual 
  - int nr_reparacoes: numero de ligacoes ja reparadas 
  - double *d_min: ponteiro para a menor distancia de deslocacao encontrada 
  - cidade de referencia lida do .quests
  - int cid_atual: cidade onde a equipa de manutencao se encontra atualmente
  - int *visitadas: vetor que indica quais as ligacoes ja reparadas (0 ou 1)
  - int nr_rotas: numero total de ligacoes a reparar
  - double d_atual: distancia de deslocacao acumulada até ao momento
  - Aresta *rotas: vetor com as ligacoes que tem de ser reparadas
  - ligacoes *mapa: array de estruturas das ligacoes com o weighted union com path compression
  - coordenadas *pos: array de estruturas que guarda as coordenadas de cada cidade
  - Caminho *rota_final: onde e guardada a sequencia de passos da melhor rota
  - Caminho *rota_atual: onde está a rota que está atualmente a ser explorada
  - int *nr_caminhos: ponteiro para o numero total de passos da rota_final
- Retorno: void (atualiza d_min, rota_final e nr_caminhos para imprimir as rotas no main)
 */



void task6(int i, int nr_reparacoes, double *d_min, int cidref, int cid_atual,int *visitadas, int nr_rotas, double d_atual, Aresta *rotas,ligacoes *mapa, coordenadas *pos, Caminho *rota_final,Caminho *rota_atual, int *nr_caminhos,double *d_volta_min, double *min_entrada){

    //verificação se a distancia calculada já desceu a distancia mínima
    if(d_atual >= *d_min){ 
        return;
    }

    //verificação se já reparamos todas as rotas
    if(nr_reparacoes == nr_rotas){

        double d_soma1 = calc_dist(pos,cid_atual,cidref);
        double d_total = d_atual + d_soma1;

        if(d_total < *d_min){
            *d_min = d_total;

            rota_final[i].partida = cid_atual;
            rota_final[i].destino = cidref;
            rota_final[i].dist = d_soma1;
            *nr_caminhos =i +1;

            for(int j=0; j<i; j++){
                rota_final[j] = rota_atual[j];
            }

            if (cid_atual != cidref) {
                rota_final[i].partida = cid_atual;
                rota_final[i].destino = cidref;
                rota_final[i].dist = d_soma1;
                *nr_caminhos = i + 1;
            } else {
                *nr_caminhos = i;
            }

        }
        return;
    }

    double soma_obrigatoria = 0.0;
    double d_regresso_min = INFINITY;

    for (int k = 0; k < nr_rotas; k++) {
        if (visitadas[k] == 0) {
            soma_obrigatoria += min_entrada[k];
            if (d_volta_min[k] < d_regresso_min) {
                d_regresso_min = d_volta_min[k];
            }
        }
    }

        if (d_atual + soma_obrigatoria + d_regresso_min >= *d_min) {
            return;
        }


    //percorrer as cidades
    for(int j=0; j<nr_rotas;j++){
        if(visitadas[j]==0){
            visitadas[j]=1;
            
            if (cid_atual == rotas[j].cid1) {
                // Já estamos na ponta cid1: transição = 0, não chama calc_dist!
                rota_atual[i].partida = rotas[j].cid1;
                rota_atual[i].destino = rotas[j].cid2;
                rota_atual[i].dist = rotas[j].dist;

                task6(i + 1, nr_reparacoes + 1, d_min, cidref, rotas[j].cid2, visitadas, nr_rotas, d_atual, rotas, mapa, pos, rota_final, rota_atual, nr_caminhos, d_volta_min, min_entrada);
            } else {
                // Só chama calc_dist quando as cidades são mesmo diferentes
                double d_soma1 = calc_dist(pos, cid_atual, rotas[j].cid1);
                double d_total1 = d_atual + d_soma1;

                if (d_total1 < *d_min) {
                    rota_atual[i].partida = cid_atual;
                    rota_atual[i].destino = rotas[j].cid1;
                    rota_atual[i].dist = d_soma1;

                    rota_atual[i + 1].partida = rotas[j].cid1;
                    rota_atual[i + 1].destino = rotas[j].cid2;
                    rota_atual[i + 1].dist = rotas[j].dist;

                    task6(i + 2, nr_reparacoes + 1, d_min, cidref, rotas[j].cid2, visitadas, nr_rotas, d_total1, rotas, mapa, pos, rota_final, rota_atual, nr_caminhos, d_volta_min, min_entrada);
                }
            }

            if (j!=0){
                if (cid_atual == rotas[j].cid2) {
                    // Já estamos na ponta cid1: transição = 0, não chama calc_dist!
                    rota_atual[i].partida = rotas[j].cid2;
                    rota_atual[i].destino = rotas[j].cid1;
                        rota_atual[i].dist = rotas[j].dist;

                    task6(i + 1, nr_reparacoes + 1, d_min, cidref, rotas[j].cid1, visitadas, nr_rotas, d_atual, rotas, mapa, pos, rota_final, rota_atual, nr_caminhos, d_volta_min, min_entrada);
                } else {
                    // Só chama calc_dist quando as cidades são mesmo diferentes
                    double d_soma2 = calc_dist(pos, cid_atual, rotas[j].cid2);
                    double d_total2 = d_atual + d_soma2;

                    if (d_total2 < *d_min) {
                        rota_atual[i].partida = cid_atual;
                        rota_atual[i].destino = rotas[j].cid2;
                        rota_atual[i].dist = d_soma2;

                        rota_atual[i + 1].partida = rotas[j].cid2;
                        rota_atual[i + 1].destino = rotas[j].cid1;
                        rota_atual[i + 1].dist = rotas[j].dist;

                        task6(i + 2, nr_reparacoes + 1, d_min, cidref, rotas[j].cid1, visitadas, nr_rotas, d_total2, rotas, mapa, pos, rota_final, rota_atual, nr_caminhos, d_volta_min, min_entrada);
                    }
                }
            }


            visitadas[j] = 0;
        }

    }


}





