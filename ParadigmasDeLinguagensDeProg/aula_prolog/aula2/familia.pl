familia(
    pessoa(pedro,silva,data(1,abril,1930), empregado(cnn,1000)),
    pessoa(maria,silva,data(1,maio,1945), empregado(bnpp, 1230)),
    [
        pessoa(manoel,silva,data(10,setembro,1975), desempregado),
        pessoa(ana,silva,data(12,novembro,1981), empregado(bcc,800))
    ]
).

familia(
    pessoa(paulo,santos,data(1,janeiro,1955), empregado(abb,1200)),
    pessoa(ana,santos,data(1,maio,1955), desempregado),
    [
            pessoa(manoela,santos,data(10,setembro,1981), desempregado),
            pessoa(andre,santos,data(18,novembro,1978), empregado(bb,1100)),
            pessoa(carlos,santos,data(02,novembro,1981), empregado(cc,3200))
    ]
).

familia(
    pessoa(eddard,stark,data(31,março,1948), morto),
    pessoa(catelyn,stark,data(11,agosto,1953), morto),
    [
            pessoa(robb,santos,data(09,dezembro,1977), morto),
            pessoa(sansa,santos,data(01,junho,1979), empregado(conselheira,11000)),
            pessoa(arya,santos,data(06,janeiro,1991), empregado(assassina,8800)),
            pessoa(bran,santos,data(23,outubro,1991), empregado(vidente,1)),
            pessoa(rickson,santos,data(29,abril,1999), morto)
    ]
).

marido(X):- familia(X,_,_).
esposa(X):- familia(_,X,_).
filhos(X):- familia(_,_,Filhos), member(X, Filhos).
existe(pessoa):- marido(pessoa); esposa(pessoa); filhos(pessoa).
dataDeNasc(pessoa(_,_,Data,_),Data).
dt(Data):- existe(X), dataDeNasc(X,Data).
salario(pessoa(_,_,_,empregado(_,S)), S).
salario(pessoa(_,_,_,desempregado), 0).

/*QUESTÃO 1 - OBTER O NOME DE TODOS DO BANCO DE DADOS*/
nomes(X) :- familia(pessoa(Y, Z,_,_),_,_), atom_concat(Y, ' ', NomeCompleto), atom_concat(NomeCompleto, Z, X).
nomes(X) :- familia(_,pessoa(Y, Z,_,_),_), atom_concat(Y, ' ', NomeCompleto), atom_concat(NomeCompleto, Z, X).
nomes(X) :- filhos(pessoa(Y,Z,_,_)), atom_concat(Y, ' ', NomeCompleto), atom_concat(NomeCompleto, Z, X).

/*QUESTÃO 2 - ENCONTRAR TODOS OS FILHOS NASCIDOS EM 1981*/
filhosBydt(X, Ano):- filhos(pessoa(Y,Z,data(_,_,Ano),_)), atom_concat(Y, ' ', NomeCompleto), atom_concat(NomeCompleto, Z, X). 

/*QUESTÃO 3 - ENCONTRAR TODAS AS ESPOSAS EMPREGADAS*/ 
esposaEmpregada(X):- esposa(pessoa(Y,Z,_,empregado(_,_))), atom_concat(Y, ' ', NomeCompleto), atom_concat(NomeCompleto, Z, X).

/*QUESTÃO 4 - ENCONTRAR TODAS AS PESSOAS DESEMPREGADAS NASCIDAS ANTES DE 1962*/
pessoasDesempregada(X, AnoMax):- filhos(pessoa(Y,Z,data(_,_,Ano),desempregado)), Ano < AnoMax, atom_concat(Y, ' ', NomeCompleto), atom_concat(NomeCompleto, Z, X).
pessoasDesempregada(X, AnoMax):- familia(pessoa(Y,Z,data(_,_,Ano),desempregado),_,_), Ano < AnoMax, atom_concat(Y, ' ', NomeCompleto), atom_concat(NomeCompleto, Z, X).
pessoasDesempregada(X, AnoMax):- familia(_,pessoa(Y,Z,data(_,_,Ano),desempregado),_), Ano < AnoMax, atom_concat(Y, ' ', NomeCompleto), atom_concat(NomeCompleto, Z, X).

/*QUESTÃO 5 - ENCONTRAR AS PESSOAS NASCIDAS ANTES DE 1950 COM SALÁRIO INFERIOR A 5000*/
nascidoAntesSalario(X,AnoMax, SalarMax):- filhos(pessoa(Y,Z,data(_,_,Ano),empregado(_, Salar))), Ano < AnoMax, Salar < SalarMax, atom_concat(Y, ' ', NomeCompleto), atom_concat(NomeCompleto, Z, X). 
nascidoAntesSalario(X,AnoMax, _):- filhos(pessoa(Y,Z,data(_,_,Ano),desempregado)), Ano < AnoMax, atom_concat(Y, ' ', NomeCompleto), atom_concat(NomeCompleto, Z, X).
nascidoAntesSalario(X,AnoMax, _):- filhos(pessoa(Y,Z,data(_,_,Ano),morto)), Ano < AnoMax, atom_concat(Y, ' ', NomeCompleto), atom_concat(NomeCompleto, Z, X).
nascidoAntesSalario(X,AnoMax, SalarMax):- familia(pessoa(Y,Z,data(_,_,Ano),empregado(_, Salar)),_,_), Ano < AnoMax, Salar < SalarMax, atom_concat(Y, ' ', NomeCompleto), atom_concat(NomeCompleto, Z, X).
nascidoAntesSalario(X,AnoMax, _):- familia(pessoa(Y,Z,data(_,_,Ano),desempregado),_,_), Ano < AnoMax, atom_concat(Y, ' ', NomeCompleto), atom_concat(NomeCompleto, Z, X).
nascidoAntesSalario(X,AnoMax, _):- familia(pessoa(Y,Z,data(_,_,Ano),morto),_,_), Ano < AnoMax, atom_concat(Y, ' ', NomeCompleto), atom_concat(NomeCompleto, Z, X).
nascidoAntesSalario(X,AnoMax, SalarMax):- familia(_,pessoa(Y,Z,data(_,_,Ano),empregado(_, Salar)),_), Ano < AnoMax, Salar < SalarMax, atom_concat(Y, ' ', NomeCompleto), atom_concat(NomeCompleto, Z, X).
nascidoAntesSalario(X,AnoMax, _):- familia(_,pessoa(Y,Z,data(_,_,Ano),desempregado),_), Ano < AnoMax, atom_concat(Y, ' ', NomeCompleto), atom_concat(NomeCompleto, Z, X).
nascidoAntesSalario(X,AnoMax, _):- familia(_,pessoa(Y,Z,data(_,_,Ano),morto),_), Ano < AnoMax, atom_concat(Y, ' ', NomeCompleto), atom_concat(NomeCompleto, Z, X).

/*QUESTÃO 6 - OBTER O NOME DA FAMILIA QUE TEM NO MINIMO NUM/3 FILHOS*/
familiaMinimFilhos(X,Num):- familia(pessoa(_,X,_,_), _ , Filhos), length(Filhos, Tam),  Tam >= Num.

/*QUESTÃO 7 - ENCONTRAR A RENDA FAMILIA DE UMA CERTA FAMILIA */
rendaFamilia(X, R) :- familia(_, pessoa(_, X, _, _), Filhos), findall(Salario, (member(Filho, Filhos), salario(Filho, Salario)), Salarios), sum_list(Salarios, R).
              
/*QUESTÃO 8 - OBTER O NOME DA FAMILA QUE NÃO TEM FILHOS*/
familiaSemFilhos(X):- familia(pessoa(_,X,_,_),_,[]).

/*QUESTÃO 9 - ENCONTRAR TODOS OS FILHOS DESEMPREGADOS*/
filhosDesempregados(X):- filhos(pessoa(Y,Z,_,desempregado)), atom_concat(Y, ' ', NomeCompleto), atom_concat(NomeCompleto, Z, X).

/*QUESTÃO 10 - ENCONTRAR TODOS OS FILHOS CUJOS PAIS DIFEREM EM IDADE POR NO MINIMO 15 ANOS.*/
paisIdade(X,DiferMin):- familia(pessoa(_,Z,data(_,_,AnoPai),_),_,_), filhos(pessoa(Y,Z,data(_,_,AnoFilho),_)), Diferenca = AnoFilho - AnoPai, Diferenca >= DiferMin, atom_concat(Y, ' ', NomeCompleto), atom_concat(NomeCompleto, Z, X).