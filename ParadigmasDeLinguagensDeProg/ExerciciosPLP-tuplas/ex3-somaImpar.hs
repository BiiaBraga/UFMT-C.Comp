somaP :: Int -> Int
somaP n = somaImpar n 0

somaImpar :: Int -> Int -> Int
somaImpar 0 soma = soma
somaImpar n soma
    | odd n && n /= 0 = somaImpar (n - 1) (soma + n)
    | otherwise = somaImpar (n - 1) soma