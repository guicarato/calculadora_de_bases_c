#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <ctype.h>

int decimal (int base2, long long int p, int rest[64]){
    int div;
    int i;
    
    if (base2 == 2)
        div = 2;
    else if(base2 == 3)
        div = 8;
    else if (base2 == 4)
        div = 16;
    else if (base2 == 1)
        div = 10;

    if ( p == 0){
        rest[0] = 0;
        return 1;
    }

    for ( i = 0; p > 0; i++){
        rest[i] = p % div;
        p /= div;
    }
    return i;
}

long long int decimaltot (int base, char n[32]){
    int pot, valor;
    long long int tot = 0;
    if (base == 2)
        pot = 2;
    else if(base == 3)
        pot = 8;
    else if(base == 4)
        pot = 16;
    else if (base == 1)
        pot = 10;
    
    for (int f = 0; n[f]; f++){
        if (n[f] >= '0' && n[f] <='9')
            valor = n[f] - '0';
        else
            valor = toupper(n[f]) - 'A' + 10;
       
        tot = tot * pot + valor ;
    }

    return tot;
}

int main (void){
    int base, base2, rest[64];
    char nome[20], n[32], re, nome1[20];
    
    do{   
        system("cls"); 
        do{
            //base original.
            do{
                printf ("qual a base que o seu numero esta?\n");
                printf ("(1) - decimal\n(2) - binario\n(3) - octal\n(4) - hexadecimal\n");
                scanf ("%d", &base);

                if (base < 1 || base > 4){
                    printf ("comando invalido, aperte enter para tentar novamente.");
                    while (getchar() != '\n');
                    getchar();
                    system("cls");
                }
            }while (base < 1 || base > 4);
            system ("cls");
            
            //base futura
            do{
                printf ("digite a base para a qual voce quer fazer a conversao.\n");
                printf("(1) - decimal\n(2) - binario\n(3) - octal\n(4) - hexadecimal\n");
                scanf("%d", &base2);

                if (base2 < 1 || base2 > 4){
                    printf("comando invalido, aperte enter para tentar novamente.\n");
                    while(getchar() != '\n');
                    getchar();
                    system("cls");
                }
            }while (base2 < 1 || base2 > 4);

            if (base == base2){
                printf ("por favor, digite bases diferentes para fazer a conversao.\naperte enter para tentar novamente.");
                while (getchar() != '\n');
                getchar();
                system("cls");
            }
        }while (base == base2);
        system("cls");

        // Limpa o \n que sobrou do scanf das bases antes de entrar no fluxo do número
        while (getchar() != '\n');

        int t;
        do{
            t = 0;
            printf ("digite um numero: ");

            int l = 0;
            char c;
            while ((c = getchar()) != '\n'){
                if (c != ' '){
                    if(l < 31){
                        n[l] = c;
                        l++;
                    }
                }
                if (c == ' ')
                    t++;
            }
            n[l] = '\0';

            if(t != 0){
                printf("ERRO: nao de espaco entre os algarismos digitados.\n");
                printf("aperte enter para tentar novamente\n");
                getchar(); // Pausa estritamente necessária
                system("cls");
            }
            else{
                if (base == 1){
                    for (int r = 0; n[r] != '\0'; r++){
                        if( n[r] < '0' || n[r] > '9'){
                            t++;
                            break;
                        }
                    }
                    if (t != 0){
                        printf ("a base decimal so aceita numeros entre 0 e 9. aperte enter para tentar novamente.\n");
                        getchar(); // Pausa corrigida
                        system("cls");
                    }
                }
                else if (base == 2){
                    for (int r = 0; n[r] != '\0'; r++){
                        if( n[r] != '0' && n[r] != '1'){
                            t++;
                            break;
                        }
                    }
                    if (t != 0){
                        printf ("a base binaria so aceita numeros entre 0 e 1. aperte enter para tentar novamente.\n");
                        getchar(); // Pausa corrigida
                        system("cls");
                    }
                }
                else if (base == 3){
                    for (int r = 0; n[r] != '\0'; r++){
                        if( n[r] < '0' || n[r] > '7'){
                            t++;
                            break;
                        }
                    }
                    if (t != 0){
                        printf ("a base octal so aceita numeros entre 0 e 7. aperte enter para tentar novamente.\n");
                        getchar(); // Pausa corrigida
                        system("cls");
                    } 
                } // <-- CHAVE CORRIGIDA AQUI: Ela fechou o bloco "else if (base == 3)" salvando a compilação
                else if (base == 4){
                    for (int r = 0; n[r] != '\0'; r++){
                        if( !(n[r] >= '0' && n[r] <= '9') && !(toupper(n[r]) >= 'A' && toupper(n[r]) <= 'F')){
                            t++;
                            break;
                        }
                    }
                    if (t != 0){
                        printf ("a base hexadecimal so aceita numeros entre 0 e 15(F). aperte enter para tentar novamente.\n");
                        getchar(); // Pausa corrigida
                        system("cls");
                    }
                }
            }
        }while (t != 0);

        long long int p = decimaltot (base, n);

        if (base2 == 1)
            strcpy(nome, "decimal");
        else if (base2 == 2)
            strcpy (nome, "binario");
        else if (base2 == 3)
            strcpy (nome, "octal");
        else
            strcpy(nome, "hexadecimal");

        if (base == 1)
            strcpy(nome1, "decimal");
        else if (base == 2)
            strcpy (nome1, "binario");
        else if (base == 3)
            strcpy (nome1, "octal");
        else
            strcpy(nome1, "hexadecimal");
        
        //conversao
        int o = decimal (base2, p, rest);

        printf ("%s em %s para %s = ", n, nome1, nome);
        
        for (int j = o - 1; j >= 0; j--){
            if (rest[j] < 10)
                printf("%d", rest[j]);
            else if (rest [j] >=10)
                printf ("%c", rest[j] - 10 + 'A');
        }
        
        printf ("\naperte enter para continuar.");
        getchar();
        system("cls");

        do{
            printf ("\nvoce gostaria de fazer uma nova conversao?\n(s) - sim\n(n) - nao\n");
            scanf (" %c", &re);
            if (re !='s' && re != 'n' && re != 'N' && re != 'S'){
                printf("comando invalido, aperte enter para tentar novamente");
                while(getchar() != '\n');
                getchar();
                system("cls");
            }
        }while (re != 's' && re != 'S' && re != 'n' && re != 'N');
    
    } while (re == 's' || re == 'S');
    printf("fim do programa!");

    return 0;
}