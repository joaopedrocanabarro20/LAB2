#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "arvore.h"

static bool insere_rec(curso** atual, curso* novo);
static void libera_alunos(curso* c);
static void imprime_vinculos_rec(curso* atual);
static void libera_arvore_rec(curso* atual);

struct Aluno
{
    int matricula;
    char nome[50];
    int ano_ingresso;
    aluno* prox;
};

struct Lista{
    aluno* inicio;
};

struct Curso
{
    int ABB;
    char centro[50];
    char nome[50];

    lista_alunos alunos;

    curso* esq;
    curso* dir;
};

struct arv_curso{
    curso* raiz;
};

arv_c* inicializa_arvore(void){
    arv_c* arvore = malloc(sizeof(arv_c));
    if (arvore == NULL)
    {
        printf("Erro de alocação\n");
        return NULL;
    }
    arvore->raiz = NULL;
    return arvore;
}

curso* cria_curso(int abb, const char* nome, const char* centro){
    curso* c = malloc(sizeof(curso));
    if (c == NULL)
    {
        return NULL;
    }
    c->alunos.inicio = NULL;
    c->ABB = abb;
    snprintf(c->nome, sizeof(c->nome), "%s", nome);
    snprintf(c->centro, sizeof(c->centro), "%s", centro);
    c->esq = NULL;
    c->dir = NULL;
    return c;
}

static bool insere_rec(curso** atual, curso* novo){
    if (*atual == NULL){
        *atual = novo;
        return true;
    }

    if(novo->ABB < (*atual)->ABB){
        return insere_rec(&(*atual)->esq, novo);
    }

    if(novo->ABB > (*atual)->ABB){
        return insere_rec(&(*atual)->dir, novo);
    }

    free(novo);
    return false;
}

bool insere_curso(arv_c* arvore, curso* novo){
    if (novo == NULL || arvore == NULL){
        free(novo);
        return false;
    }

    return insere_rec(&arvore->raiz, novo);
}

static curso* busca_curso_rec(curso* c, int codigo){
    if (c == NULL)
    {
        return NULL;
    }
    if(c->ABB == codigo){
        return c;
    }
    if (c->ABB > codigo)
    {
        return busca_curso_rec(c->esq, codigo);
    }
    return busca_curso_rec(c->dir, codigo);
}

curso* busca_curso(arv_c* arvore, int codigo){
    if(arvore == NULL || arvore->raiz == NULL){
        return NULL;
    }
    return busca_curso_rec(arvore->raiz, codigo);
}

void imprime_cursos_rec(curso* atual){
    if (atual == NULL)
    {
        return;
    }
    imprime_cursos_rec(atual->esq);
    printf("Código: %d\n", atual->ABB);
    printf("Nome: %s\n", atual->nome);
    printf("Centro: %s\n\n", atual->centro);
    imprime_cursos_rec(atual->dir);
}

void imprime_cursos(arv_c* arvore){
    if (arvore == NULL )
    {
        printf("Arvore inexistente\n");
        return;
    }
    if (arvore->raiz == NULL)
    {
        printf("Arvore vazia\n");
        return;
    }
    imprime_cursos_rec(arvore->raiz);
}

aluno* cria_aluno(int matricula, const char* nome, int ano){
    aluno* a = malloc(sizeof(aluno));
    if(a == NULL){
        printf("Memória insuficiente\n");
        return NULL;
    }
    a->matricula = matricula;
    snprintf(a->nome, sizeof(a->nome), "%s", nome);
    a->ano_ingresso = ano;
    a->prox = NULL;
    return a;
}

bool insere_aluno(curso* c, aluno* novo){
    if(c == NULL || novo == NULL){
        free(novo);
        return false;
    }

    aluno* atual = c->alunos.inicio;
    aluno* anterior = NULL;

    while(atual != NULL && atual->matricula < novo->matricula){
        anterior = atual;
        atual = atual->prox;
    }

    if(atual != NULL && atual->matricula == novo->matricula){
        printf("Matricula repetida\n");
        free(novo);
        return false;
    }

    novo->prox = atual;

    if(anterior == NULL){
        c->alunos.inicio = novo;
    }
    else{
        anterior->prox = novo;
    }

    return true;
}

void imprime_alunos(curso* c){
    if(c==NULL){
        printf("Curso não existe!\n");
        return;
    }
    if(c->alunos.inicio == NULL){
        printf("Nenhum Aluno Matriculado\n");
        return;
    }
    aluno* a = c->alunos.inicio;
    while (a != NULL)
    {
        printf("Matricula: %d\n", a->matricula);
        printf("Nome: %s\n", a->nome);
        printf("Ano de ingresso: %d\n\n", a->ano_ingresso);

        a=a->prox;
    }
}

bool remove_aluno(curso* c, int matricula){
    if(c == NULL){
        printf("Curso não existe!\n");
        return false;
    }
    if(c->alunos.inicio == NULL){
        printf("Nenhum Aluno Matriculado\n");
        return false;
    }
    aluno* a = c->alunos.inicio;
    aluno* ant = NULL;
    if (a->matricula == matricula)
    {
        c->alunos.inicio = a->prox;
        free(a);
        printf("Aluno removido!\n");
        return true;
    }

    while (a != NULL)
    {
        if (a->matricula == matricula)
        {
            ant->prox = a->prox;
            free(a);
            printf("Aluno removido!\n");
            return true;
        }
        ant = a;
        a = a->prox;
    }
    printf("Aluno não encontrado!\n");
    return false;
}

bool remove_cursos_rec(curso** atual, int codigo){
    if(*atual == NULL){
        return false;
    }

    if(codigo < (*atual)->ABB){
        return remove_cursos_rec(&(*atual)->esq, codigo);
    }

    if(codigo > (*atual)->ABB){
        return remove_cursos_rec(&(*atual)->dir, codigo);
    }

    curso* removido = *atual;

    if(removido->esq == NULL || removido->dir == NULL){

        curso* filho;

        if(removido->esq != NULL){
            filho = removido->esq;
        }
        else{
            filho = removido->dir;
        }

        *atual = filho;

        libera_alunos(removido);
        free(removido);

        return true;
    }

    curso** p_sucessor = &removido->dir;

    while((*p_sucessor)->esq != NULL){
        p_sucessor = &(*p_sucessor)->esq;
    }

    curso* sucessor = *p_sucessor;

    if(sucessor != removido->dir){
        *p_sucessor = sucessor->dir;
        sucessor->dir = removido->dir;
    }
    sucessor->esq = removido->esq;

    *atual = sucessor;

    libera_alunos(removido);
    free(removido);

    return true;
}

bool remove_curso(arv_c* arvore, int codigo){
    if (arvore == NULL )
    {
        printf("Arvore inexistente\n");
        return false;
    }
    if (arvore->raiz == NULL)
    {
        printf("Arvore vazia\n");
        return false;
    }
    return remove_cursos_rec(&arvore->raiz, codigo);
}

static void libera_alunos(curso* c){
    aluno* a = c->alunos.inicio;

    while(a != NULL){
        aluno* proximo = a->prox;
        free(a);
        a = proximo;
    }

    c->alunos.inicio = NULL;
}

static void imprime_vinculos_rec(curso* atual){
    if(atual == NULL){
        return;
    }
    imprime_vinculos_rec(atual->esq);

    for(aluno* a = atual->alunos.inicio; a != NULL; a = a->prox){
        printf("Matricula: %d | Aluno: %s | Curso: %s | Centro: %s\n",
               a->matricula, a->nome, atual->nome, atual->centro);
    }

    imprime_vinculos_rec(atual->dir);
}

void imprime_vinculos(arv_c* arvore){
    if(arvore == NULL){
        printf("Arvore inexistente\n");
        return;
    }
    if(arvore->raiz == NULL){
        printf("Arvore vazia\n");
        return;
    }
    imprime_vinculos_rec(arvore->raiz);
}

static void libera_arvore_rec(curso* atual){
    if(atual == NULL){
        return;
    }
    libera_arvore_rec(atual->esq);
    libera_arvore_rec(atual->dir);
    libera_alunos(atual);
    free(atual);
}

void libera_arvore(arv_c* arvore){
    if(arvore == NULL){
        return;
    }
    libera_arvore_rec(arvore->raiz);
    free(arvore);
}