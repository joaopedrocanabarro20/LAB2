#ifndef ARVORE_H
#define ARVORE_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

typedef struct Curso curso;
typedef struct Aluno aluno;
typedef struct arv_curso arv_c;
typedef struct Lista lista_alunos;

arv_c* inicializa_arvore(void);
curso* cria_curso(int abb, const char* nome, const char* centro);
curso* busca_curso(arv_c* arvore, int codigo);
aluno* cria_aluno(int matricula, const char* nome, int ano);

bool insere_curso(arv_c* arvore, curso* novo);
bool insere_aluno(curso* c, aluno* novo);
bool remove_aluno(curso* c, int matricula);
bool remove_curso(arv_c* arvore, int codigo);
bool remove_cursos_rec(curso** c, int codigo);

void imprime_cursos(arv_c* arvore);
void imprime_cursos_rec(curso* atual);
void imprime_alunos(curso* c);
void imprime_vinculos(arv_c* arvore);
void libera_arvore(arv_c* arvore);

#endif