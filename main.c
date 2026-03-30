#include "stdio.h"
#include "stdlib.h"
#include "stdbool.h"
#include "math.h"

typedef struct{
	int num_nodes;
	int *matrix;
} Graph;

Graph create_graph(int n){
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

void print_info(Graph *g){
	for(int i = 0; i < g->num_nodes; i++){
		printf("\n");
		for(int j = 0; j < n; j++){
			printf("%d ", g->matrix[(i*g->num_nodes)+j]);
		}
	}
}

void remove_graph(Graph **g){
	free((*g)->matrix);
	free(*g);
}

int exist_edge(Graph *g, int v1, int v2){
	if((g->matrix[(v1-1)*g->num_nodes + (v2-1)] != -1) && (g->matrix[(v2-1)*g->num_nodes + (v1-1)] != -1)){
		return 1;
	} else {
		return 0;
	}
}

int main(){
	int n;
	int x, y, w;
	int option;
	int res;
	bool print_status = 1;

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
				scanf(" %d %d", &x, &y);
				res = exist_edge(G, x, y);
				print_status = 0;
				break;
			default:
				printf("Unrecognized option %d!\n", option);
		}
		scanf(" %d", &option);
	}

	if(option == -1){
		if(print_status){
			print_info(G);
		} else {
			printf("%d\n", res);
		}
	}

	remove_graph(&G);
	return 0;
}



