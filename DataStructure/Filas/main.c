#include <stdio.h>
#include "FilaEstatica.h"

void preenche_Fila(Fila *fi, int n){
    struct aluno a;
    for(int i=1; i <= n; i++){
        a.matricula = i;
        insere_Fila(fi,a);
    }
}

/*questão 3*/
int josefo(int n, int k){
    if(n <=0 || k <= 0) return -1;
    Fila *fi = cria_Fila(n);
    if(fi == NULL) return -1;
    preenche_Fila(fi,n);
    struct aluno al;
    //fi =   1 2 3 4 5 6 7(ex)
    printf("Ordem de saída: ");
    while(n > 1){
        int i = (k-1) % n; //qnt de iterações em funcao de n (ex: k=7,n=7:  6 % 7 = 6)
        while(i){
            consulta_Fila(fi, &al);
            remove_Fila(fi);
            insere_Fila(fi,al);
            i--;
        }
        consulta_Fila(fi, &al);
        printf("%d ", al.matricula);
        remove_Fila(fi);
        n--;
    }
    printf("\n");
    consulta_Fila(fi, &al);
    libera_Fila(fi);
    return al.matricula;
}

int main(){
    int n = 5, k = 2;
    
    int sobrevivente = josefo(n,k);
    if (sobrevivente != -1)
        printf("Sobrevivente: %d\n", sobrevivente);
    return 0;
}

/*
    b) a capacidade precisa ser igual ao n passado como parâmetro. A fila nunca fica cheia porque a remoção sempre é feita antes da inserção, daí ele nunca insere com a lista cheia.
    c) se k for 1, a quantidade de remoções vai ser n-1( O(n) ), senão vão ser removidos e inseridos elementos i vezes e mais uma remoção pra cada n--. O custo de cada consulta, remoção e inserção é O(1), porém como são operações feitas repetidamente, dentro de outro loop, O custo da funcao é O(n²). Usando a estrutura da lista sequencial estática, o custo aumentaria mais ainda em função de n e k, pois a operação de remoção da lista percorre toda a lista e copia todos os itens da lista uma posição para a esquerda, ou seja, O(N). Ficar chamando essa remoção O(n), dentro de um loop que ta dentro de outro loop, vai gerar um custo O(n³). A estrutura da fila é mais adequada*/