#include <stdio.h>

int sequencia_valida(const char *s){
    if(s == NULL) return 0;
    int qnt=0;
    for(int i=0; s[i] != '\0'; i++){
        if(s[i] == 'I')
            qnt++;
        else //so pode ser I ou R
            qnt--;

        if (qnt < 0) // se em algum momento ocorrer mais R do que I
            return 0;
    }
    if(qnt) return 0; // se a qnt n for 0 no final
    return 1;
}

int main(){
    int r = sequencia_valida("IRIRIIRR");
    printf("%d", r);
    return 0;
}

/*a função não precisou de uma pilha, a variável qnt dentro da função simula a entrada e saída de elementos na pilha, incrementando a cada I e decrementando a cada R.*/