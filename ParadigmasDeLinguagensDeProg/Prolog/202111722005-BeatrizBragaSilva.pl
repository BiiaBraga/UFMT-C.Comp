masculino(Manuel).
masculino(Anibal).
masculino(Jose).
masculino(Fernando).
masculino(Franscisco).
masculino(Alvaro).
masculino(Carlos).
masculino(Paulo).
masculino(Ricardo).
masculino(Daniel).
masculino(Samuel).

feminino(Maria).
feminino(Alzira).
feminino(Marta).
feminino(Diana).
feminino(Celia).
feminino(Delfina).
feminino(Zulmira).
feminino(Fatima).
feminino(Sara).
feminino(Adriana).

casados(Manuel, Maria).
casados(Anibal, Alzira).
casados(Jose, Marta).
casados(Fernando, Diana).
casados(Alvaro, Celia).
casados(Zulmira, Carlos).
casados(Paulo, Fatima).

progenitor(Manuel, Marta).
progenitor(Maria, Marta).
progenitor(Manuel, Fernando).
progenitor(Maria, Fernando).
progenitor(Anibal, Diana).
progenitor(Alzira, Diana).
progenitor(Anibal, Francisco).
progenitor(Alzira, Francisco).
progenitor(Anibal, Alvaro).
progenitor(Alzira, Alvaro).
progenitor(Jose, Delfina).
progenitor(Marta, Delfina).
progenitor(Fernando, Carlos).
progenitor(Diana, Carlos).
progenitor(Fernando, Paulo).
progenitor(Diana, Paulo).
progenitor(Alvaro, Sara).
progenitor(Celia, Sara).
progenitor(Zulmira, Ricardo).
progenitor(Carlos, Ricardo).
progenitor(Zulmira, Daniel).
progenitor(Carlos, Daniel).
progenitor(Paulo, Adriana).
progenitor(Fatima, Adriana).
progenitor(Paulo, Samuel).
progenitor(Fatima, Samuel).

descendente_direto(Manuel, Marta, Maria).
descendente_direto(Manuel, Fernando, Maria).
descendente_direto(Anibal, Diana, Alzira).
descendente_direto(Anibal, Franscisco, Alzira).
descendente_direto(Anibal, Alvaro, Alzira).
descendente_direto(Jose, Delfina, Marta).
descendente_direto(Fernando, Carlos, Diana).
descendente_direto(Fernando, Paulo, Diana).
descendente_direto(Alvaro, Sara, Celia).
descendente_direto(Zulmira, Ricardo, Carlos).
descendente_direto(Zulmira, Daniel, Carlos).
descendente_direto(Paulo, Adriana, Fatima).
descendente_direto(Paulo, Samuel, Fatima).

filho(X,Y):- progenitor(Y,X), masculino(X).
filha(X,Y):- progenitor(Y,X), feminino(X).

mae(X,Y):- progenitor(X,Y), feminino(X).
pai(X,Y):- progenitor(X,Y), masculino(X).

avoM(X,Y):- pai(X,Z), progenitor(Z,Y). 
avoF(X,Y):- mae(X,Z), progenitor(Z,Y). 

neto(X,Y):- masculino(X), (avoF(Y,X); avoM(Y,X)).
neta(x,Y):- feminino(X), (avoF(Y,X); avoM(Y,X)).

irma(X,Y):- progenitor(Z,X), progenitor(Z,Y), feminino(X).
irmao(X,Y):- progenitor(Z,X), progenitor(Z,Y), masculino(X).

tio(X,Y):- masculino(X), (irmao(X,Z); irma(X,Z)), progenitor(Z,Y).
tia(X,Y):- feminino(X), (irmao(X,Z); irma(X,Z)), progenitor(Z,Y).

sobrinho(X,Y):- masculino(X), (tio(Y,X); tia(Y,X)).
sobrinha(X,Y):- feminino(X), (tio(Y,X); tia(Y,X)).

primo(X,Y):- masculino(X), (tio(Z,X); tia(Z,X)), progenitor(Z, Y).
prima(X,Y):- feminino(X), (tio(Z,X); tia(Z,X)), progenitor(Z, Y).

cunhado(X,Y):-  (irmao(X,Z), casados(Y,Z)) ; (masculino(X), casado(Z,X), irma(Z,Y)).
cunhada(X,Y):-  (irma(X,Z), casados(Y,Z)) ; (feminino(X), casado(Z,X), irmao(Z,Y)).

antepassado(X,Y):- progenitor(X,Y).
antepassado(X,Y):- progenitor(X,Z), antepassado(Z,Y).

descendente(X,Y):- progenitor(Y,X).
descendente(X,Y):- progenitor(X,Z), descendente(Y,Z).
