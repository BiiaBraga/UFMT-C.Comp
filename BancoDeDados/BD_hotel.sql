CREATE DATABASE HOTEL;

USE HOTEL;

CREATE TABLE PESSOA (
    CPF VARCHAR(11) UNIQUE not null,
    Nome VARCHAR(20) not null,
    Telefone VARCHAR(20) not null,
    Tipo INT not null,
    primary key (CPF)
);

CREATE TABLE HOSPEDE (
    CPF_hospede VARCHAR(11) PRIMARY KEY,
    Dados_Pagamento VARCHAR(255),
    CONSTRAINT CPF_HOSPEDE
		FOREIGN KEY (CPF_hospede) REFERENCES PESSOA(CPF)
			on delete cascade on update cascade
);

CREATE TABLE FUNCIONARIO_FUNC(
    Funcao VARCHAR(100) PRIMARY KEY,
    Salario DECIMAL(7, 2) not null
);

CREATE TABLE FUNCIONARIO (
    CPF_funcionario VARCHAR(11) PRIMARY KEY,
    Funcao VARCHAR(100) not null,
    CONSTRAINT CPF_FUNC 
		FOREIGN KEY (CPF_funcionario) REFERENCES PESSOA(CPF)
			on delete cascade on update cascade,
	CONSTRAINT FUNCAO_FUNC 
		FOREIGN KEY (Funcao) REFERENCES FUNCIONARIO_FUNC(Funcao)
			on delete cascade on update cascade
);

CREATE TABLE RESERVA (
    ID_RESERVA INT PRIMARY KEY not null,
    Data_Checkin DATE not null,
    Data_Checkout DATE not null,
    Status_reserva BOOLEAN not null,
    CPF_hospede VARCHAR(11),
    CONSTRAINT HOSPEDE_RESERVA 
		FOREIGN KEY (CPF_hospede) REFERENCES PESSOA(CPF)
			on delete cascade on update cascade
);

CREATE TABLE QUARTOS (
    Num_Quarto INT PRIMARY KEY not null,
    Capacidade INT not null,
    Tipo VARCHAR(100) not null,
    Preco DECIMAL(10, 2) not null,
    Comodidades VARCHAR(255) not null,
    Disponibilidade BOOLEAN not null
);

CREATE TABLE HOSPEDAGEM (
    ID_Hospedagem INT PRIMARY KEY not null,
    ID_reserva INT not null,
    Status_hospedagem VARCHAR(50) not null,
    Valor_Total DECIMAL(10, 2) not null,
    CONSTRAINT IDreserva_Hospedagem 
		FOREIGN KEY (ID_reserva) REFERENCES Reserva(ID_RESERVA)
			on delete cascade on update cascade
);

CREATE TABLE SERVICOS_VALOR (
    Tipo_Servico VARCHAR(100) PRIMARY KEY not null,
    Valor_Servico DECIMAL(10, 2)
);

CREATE TABLE SERVICOS (
    ID_Servico INT PRIMARY KEY not null,
    Tipo_Servico VARCHAR(100) not null,
    Descricao VARCHAR(255) not null,
    ID_hospedagem INT not null,
    CPF_funcionario VARCHAR(11) UNIQUE not null,
    CONSTRAINT Servicos_Hospedagem 
		FOREIGN KEY (ID_hospedagem) REFERENCES HOSPEDAGEM(ID_Hospedagem) 
			on delete cascade on update cascade,
	CONSTRAINT tipoServico
		FOREIGN KEY (Tipo_servico) REFERENCES SERVICOS_VALOR(Tipo_servico) 
			on delete cascade on update cascade,
    CONSTRAINT Servicos_Funcionario 
		FOREIGN KEY (CPF_funcionario) REFERENCES PESSOA(CPF)
			on delete cascade on update cascade
);

CREATE TABLE POSSUI (
    ID_RESERVA INT not null,
    Num_Quarto INT not null,
    PRIMARY KEY (ID_RESERVA, Num_Quarto),
    CONSTRAINT RESERVA_POSSUI
		FOREIGN KEY (ID_RESERVA) REFERENCES RESERVA(ID_RESERVA)
			on delete cascade on update cascade,
    CONSTRAINT NumQuarto_POSSUI
		FOREIGN KEY (Num_Quarto) REFERENCES QUARTOS(Num_Quarto)
			on delete cascade  on update cascade
);
