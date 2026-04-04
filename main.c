/* Alunos:
Davi Nascimento Araújo - 14565991
Felipe Gluck -
Pedro Suzuki -*/ 
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Struct do grafo, guarda uma matriz de adjacencia e um int com o número de nós
typedef struct{
	int num_nodes;
	int *matrix;
} Graph;

// Cria grafo
Graph* create_graph(int n);

// adiciona aresta
void add_edge(Graph *g, int v1, int v2, int w);

// checa se existe a aresta entre v1 e v2
int exist_edge(Graph *g, int v1, int v2);

// Procura os vizinhos do nó v
int *neighbors(Graph *g, int v);

// Remove uma aresta entre v1 e v2 se ela existir
int remove_edge(Graph *g, int v1, int v2);

// Imprime as informações do grafo g
void print_info(Graph *g);

// Apaga os dados do grafo g e libera da memória
void remove_graph(Graph **g);

// Checa qual nó do grafo g tem mais vizinhos
int max_neighbors(Graph *g);

// Printa a matriz de adjacencia
void adjacency_matrix(Graph *g);

int main(){
	// n é o número de nós
	int n;

	// 2 nós e o peso entre eles
	int x, y, w;

	// escolha do case
	int option;

	// Marcador para definir o uso da função print_info()
	int print_status = 1;
	
	//Grafo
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

				// Printa a resposta entre 0 ou 1 para indicar a existência dessa aresta
				printf("%d\n", res);
				print_status = 0;
				break;

			case 3:
			    scanf("%d", &x);
			    int *vizinho=neighbors(G,x);
				
				// Printa os nós vizinhos encontrados
				for(int j = 0; vizinho[j] != -1; j++){
					printf("%d ",vizinho[j]);
				}
				printf("\n");

				// Libera o array de vizinhos
			    free(vizinho);
				print_status = 0;
			    break;

			case 4:
			    scanf("%d %d",&x,&y);

				// Printa as informações do grafo apenas se a operação de remoção ocorreu, caso ela não tenha ocorrido apenas printa -1;
			    if(remove_edge(G,x,y) == 1){
					print_status = 1;
				} else {
					printf("-1\n");
					print_status = 0;
				}
			    break;

			case 5:
				adjacency_matrix(G);
				print_status = 0;
				break;

			case 6:
				int max_vizinhos = max_neighbors(G);
				printf("max vertex: %d\n", max_vizinhos);
				print_status = 0;
				break;

			// Case inválido
			default:
				printf("Unrecognized option %d!\n", option);
		}
		scanf(" %d", &option);
	}

	// Ṕrinta os nós e arestas (V[] e E[]) se for um case que pede isso
	if(print_status){
		print_info(G);
	}

	// Libera memória
	remove_graph(&G);
	return 0;
}

Graph* create_graph(int n){
	// Aloca memória para a struct grafo e inicializa seus valores
	Graph *g = malloc(sizeof(Graph));
	g->num_nodes = n;
	g->matrix = malloc(n*n*sizeof(int));

	// Preenche a matriz de adjacencia inicial com -1 para representar que está vazia
	int N = n*n;
	for(int i = 0; i < N; i++){
		g->matrix[i] = -1;
	}

	return g;
}

void add_edge(Graph *g, int v1, int v2, int w){
	// Checa se os nós existem no grafo
	if(v1 <= g->num_nodes && v2 <= g->num_nodes && v1 > 0 && v2 > 0){
		// Escreve os pesos da aresta nas 2 posições equivalentes da matriz simétrica
		g->matrix[(v1-1)*(g->num_nodes) + v2-1] = w;
		g->matrix[(v2-1)*(g->num_nodes) + v1-1] = w;
	}
}

int exist_edge(Graph *g, int v1, int v2){
	// Checa se os nós existem no grafo
	if(v1 < 1 || v1 > g->num_nodes || v2 < 1 || v2 > g->num_nodes){
		return 0;
	}

	// Checa se as arestas existem ou não (-1)
	if((g->matrix[(v1-1)*g->num_nodes + (v2-1)] != -1) && (g->matrix[(v2-1)*g->num_nodes + (v1-1)] != -1)){
		return 1;
	} else {
		return 0;
	}
}

int *neighbors(Graph *g, int v){
	// Aloca um array de tamanho igual ao valor máximo de arestas possíveis + 1, esse espaço serve para marcar o fim da parte que deve ser impressa do array com um -1 no caso de possuir o número máximo de arestas
    int *array=malloc((g->num_nodes + 1) *sizeof(int));
    int contador=0;
    
    for(int i=1; i<=g->num_nodes;i++){
		// Checa e descarta uma aresta ligada a si mesmo como vizinho, além de checar se existe a aresta
        if (i!=v && exist_edge(g,v, i)){
			// Salva o indice dos nós ligados por arestas e incrementa o contador para posicionar corretamente o -1 ao final
            array[contador]=i;
            contador++;
        }
        
    }
	// Marca o fim da parte preenchida do array, para facilitar o print desses valores
    array[contador]=-1;

    return array;
}


int remove_edge(Graph *g, int v1, int v2){
	//Checa se a aresta existe
    if(exist_edge(g,v1,v2)){
		// Apaga os valores na matriz referentes a aresta
		g->matrix[(v1-1)*(g->num_nodes) + v2-1] = -1;
		g->matrix[(v2-1)*(g->num_nodes) + v1-1] = -1;
		return 1;
	} else{
	    return 0;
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

	// Marcador para evitar colocar uma vírgula antes da primeira aresta
	int primeira_aresta = 1;

	for(int i = 0; i < g->num_nodes; i++){
		for(int j = 0; j < i; j++){

			// Confere se a aresta existe
			if(g->matrix[i + j*g->num_nodes] != -1){
				
				// Evita vírgula antes de qualquer aresta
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
	// Libera memória alocada para a matriz de adjacência e depois libera a struct do grafo
	free((*g)->matrix);
	free(*g);
}

int max_neighbors(Graph *g){

	// Inicializa variáveis para guardar o número de vizinhos max e qual no possui ele
	int maior_contagem = -1;
	int no_max_neighbors = -1;

	// i representa cada nó sendo analizado
	for(int i = 0; i < g->num_nodes; i++){
		//contador de arestas existentes para o nó i atual
		int contagem = 0;

		// j representa cada aresta entre o nó i sendo analizado aos outros nós 
		for(int j = 0; j < g->num_nodes; j++){
			// Confere se o aresta existe (diferente de -1), descartando uma aresta ligada a si mesmo pois não é vizinho
			if(i != j && g->matrix[i*g->num_nodes + j] != -1){
				contagem++;
			}
		}

		// Salva a maior contagem de vizinhos entre todos os nós e qual nó é esse. Vai salvar o primeiro que tiver esse valor de contagem no caso de vários nós possuirem o mesmo número de vizinhos
		if(contagem > maior_contagem){
			maior_contagem = contagem;
			no_max_neighbors = i + 1;
		}
	}

	return no_max_neighbors;
}

void adjacency_matrix(Graph *g){
	printf("Adjacency Matrix:\n");

	// Percorre toda a matriz e imprime o valor presente nela
	for(int i = 0; i < g->num_nodes; i++){
		for(int j = 0; j < g->num_nodes; j++){
			int valor = g->matrix[i*g->num_nodes + j];

			// Troca os valores -1 (Arestas que não existem) e coloca 0 para imprimir a matriz corretamente
			if(valor == -1){
				valor = 0;
			}

			printf("%3d ", valor);
		}

		printf("\n");
	}
}

