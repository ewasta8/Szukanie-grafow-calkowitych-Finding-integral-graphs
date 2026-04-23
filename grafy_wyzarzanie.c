#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdint.h>
#include <math.h>
#include <string.h>

void init_seed() 
{
    uintptr_t stack_addr = (uintptr_t)&stack_addr;
    unsigned int seed = (unsigned int)(time(NULL) ^ clock() ^ stack_addr);
    srand(seed);
}


#define N 15
#define K 79
#define CMAX 5   //maksymalna liczba kandydatów

int A[N][N];   // macierz sąsiedztwa
int TRIALS=100;

int random_int(int a, int b)
{
    return a + rand() % (b - a + 1);
}

void add_edge(int u, int v)
{
    A[u][v] = 1;
    A[v][u] = 1; 
}

int edge_exists(int u, int v)
{
    return A[u][v] == 1;
}

void generate_spanning_tree()
{
    int visited[N] = {0};
    int visited_count = 1;

    visited[0] = 1;

    while(visited_count < N){
        int u, v;

        //u już odwiedzony
        do{
            u = random_int(0, N-1);
        }while(!visited[u]);

        //v jeszcze nie odwiedzony
        do{
            v = random_int(0, N-1);
        }while(visited[v]);

        add_edge(u, v);
        visited[v] = 1;
        visited_count++;
    }
}

void add_greedy_edges() 
{
    int count = 0;  //liczba krawędzi

    for(int i=0;i<N;i++){
        for(int j=i+1;j<N;j++){
            if(A[i][j] == 1)
                count++;
        }
    }
    while(count < K){
        struct candidate { int u, v; int score; } best_candidates[CMAX];
        for(int t=0;t<CMAX;t++) best_candidates[t].score = -1000000;

        for(int u=0; u<N; u++){
            for(int v=u+1; v<N; v++){
                if(edge_exists(u,v)) continue;

                int deg_u = 0, deg_v = 0;
                for(int k=0;k<N;k++){
                    deg_u += A[u][k];
                    deg_v += A[v][k];
                }
                int score = -abs(deg_u - deg_v);

                // wstaw do top-k kandydatów
                for(int t=0;t<CMAX;t++){
                    if(score > best_candidates[t].score){
                        // przesuwamy gorsze w dół
                        for(int s=CMAX-1; s>t; s--)
                            best_candidates[s] = best_candidates[s-1];
                        best_candidates[t].u = u;
                        best_candidates[t].v = v;
                        best_candidates[t].score = score;
                        break;
                    }
                }
            }
        }

        //losowy wybór spośród najlepszych kandydatów
        int max_valid = 0;
        while(max_valid<CMAX && best_candidates[max_valid].score>-1000000)
            max_valid++;
        if(max_valid==0){
            printf("Nie znaleziono nowych krawedzi do dodania, koncze petle.\n");
            break;
        }
        int chosen = random_int(0, max_valid-1);
        add_edge(best_candidates[chosen].u, best_candidates[chosen].v);
        count++;
    }
}

//sprawdzanie czy graf jest całkowity
double eigensymmatrix(int A[N][N])
{
    int i,j,k,k3,k4,L,L1;
    long double g,h,ma,mn,norm,s,t,u;
    long double d[N+1], e[N+1], e2[N+1];
    long double a[N*(N-1)/2 + N + 1];
  
    int pos = 1;

    // przepisanie macierzy A DO a[]
    for(i=0;i<N;i++){
        for(j=0;j<=i;j++)
            a[pos++] = (i == j) ? 0.0 : (long double)A[i][j];
    }
 
    i = 0;
    for (L=1;L<=N;L++) { i += L; d[L] = a[i]; }
 
    for (L=N;L>=2;L--){
        i--; j = i; h = a[j]; s = 0;
        for (k=L-2;k>=1;k--) { i--; g = a[i]; s += g*g; }
        i--;
        if (s == 0) { e[L] = h; e2[L] = h*h; a[j] = 0.0; }
        else{
            s += h*h; e2[L] = s; 
            g = sqrtl(s); 
            if (h>=0.0) g=-g;
            e[L] = g;
            s = 1.0 / (s-h*g);
            a[j] = h - g; h = 0.0; 
            L1 = L - 1; k3 = 1;

            for (j=1;j<=L1;j++)
            {
                k4 = k3; g = 0;
                for (k=1;k<=L1;k++){ 
                    g +=a[k4]*a[i+k]; 
                    k4 += (k < j) ? 1 : k; 
                }
                k3 += j; 
                g *= s; 
                e[j] = g; 
                h += a[i+j]*g;
            }
            h *= 0.5*s; k3 = 1;
            for (j=1;j<=L1;j++){
                s = a[i+j]; g = e[j]-h*s; e[j] = g;
                for (k=1;k<=j;k++){ 
                    a[k3] += -s*e[k]-a[i+k]*g; 
                    k3++; 
                }
            }
        }
      h = d[L]; d[L] = a[i+L]; a[i+L] = h;
     }
    h = d[1]; d[1] = a[1]; a[1] = h; e[1] = 0.0; e2[1] = 0.0; s = d[N];
    t = fabsl(e[N]); mn = s - t; ma = s + t;
    for (i=N-1;i>=1;i--){
        u = fabsl(e[i]); h = t + u; t = u; s = d[i];
        if(s - h < mn) mn = s - h;
        if(s + h > ma) ma = s + h;
    }
    
    //szukanie wartości własnych
    double spectral_distance = 0.0;
    for (k = 1; k <= N; k++) {
        long double low = mn, high = ma, mid;
        for (int iter = 0; iter < 45; iter++) {
            mid = (low + high) / 2.0;
            int count = 0;
            long double v = 1.0;
            for (int r = 1; r <= N; r++) {
                if (v != 0) v = d[r] - mid - (e2[r] / v);
                else v = d[r] - mid - fabsl(6.87e15 * e[r]);
                if (v < 0.0) count++;
            }
            if (count < k) low = mid;
            else high = mid;
        }
        long double final_val = (low + high) / 2.0;
        spectral_distance += (double)fabsl(final_val - roundl(final_val));
    }

    return spectral_distance;
}

double cost_function(int mat[N][N])
{
    int edges = 0;
    int deg[N] = {0};

    for(int i=0;i<N;i++){
        for(int j=i+1;j<N;j++){
            if(mat[i][j]){
                edges++;
                deg[i]++;
                deg[j]++;
            }
        }
    }

    int cost_edges = abs(K-edges);
    int cost_deg = 0;
    for(int i=0;i<N;i++){
        for(int j=i+1;j<N;j++)
            cost_deg += abs(deg[i] - deg[j]);
    }

    double spec = eigensymmatrix(mat);

    return (double)(50 * cost_edges) + (2.0  * cost_deg) + (1000.0 * spec);
}

void sim_annealing(int curr[N][N], float temp, float cool) 
{
    int best[N][N];
    memcpy(best, curr, sizeof(int)*N*N);
    double curr_cost = cost_function(curr);
    double best_cost = curr_cost;

    // pętla aż temperatura się ochłodzi całkowicie
    while(temp > 0.01){
        int new[N][N];
        memcpy(new, curr, sizeof(int)*N*N);

        int u = random_int(0,N-1);
        int v = random_int(0,N-1);
        if(u != v) new[u][v] = new[v][u] = 1 - new[u][v]; // odwrócenie krawędzi

        double new_cost = cost_function(new);
        double p = exp((curr_cost - new_cost) / temp); //prawdopodobieństwo

        // sprawdzenie czy nowy koszt jest bliższy celu niż obecny
        if(new_cost<curr_cost || ((double)rand()/RAND_MAX < p)){
            memcpy(curr, new, sizeof(int)*N*N);
            curr_cost = new_cost;
            if(curr_cost < best_cost){
                memcpy(best, new, sizeof(int)*N*N);
                best_cost = curr_cost;

                //jeżeli znaleziono graf
                if(best_cost < 1e-7) break;
            }
        }

        // ochładzanie
        temp *= cool;
    }
    memcpy(curr, best, sizeof(int)*N*N);
}

char *to_graph6(void)
{
    int maxlen = 1 + (N*(N-1)/2 + 5)/6 + 1;
    char *g6 = malloc(maxlen);
    int pos = 0;

    g6[pos++] = (char)(N + 63);

    int bit_count = 0;
    unsigned char current = 0;

    for(int j=1;j<N;j++){
        for(int i=0;i<j;i++){
            current <<= 1;
            if(A[i][j]) current |= 1;

            if(++bit_count == 6){
                g6[pos++] = (char)(current + 63);
                bit_count = 0;
                current = 0;
            }
        }
    }

    if(bit_count > 0){
        current <<= (6 - bit_count);
        g6[pos++] = (char)(current + 63);
    }

    g6[pos] = '\0';
    return g6;
}

int main(int argc, char* argv[]) 
{
    if(argc>=2)
		TRIALS = atoi(argv[1]);
    int found=0;
    struct best { double dist; char *g; };
    struct best best_graph;
    best_graph.dist = 10.0;
    best_graph.g = NULL;
    init_seed();
    for(int t=0; t<TRIALS; t++){
        memset(A,0,sizeof(A));
        generate_spanning_tree();
        add_greedy_edges();
        sim_annealing(A, 300.0, 0.98);
        double d = eigensymmatrix(A);
        //printf("Odleglosc spektralna: %.8Lf\n", d);

        char *g6 = to_graph6();
        if(d < best_graph.dist){
            best_graph.dist = d;
            free(best_graph.g);
            best_graph.g = strdup(g6);
        }

        if(d<1e-7){
            found++;
            printf("Znaleziono graf!\n");
            for(int i=0;i<N;i++){
                for(int j=0;j<N;j++)
                    printf("%d ", A[i][j]);
                printf("\n");
            }
            printf("%s\n", g6);

            FILE *f = fopen("grafy.txt","a");
            fprintf(f,"Graf:\n");
            for(int i=0;i<N;i++){
                for(int j=0;j<N;j++)
                    fprintf(f,"%d ",A[i][j]);
                fprintf(f,"\n");
            }
            fprintf(f,"%s\n", g6);
            fclose(f);
        }
        free(g6);
    }
    if(found==0){
        printf("Najblizszy graf:\n");
        printf("%s\n", best_graph.g);
        printf("dystans: %.12e\n", best_graph.dist);

        FILE *f = fopen("grafy.txt","a");
        fprintf(f,"%s\n", best_graph.g);
        fprintf(f,"dystans: %.12e\n", best_graph.dist);
        fclose(f);
    }
    free(best_graph.g);
    return 0;
}