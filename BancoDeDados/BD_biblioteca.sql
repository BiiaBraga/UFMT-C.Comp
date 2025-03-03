create database biblioteca;

use biblioteca;

create table LIVRO(
cod_livro int not null,
titulo varchar(20) not null,
nome_editora varchar(16) not null,
primary key (cod_livro)
);

create table AUTOR_LIVRO(
cod_livro int not null,
nome_autor varchar(16) not null,
primary key (cod_livro),
constraint IDlivro_AUTOR 
	foreign key (cod_livro) references LIVRO(cod_livro)
		on delete cascade on update cascade
);

create table EDITORA(
nome varchar(20) UNIQUE not null,
endereco varchar(32) not null,
telefone int not null,
primary key (nome)
);

create table LIVRO_COPIAS(
cod_livro int not null,
cod_unidade int not null,
qt_copias int not null,
primary key (cod_livro),
primary key (cod_livro),
constraint IDlivro_COPIAS 
	foreign key (cod_livro) references LIVRO(cod_livro)
		on delete cascade on update cascade
);

create table LIVRO_EMPRESTIMO(
cod_livro int not null,
cod_unidade int not null,
Nr_cartao int not null,
data_emprestimo date not null,
data_devolucao date not null,
primary key (cod_livro),
primary key (cod_unidade),
primary key (Nr_cartao),
constraint idLivro_emprestimo
	foreign key (cod_livro) references LIVRO(cod_livro)
		on delete cascade on update cascade
);

create table UNIDADE_BIBLIOTECA(
cod_unidade int not null,
nome_unidade varchar(12) not null,
endereco varchar(32) not null,
primary key (cod_unidade)
);

alter table LIVRO add constraint editora_LIVRO foreign key (nome_editora) references EDITORA(nome);

alter table LIVRO_COPIAS add constraint idUnidade_COPIAS foreign key (cod_unidade) references UNIDADE_BIBLIOTECA(cod_unidade);

alter table LIVRO_EMPRESTIMO add constraint idUnidade_EMPRESTIMO foreign key (cod_unidade) references UNIDADE_BIBLIOTECA(cod_unidade);

alter table LIVRO_EMPRESTIMO add constraint cartao_EMPRESTIMO foreign key (cod_unidade) references UNIDADE_BIBLIOTECA(cod_unidade);


