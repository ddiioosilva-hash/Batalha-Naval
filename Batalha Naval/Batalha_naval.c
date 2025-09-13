/*
Batalha Naval - Três Níveis de Complexidade
Arquivo: Batalha_Naval_Tres_Niveis.c
Autor: Gerado pelo ChatGPT
Descrição: Implementação dos três níveis (Novato, Aventureiro, Mestre)
utilizando matrizes (vetores bidimensionais). Valores de entrada são
definidos por variáveis no código conforme solicitado. O programa possui
um menu simples para executar cada nível.

Como compilar:
  gcc -o batalha Batalha_Naval_Tres_Niveis.c
Como executar:
  ./batalha

Observações:
- O código contém comentários explicativos em Português.
- As posições dos navios e parâmetros das habilidades estão definidos
  em variáveis logo no início de cada função, você pode alterar conforme
  necessário para testes.

*/

#include <stdio.h>
#include <string.h>

/* --- UTILIDADES --- */
void imprimir_matriz_int(int linhas, int colunas, int matriz[linhas][colunas]){
    for(int i=0;i<linhas;i++){
        for(int j=0;j<colunas;j++){
            // Exemplo de saída pedido: printf("%d ",matriz[i][j]);
            printf("%d ", matriz[i][j]);
        }
        printf("\n");
    }
}

/* --- NÍVEL NOVATO ---
Objetivos:
- Simular posicionamento de 2 navios: 1 vertical e 1 horizontal
- Usar vetores bidimensionais (matriz pequena)
- Exibir coordenadas de cada parte dos navios com printf
Entrada: valores definidos via variáveis no código
*/
void nivel_novato(){
    printf("\n--- NÍVEL NOVATO ---\n");

    // Tabuleiro simples (5x5 para visualização)
    const int LIN = 5, COL = 5;
    int tab[LIN][COL];
    // Inicializa com zeros
    memset(tab, 0, sizeof(tab));

    // Definição manual das posições dos navios (mudar se desejar)
    // Navio vertical: tamanho 3, começando na posição (linha,col)
    int v_start_row = 1, v_start_col = 0; // coordenadas 0-based
    int v_size = 3;

    // Navio horizontal: tamanho 4, iniciando em (linha,col)
    int h_start_row = 3, h_start_col = 0;
    int h_size = 4;

    // Posiciona vertical (valor 3 para indicar ocupado, conforme enunciado uso de 3)
    for(int k=0;k<v_size;k++){
        int r = v_start_row + k;
        int c = v_start_col;
        if(r >=0 && r < LIN && c>=0 && c < COL){
            tab[r][c] = 3;
        }
    }

    // Posiciona horizontal
    for(int k=0;k<h_size;k++){
        int r = h_start_row;
        int c = h_start_col + k;
        if(r >=0 && r < LIN && c>=0 && c < COL){
            tab[r][c] = 3;
        }
    }

    // Exibe coordenadas de cada parte dos navios
    printf("Coordenadas do navio vertical (tamanho %d):\n", v_size);
    for(int k=0;k<v_size;k++){
        int r = v_start_row + k;
        int c = v_start_col;
        printf("Parte %d -> (linha=%d, coluna=%d)\n", k+1, r, c);
    }

    printf("Coordenadas do navio horizontal (tamanho %d):\n", h_size);
    for(int k=0;k<h_size;k++){
        int r = h_start_row;
        int c = h_start_col + k;
        printf("Parte %d -> (linha=%d, coluna=%d)\n", k+1, r, c);
    }

    // Exibe o tabuleiro
    printf("\nTabuleiro (0=livre, 3=ocupado):\n");
    imprimir_matriz_int(LIN, COL, tab);

    printf("--- FIM NÍVEL NOVATO ---\n\n");
}

/* --- NÍVEL AVENTUREIRO ---
Objetivos:
- Tabuleiro 10x10
- Posicionar 4 navios, incluindo 2 na diagonal
- Exibir o tabuleiro todo (0 livre, 3 ocupado)
Entrada: variáveis no código
*/
void nivel_aventureiro(){
    printf("\n--- NÍVEL AVENTUREIRO ---\n");

    const int N = 10;
    int tab[N][N];
    memset(tab, 0, sizeof(tab));

    // Definir 4 navios manualmente
    // 1) Navio vertical (tamanho 3)
    int v_row=0, v_col=2, v_size=3;
    for(int k=0;k<v_size;k++){
        int r=v_row+k, c=v_col;
        if(r>=0 && r<N) tab[r][c]=3;
    }

    // 2) Navio horizontal (tamanho 4)
    int h_row=5, h_col=1, h_size=4;
    for(int k=0;k<h_size;k++){
        int r=h_row, c=h_col+k;
        if(c>=0 && c<N) tab[r][c]=3;
    }

    // 3) Navio diagonal descendo (\) tamanho 3
    int d1_row=2, d1_col=6, d1_size=3;
    for(int k=0;k<d1_size;k++){
        int r=d1_row+k, c=d1_col+k;
        if(r>=0 && r<N && c>=0 && c<N) tab[r][c]=3;
    }

    // 4) Navio diagonal subindo (/) tamanho 3
    int d2_row=8, d2_col=4, d2_size=3; // começará em (8,4) e sobe para cima-direita
    for(int k=0;k<d2_size;k++){
        int r=d2_row-k, c=d2_col+k;
        if(r>=0 && r<N && c>=0 && c<N) tab[r][c]=3;
    }

    // Exibe o tabuleiro inteiro
    printf("Tabuleiro 10x10 (0=livre, 3=ocupado):\n");
    imprimir_matriz_int(N,N,tab);

    printf("--- FIM NÍVEL AVENTUREIRO ---\n\n");
}

/* --- NÍVEL MESTRE ---
Objetivos:
- Implementar habilidades especiais com padrões: cone, cruz e octaedro
- Utilizar estruturas de repetição aninhadas para preencher as áreas
- Exibir área afetada (0 nao afetado, 1 afetado)

Estratégia:
- Criar funções que preenchem uma matriz de habilidade (matriz pequena) com 1 nas célular afetadas
- Exibir os padrões conforme exemplos no enunciado
*/

// Preenche uma matriz (lin x col) com zeros
void limpar_matriz(int linhas, int colunas, int matriz[linhas][colunas]){
    for(int i=0;i<linhas;i++) for(int j=0;j<colunas;j++) matriz[i][j]=0;
}

// Desenha um cone (triângulo apontando para baixo) centrado na coluna central
// Exemplo do enunciado mostra 3 linhas. Permitimos altura variável (mínimo 3)
void desenhar_cone(int linhas, int colunas, int matriz[linhas][colunas]){
    limpar_matriz(linhas,colunas,matriz);
    int mid = colunas/2; // coluna central
    // Desenho simples: a cada linha i, desenha 1s de mid-i .. mid+i (quando possível)
    int centro_linha = linhas/2; // vamos centralizar verticalmente
    int altura = (linhas%2==0)? (linhas-1) : linhas; // tentar manter simetria
    // Para simplificar, construir uma ponta maior no meio
    for(int i=0;i<linhas;i++){
        int raio = (i<=centro_linha)? i : (linhas-1-i);
        for(int j = mid - raio; j<= mid + raio; j++){
            if(j>=0 && j<colunas) matriz[i][j]=1;
        }
    }
}

// Desenha uma cruz simples: linha central horizontal e vertical
void desenhar_cruz(int linhas, int colunas, int matriz[linhas][colunas]){
    limpar_matriz(linhas,colunas,matriz);
    int mid_row = linhas/2;
    int mid_col = colunas/2;
    // linha horizontal completa no meio (como exemplo didático)
    for(int j=0;j<colunas;j++) matriz[mid_row][j]=1;
    // coluna vertical no meio
    for(int i=0;i<linhas;i++) matriz[i][mid_col]=1;
}

// Desenha um "octaedro" aproximado: um losango simétrico (o enunciado mostrou 3x5 com centro)
void desenhar_octaedro(int linhas, int colunas, int matriz[linhas][colunas]){
    limpar_matriz(linhas,colunas,matriz);
    int mid_row = linhas/2;
    int mid_col = colunas/2;
    // Distância de Manhattan para formar um losango: |dr| + |dc| <= raio
    int raio = (colunas/2); // base
    for(int i=0;i<linhas;i++){
        for(int j=0;j<colunas;j++){
            int dr = i - mid_row;
            int dc = j - mid_col;
            if( abs(dr) + abs(dc) <= raio ) matriz[i][j]=1;
        }
    }
}

void nivel_mestre(){
    printf("\n--- NÍVEL MESTRE ---\n");

    // Vamos usar matrizes 5x5 para exibir os padrões como nos exemplos
    const int L=5, C=5;
    int mat[L][C];

    // 1) Cone
    printf("\nHabilidade: CONE\n");
    desenhar_cone(L,C,mat);
    imprimir_matriz_int(L,C,mat);

    // 2) Octaedro (losango)
    printf("\nHabilidade: OCTAEDRO (aprox.)\n");
    desenhar_octaedro(L,C,mat);
    imprimir_matriz_int(L,C,mat);

    // 3) Cruz
    printf("\nHabilidade: CRUZ\n");
    desenhar_cruz(L,C,mat);
    imprimir_matriz_int(L,C,mat);

    printf("--- FIM NÍVEL MESTRE ---\n\n");
}

/* --- FUNÇÃO MAIN: MENU INTERATIVO SIMPLES --- */
int main(){
    int opc=0;
    while(1){
        printf("Escolha um nível para executar:\n");
        printf("1 - Nível Novato\n");
        printf("2 - Nível Aventureiro\n");
        printf("3 - Nível Mestre\n");
        printf("0 - Sair\n");
        printf("Opção: ");
        if(scanf("%d", &opc) != 1){
            // Limpa buffer caso entrada inválida
            int c; while((c=getchar())!='\n' && c!=EOF);
            printf("Entrada inválida. Tente novamente.\n");
            continue;
        }

        if(opc==0) break;
        if(opc==1) nivel_novato();
        else if(opc==2) nivel_aventureiro();
        else if(opc==3) nivel_mestre();
        else printf("Opção não reconhecida. Tente novamente.\n");
    }

    printf("Programa finalizado. Boa sorte e bons estudos!\n");
    return 0;
}
