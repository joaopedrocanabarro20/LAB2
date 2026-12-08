#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include "arvore.h"

static void ler_string(const char* msg, char* dest, size_t tam){
    printf("%s", msg);
    if(fgets(dest, (int)tam, stdin) == NULL){
        dest[0] = '\0';
        return;
    }
    dest[strcspn(dest, "\n")] = '\0';
}

static int ler_int(const char* msg){
    char buf[64];
    char* fim;
    long v;

    while(true){
        printf("%s", msg);
        if(fgets(buf, sizeof(buf), stdin) == NULL){
            return 0;
        }
        v = strtol(buf, &fim, 10);
        if(fim != buf && (*fim == '\n' || *fim == '\0')){
            return (int)v;
        }
        printf("Entrada invalida. Digite um numero inteiro.\n");
    }
}

static void mostra_menu(void){
    printf("\n========== MENU ==========\n");
    printf("1 - Inserir curso\n");
    printf("2 - Excluir curso\n");
    printf("3 - Imprimir arvore de cursos\n");
    printf("4 - Inserir aluno em um curso\n");
    printf("5 - Excluir aluno de um curso\n");
    printf("6 - Imprimir alunos de um curso\n");
    printf("7 - Imprimir vinculos aluno/curso\n");
    printf("0 - Sair\n");
    printf("==========================\n");
}

static void op_insere_curso(arv_c* arvore){
    char nome[50], centro[50];
    int codigo = ler_int("Codigo do curso: ");
    ler_string("Nome do curso: ", nome, sizeof(nome));
    ler_string("Centro: ", centro, sizeof(centro));

    curso* novo = cria_curso(codigo, nome, centro);
    if(novo == NULL){
        printf("Erro ao criar curso.\n");
        return;
    }
    if(insere_curso(arvore, novo)){
        printf("Curso inserido!\n");
    } else {
        printf("Ja existe um curso com esse codigo.\n");
    }
}

static void op_remove_curso(arv_c* arvore){
    int codigo = ler_int("Codigo do curso a excluir: ");
    if(remove_curso(arvore, codigo)){
        printf("Curso removido!\n");
    } else {
        printf("Curso nao encontrado.\n");
    }
}

static void op_insere_aluno(arv_c* arvore){
    int codigo = ler_int("Codigo do curso: ");
    curso* c = busca_curso(arvore, codigo);
    if(c == NULL){
        printf("Curso nao encontrado.\n");
        return;
    }

    char nome[50];
    int matricula = ler_int("Matricula: ");
    ler_string("Nome do aluno: ", nome, sizeof(nome));
    int ano = ler_int("Ano de ingresso: ");

    aluno* novo = cria_aluno(matricula, nome, ano);
    if(novo == NULL){
        return;
    }
    if(insere_aluno(c, novo)){
        printf("Aluno inserido!\n");
    }
}

static void op_remove_aluno(arv_c* arvore){
    int codigo = ler_int("Codigo do curso: ");
    curso* c = busca_curso(arvore, codigo);
    if(c == NULL){
        printf("Curso nao encontrado.\n");
        return;
    }
    int matricula = ler_int("Matricula do aluno a excluir: ");
    remove_aluno(c, matricula);
}

static void op_imprime_alunos(arv_c* arvore){
    int codigo = ler_int("Codigo do curso: ");
    curso* c = busca_curso(arvore, codigo);
    if(c == NULL){
        printf("Curso nao encontrado.\n");
        return;
    }
    imprime_alunos(c);
}

int main(void){
    arv_c* arvore = inicializa_arvore();
    if(arvore == NULL){
        return 1;
    }

    int opcao;
    do {
        mostra_menu();
        opcao = ler_int("Opcao: ");

        switch(opcao){
            case 1: op_insere_curso(arvore);    break;
            case 2: op_remove_curso(arvore);    break;
            case 3: imprime_cursos(arvore);     break;
            case 4: op_insere_aluno(arvore);    break;
            case 5: op_remove_aluno(arvore);    break;
            case 6: op_imprime_alunos(arvore);  break;
            case 7: imprime_vinculos(arvore);   break;
            case 0: printf("Encerrando...\n");  break;
            default: printf("Opcao invalida!\n");
        }
    } while(opcao != 0);

    libera_arvore(arvore);
    return 0;
}