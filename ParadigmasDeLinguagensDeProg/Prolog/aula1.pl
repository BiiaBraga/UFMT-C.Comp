progenitor(joao,jose).
progenitor(joao, ana).
progenitor(maria, jose).
progenitor(jose, julia).
progenitor(jose, iris).
progenitor(iris, jorge).

casados(manuel,maria).
casados(anibal, alzira).
casados(jose, marta).
casados(fernando, diana).
casados(alvaro, celia).
casados(carlos, zulmira).
casados(paulo, fatima).

masculino(joao).
masculino(jose).
masculino(jorge).
feminino(ana).
feminino(maria).
feminino(julia).
feminino(iris).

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
descendente(X,Y):- progenitor(Z,X), descendente(Y,Z).

