#include <stdio.h>
#include <stdlib.h>
#include "PilhaDupla.h"

struct pilha_dupla {
    int qnt1;
    int p2_topo;
    int capacidade;
    struct aluno *dados;
};
 
PilhaDupla* cria_PilhaDupla(int capacidade){
    if(capacidade <= 0) return NULL;
    PilhaDupla *pd = (PilhaDupla*) malloc(sizeof(*pd));
    if(pd == NULL) return NULL;
    pd->dados = (struct aluno*) malloc(capacidade * sizeof(struct aluno));
    if(pd->dados == NULL){
        free(pd);
        return NULL;
    }
    pd->capacidade = capacidade;
    pd->qnt1 = 0;
    pd->p2_topo = capacidade; 
    /*topo da pilha 1 é qnt1 - 1 e o topo da pilha 2 é p2_topo*/
    return pd;
}
 
void libera_PilhaDupla(PilhaDupla* pd){
    if(pd != NULL){
        free(pd->dados);
        free(pd);
    }
}
 
int tamanho_PilhaDupla(PilhaDupla* pd, int p){
    if(pd == NULL) return -1;
    if(p == 1) return pd->qnt1;
    if(p == 2) return pd->capacidade - pd->p2_topo;
    return -1; 
}
 
int PilhaDupla_cheia(PilhaDupla* pd){
    if(pd == NULL) return -1;
    return pd->qnt1 == pd->p2_topo;
    /*o vetor está cheio se as duas pilhas se encostarem, isto é, se a próx pos de inserção da p1 for o topo da p2*/
}
 
int insere_PilhaDupla(PilhaDupla* pd, int p, struct aluno al){
    if(pd == NULL || (p != 1 && p != 2)) return 0;
    if(PilhaDupla_cheia(pd)) return 0;
    if(p == 1){
        pd->dados[pd->qnt1] = al;
        pd->qnt1++;
    } else {
        pd->p2_topo--;
        pd->dados[pd->p2_topo] = al;
    }
    return 1;
}
 
int remove_PilhaDupla(PilhaDupla* pd, int p){
    if(pd == NULL) return 0;
    if(p == 1){
        if(pd->qnt1 == 0) return 0;
        pd->qnt1--;
        return 1;
    }
    if(p == 2){
        if(pd->p2_topo == pd->capacidade) return 0;
        pd->p2_topo++;
        return 1;
    }
    return 0; 
}
 
int consulta_topo_PilhaDupla(PilhaDupla* pd, int p, struct aluno *al){
    if(pd == NULL || al == NULL) return 0;
    if(p == 1){
        if(pd->qnt1 == 0) return 0;
        *al = pd->dados[pd->qnt1 - 1];
        return 1;
    }
    if(p == 2){
        if(pd->p2_topo == pd->capacidade) return 0;
        *al = pd->dados[pd->p2_topo];
        return 1;
    }
    return 0; 
}


/*b)capacidade=5
    insere 10 em p1: |10| - - - -|  (retorno: 1, qnt1: 1, p2_topo: 5)
    insere 90 em p2: |10| - - - |90|  (retorno: 1, qnt1: 1, p2_topo: 4)
    insere 20 em p1: |10 20| - - |90|  (retorno: 1, qnt1: 2, p2_topo: 4)
    insere 80 em p2: |10 20| - |80 90|  (retorno: 1, qnt1: 2, p2_topo: 3)
    insere 30 em p1: |10 20 30||80 90|  (retorno: 1, qnt1: 3, p2_topo: 3)
    insere 70 em p2: |10 20 30||80 90|  (retorno: 0, qnt1: 3, p2_topo: 3) (Pilha cheia)
    remove topo p2 : |10 20 30| 80 |90|  (retorno: 1, qnt1: 3, p2_topo: 4)
    insere 40 em p1: |10 20 30 40||90|  (retorno: 1, qnt1: 4, p2_topo: 4)


c)
    uma PilhaDupla de capacidade 8 permite que suas duas pilhas internas crescam dinamicamente até a quantidade de elementos da outra pilha. Dessa forma, diferentemente de duas pilhas padrão, elas não se limitam a 4 elementos. Pode-se fazer 5 inserções em p1, por exemplo, desde que p2 tenha menos de 4 elementos, e virce-versa.
    Pode haver o comportamento inverso. Se uma pilha está bem mais empilhada do que outra dentro do vetor da PilhaDupla, essa outra não vai conseguir inserir os 4 elementos, já 2 pilhas padrão independentes sempre conseguirão empilhar até 4 elementos, desde que sua capacidade seja 4.


d)
    o custo de cada operação é O(1), pois n há loop nem deslocamento, apenas comparações e atribuições. 
    Uma aplicação seria por exemplo Desfazer e refazer. Cada um é uma pilha, onde sempre que remove de um joga para a outro (o tamanho de uma pilha cresce e o da outra diminui). E essa organização é essencial, pq permite que as duas pilha crescam dinamicamante até a capacidade máxima.
*/