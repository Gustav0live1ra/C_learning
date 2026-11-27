#include <stdio.h>
#include <string.h>
#include "PilhaChar.h"

int verifica_delimitadores(const char *expr){
    if(expr == NULL) return 0;
    if(expr[0] == '\0') return 1;
    char c;
    Pilha *pi = cria_Pilha(strlen(expr));
    if(pi == NULL) return 0;
    for(int i=0; expr[i] != '\0'; i++){
        switch(expr[i]){
            case '(':
            case '{':
            case '[':
                insere_Pilha(pi,expr[i]);
                break;
            case ')':
                if(!consulta_topo_Pilha(pi,&c) || c != '('){
                    libera_Pilha(pi);
                    return 0;
                }
                remove_Pilha(pi);
                break;
            case '}':
                if(!consulta_topo_Pilha(pi,&c) || c != '{'){
                    libera_Pilha(pi);
                    return 0;
                } 
                remove_Pilha(pi);
                break;
            case ']':
                if(!consulta_topo_Pilha(pi,&c) || c != '['){
                    libera_Pilha(pi);
                    return 0;
                }
                remove_Pilha(pi);
                break;
            default:
                continue;   
        }
    }
    int r = Pilha_vazia(pi); //se sobrou delimitadores abertos
    libera_Pilha(pi);
    return r;
}

int main (){
    printf("%d",verifica_delimitadores("(({a[b(c)d]e})(a{b[c]b}a))"));
    return 0;
}

/*  a) as mudanças foram: o tipo do vetor dados na definição da struct pilha, o parâmetro em insere_Pilha e em consulta_topo_Pilha, o #include "PilhaChar.h" e a definição da struct aluno, que saiu.
    c) a pilha precisa ter a capacidade do tamanho da expressão, pois assim fica garantido que até no pior caso onde a expressão é somente simbolos de abertura(ex: [[[[[ ) a pilha conseguirá armazenar todos os elementos necessários.
    d) não resolveria, pois além de uma variável qnt que incrementa e decrementa seria necessário verificar a ordem de abertura e fechamento de cada simbolo, uma variável qnt só cobriria a parte da pilha ficar vazia no final, mas não identificaria se os simbolos foram fechados na ordem correta, como no caso da expressão ([)], a variável qnt retornaria 1 pq não sobraria nd na pilha, mesmo com a ordem de fechamento dos simbolos errada.
*/