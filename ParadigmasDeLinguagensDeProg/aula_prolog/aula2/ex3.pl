construir(X,Y,[X|Y]).
membro(X, [X|C]).
membro(X, [Y|C]):- membro(X,C).

conc([],L,L).
conc([X|L1],L2,[X|L3]):- conc(L1,L2,L3).