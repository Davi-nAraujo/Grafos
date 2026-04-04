#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct{
	int num_nodes;
	int *matrix;
} Graph;

Graph* create_graph(int n);

void add_edge(Graph *g, int v1, int v2, int w);

int exist_edge(Graph *g, int v1, int v2);

int *neighbors(Graph *g, int v);

int remove_edge(Graph *g, int v1, int v2);

void print_info(Graph *g);

void remove_graph(Graph **g);

int main(){
	int n;
	int x, y, w;
	int option;
	int print_status = 1;
	Graph *G;

	scanf(" %d", &option);

	while(option != -1){
		switch(option){
			case 0:
				scanf(" %d",&n);
				G = create_graph(n);
				break;
			case 1:
				scanf(" %d %d %d", &x, &y, &w);
				add_edge(G, x, y, w);
				break;
			case 2:
				int res;
				scanf(" %d %d", &x, &y);
				res = exist_edge(G, x, y);

				printf("%d\n", res);
				print_status = 0;
				break;
			case 3:
			    scanf("%d", &x);
			    int *vizinho=neighbors(G,x);
				    
				for(int j = 0; vizinho[j] != -1; j++){
					printf("%d ",vizinho[j]);
				}
				printf("\n");

			    free(vizinho);
				print_status = 0;
			    break;
			case 4:
			    scanf("%d %d",&x,&y);

			    if(remove_edge(G,x,y) == 1){
					print_status = 1;
				} else {
					printf("-1\n");
					print_status = 0;
				}

			    break;
				
			default:
				printf("Unrecognized option %d!\n", option);
		}
		scanf(" %d", &option);
	}

	if(print_status){
		print_info(G);
	}

	remove_graph(&G);
	return 0;
}

Graph* create_graph(int n){
	Graph *g = malloc(sizeof(Graph));
	g->num_nodes = n;
	g->matrix = malloc(n*n*sizeof(int));

	int N = n*n;
	for(int i = 0; i < N; i++){
		g->matrix[i] = -1;
	}

	return g;
}

void add_edge(Graph *g, int v1, int v2, int w){
	if(v1 <= g->num_nodes && v2 <= g->num_nodes){
		g->matrix[(v1-1)*(g->num_nodes) + v2-1] = w;
		g->matrix[(v2-1)*(g->num_nodes) + v1-1] = w;
	}
}

int exist_edge(Graph *g, int v1, int v2){

	if(v1 < 1 || v1 > g->num_nodes || v2 < 1 || v2 > g->num_nodes){
		return 0;
	}

	if((g->matrix[(v1-1)*g->num_nodes + (v2-1)] != -1) && (g->matrix[(v2-1)*g->num_nodes + (v1-1)] != -1)){
		return 1;
	} else {
		return 0;
	}
}

int *neighbors(Graph *g, int v){
    int *array=malloc((g->num_nodes + 1) *sizeof(int));
    int contador=0;
    
    for(int i=1; i<=g->num_nodes;i++){
        if (i!=v && exist_edge(g,v, i)){
            array[contador]=i;
            contador++;
        }
        
    }
    array[contador]=-1;

    return array;
}


int remove_edge(Graph *g, int v1, int v2){
    if(exist_edge(g,v1,v2)){
		g->matrix[(v1-1)*(g->num_nodes) + v2-1] = -1;
		g->matrix[(v2-1)*(g->num_nodes) + v1-1] = -1;
		return 1;
	} else{
	    return -1;
	}
}

void print_info(Graph *g){

	// Imprime os vértices
	printf("V = [");
	for(int i = 1; i < g->num_nodes; i++){
		printf("%d, ", i);
	}
	printf("%d]\n", g->num_nodes);

	// Imprime as arestas
	printf("E = [");

	int primeira_aresta = 1;

	for(int i = 0; i < g->num_nodes; i++){
		for(int j = 0; j < i; j++){

			if(g->matrix[i + j*g->num_nodes] != -1){
				
				if(!primeira_aresta){
					printf(", ");
				}
				printf("(%d, %d)", j + 1, i + 1);

				primeira_aresta = 0;
			}

		}
	}
	printf("]\n");
}

void remove_graph(Graph **g){
	free((*g)->matrix);
	free(*g);
}

