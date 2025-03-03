create database UNIVERSIDADE;

use UNIVERSIDADE;

create table ALUNO(
nome varchar(32) not null,
numero_aluno int not null,
tipo_aluno int not null,
curso char(7) not null,
primary key (numero_aluno)
);

create table DISCIPLINA(
nome_disciplia varchar(16) not null,
numero_disciplina varchar(7) not null,
credito int not null,
departamento char(7) not null,
primary key (numero_disciplina)
);

create table TURMA(
identificacao_turma int not null,
numero_disciplina varchar(7) not null,
semestre int not null,
ano int not null,
professor varchar(32) not null,
primary key (identificacao_turma)
);

create table HISTORICO_ESCOLAR(
numero_aluno int not null,
identificacao_turma int not null,
nota char(1),
primary key (numero_aluno)
);

create table PRE_REQUISITO(
numero_disciplina varchar(7) not null,
numero_pre_requisito varchar(7) not null,
primary key (numero_pre_requisito)
);

alter table HISTORICO_ESCOLAR add constraint idTurma_HIST foreign key (identificacao_turma) references TURMA(identificacao_turma) on delete cascade on update cascade; 

alter table TURMA add constraint numDisc_TURMA foreign key (numero_disciplina) references  DISCIPLINA(numero_disciplina) on delete cascade on update cascade;

alter table PRE_REQUISITO add constraint numDisc_PRE_REQUISITO foreign key (numero_disciplina) references DISCIPLINA(numero_disciplina) on delete cascade on update cascade;

alter table HISTORICO_ESCOLAR add constraint id_aluno_HIST foreign key (numero_aluno) references ALUNO(numero_aluno) on delete cascade on update cascade;
