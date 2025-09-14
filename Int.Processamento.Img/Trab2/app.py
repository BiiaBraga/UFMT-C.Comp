import cv2
import numpy as np
import matplotlib.pyplot as plt

def read_img(path, grayscale=True):
    """
    Lê uma imagem e retorna um NumPy array float32 normalizado em [0,1].
    - grayscale=True  -> retorna (H, W)
    - grayscale=False -> retorna (H, W, 3) em RGB
    """

    if grayscale:
        img = cv2.imread(path, cv2.IMREAD_GRAYSCALE) # lê a imagem em modo cinza; retorna array 2D uint8 (0..255)

    else:
        img = cv2.imread(path, cv2.IMREAD_COLOR)     # lê a imagem colorida em BGR (padrão do OpenCV), uint8
        img = cv2.cvtColor(img, cv2.COLOR_BGR2RGB)   # converte de BGR (OpenCV) para RGB

    img = img.astype(np.float32) / 255.0             # converte para float32 e normaliza para [0,1] (faixa contínua)
    return img                                       # retorna (H,W) se cinza, ou (H,W,3) se colorida (RGB)

def save_img(img, path):
    """
    Recebe uma imagem float32 normalizada em [0,1] (cinza ou RGB) e salva em 'path'.
    """
    img = np.asarray(img)                    # garante que 'img' é um array NumPy
    img = np.clip(img, 0.0, 1.0)             # corta valores fora de [0,1] para evitar estouros ao escalar

    img_255 = (img * 255.0).round()          # reescala para [0,255] e arredonda para inteiros
    img_255 = img_255.astype(np.uint8)       # converte para uint8 (formato típico de arquivo de imagem)

    if img_255.ndim == 3 and img_255.shape[2] == 3:
        # Se for colorida em RGB, converte para BGR (padrão do OpenCV ao salvar)
        img_to_save = cv2.cvtColor(img_255, cv2.COLOR_RGB2BGR)
    else:
        # Se for cinza (2D), já está pronta
        img_to_save = img_255

    ok = cv2.imwrite(path, img_to_save)      # grava no disco; retorna True/False
    if not ok:
        raise IOError(f"Falha ao salvar a imagem em: {path}")  # erro amigável se não salvou
    return ok                                 # opcional: devolver True/False para quem chamou

def gamma(img, lambda_gamma):
    imagem = read_img(img, grayscale=False)
    saida = np.power(imagem, lambda_gamma)
    saida = np.clip(saida, 0.0, 1.0)

    return saida

def negative(img):
    
    imagem = read_img(img, grayscale=False)
    negat = 1.0 - imagem
    return negat

