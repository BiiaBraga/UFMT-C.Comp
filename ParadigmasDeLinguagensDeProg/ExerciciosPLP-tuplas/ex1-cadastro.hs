type Pessoa = (String, Int, Float, Char)

pess :: Int->Pessoa
pess x
        |x==1 = ("Rosa", 27, 1.66,'F')
        |x==2 = ("João", 26, 1.85,'M')
        |x==3 = ("Maria", 67, 1.55,'F')
        |x==4 = ("Jose", 48, 1.78, 'M')
        |x==5 = ("Paulo", 24, 1.93, 'M')
        |x==6 = ("Clara", 38, 1.70,'F')
        |x==7 = ("Bob", 12, 1.45, 'M')
        |x==8 = ("Rosana", 31, 1.58,'F')
        |x==9 = ("Daniel", 75, 1.74, 'M')
        |x==10 = ("Jocileide", 21, 1.69,'F')
        |otherwise = ("Acabou!",0, 0.0, 'x')
	
maiorIdade :: Int->Int
maiorIdade x
        |x==1 = 1
        |otherwise = maior (x) (maiorIdade(x-1))
	
maior::Int->Int->Int
maior x y
        |x1>=y1 = x
        |otherwise = y
                  where
                        x1 = idade (pess x)
                        y1 = idade (pess y)

idade :: Pessoa->Int
idade (_, x, _, _) = x

idadeMedia :: Int -> Float
idadeMedia n = fromIntegral (somaIdades n) / fromIntegral n

somaIdades :: Int -> Int
somaIdades n = sum [idade (pess i) | i <- [1..n]]

mascSup25 :: Int -> Int
mascSup25 n = length [sexo | (_, idade, _, sexo) <- map pess [1..n], sexo == 'M', idade > 25]