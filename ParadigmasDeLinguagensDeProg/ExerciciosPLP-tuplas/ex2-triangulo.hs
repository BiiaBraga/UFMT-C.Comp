triangulo :: (Float, Float, Float) -> (String, Float)
triangulo (a, b, c)
    | a + b > c && a + c > b && b + c > a = (tipoTriangulo (a, b, c), a + b + c)
    | otherwise = ("Não é um triângulo", 0)

tipoTriangulo :: (Float, Float, Float) -> String
tipoTriangulo (a, b, c)
    | a == b && b == c = "Equilatero"
    | a == b || a == c || b == c = "Isosceles"
    | otherwise = "Escaleno"

