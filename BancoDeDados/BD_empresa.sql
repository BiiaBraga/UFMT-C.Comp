use empresa;

create table FUNCIONARIO(
Pnome varchar(15) not null,
Minicial char,
Unome varchar(15) not null,
Cpf char(11) not null,
Datanasc date,
Endereco varchar(30),
Sexo char,
Salario decimal(10,2),
Cpf_supervisor char(11),
Dnr INT,
primary Key (Cpf),
constraint supervFUNC
	foreign key (Cpf_supervisor) references FUNCIONARIO(Cpf)
		on delete set null on update cascade
);
     
create table DEPARTAMENTO(
Dnome varchar(15) not null,
Dnumero Int not null,
Cpf_gerente char(11),
Data_inicio_gerente date,
primary key(Dnumero),
unique(Dnome),
constraint gerenteDEPARTAMENTO 
	foreign key(Cpf_gerente) references FUNCIONARIO(Cpf)
		on delete set null on update cascade
);

create table LOCALIZACAO_DEP (
Dnumero 	INT NOT NULL,
Dlocal VARCHAR(15) NOT NULL,
primary key (Dnumero, Dlocal),
constraint DnumLOCAL_DEP
	foreign key (Dnumero) references DEPARTAMENTO (Dnumero)
		on delete cascade on update cascade
);

create table PROJETO (
Projnome VARCHAR(15) NOT NULL,
Projnumero INT NOT NULL,
Projlocal VARCHAR(15),
Dnum INT,
primary key (Projnumero),
unique (Projnome),
constraint DnumPROJETO
	foreign key (Dnum) references DEPARTAMENTO (Dnumero)
		on delete set null on update cascade
);

create table TRABALHA_EM (
Fcpf CHAR(9) NOT NULL,
Pnr INT NOT NULL,
Horas DECIMAL(3,1) NOT NULL,
primary key (Fcpf, Pnr),
constraint FcpfTRABALHA_EM
	foreign key (Fcpf) references FUNCIONARIO(Cpf)
		on delete cascade on update cascade,
constraint PnrTRABALHA_EM        
	foreign key (Pnr) references PROJETO(Projnumero)
		on delete cascade on update cascade
);

create table DEPENDENTE(
Fcpf CHAR(11) NOT NULL,
Nome_dependente VARCHAR(15) NOT NULL,
Sexo CHAR,
Datanasc DATE,
Parentesco VARCHAR(8),
primary key (Fcpf, Nome_dependente),
constraint FcpfDEPENDENTE
	foreign key (Fcpf) references FUNCIONARIO(Cpf)
		on delete cascade on update cascade
);

ALTER TABLE FUNCIONARIO add constraint DnrFUNC foreign key (Dnr) references DEPARTAMENTO(Dnumero) on delete set null on update cascade;

