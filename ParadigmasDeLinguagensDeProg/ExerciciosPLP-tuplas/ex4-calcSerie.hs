serie :: (Float, Int) -> Float
serie (x, n) = serieRecursiva x n 1 0

serieRecursiva :: Float -> Int -> Int -> Float -> Float
serieRecursiva _ 0 _ soma = soma
serieRecursiva x n termo soma
    | even termo = serieRecursiva x (n - 1) (termo + 1) (soma + x / fromIntegral termo)
    | otherwise = serieRecursiva x (n - 1) (termo + 1) (soma + fromIntegral termo / x)
