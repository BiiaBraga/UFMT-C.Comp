# Imports essenciais
import torch
from torch import nn, optim
from torchvision import datasets, transforms, models
from torch.utils.data import DataLoader
from sklearn.metrics import classification_report
from tqdm import tqdm
import numpy as np
import time

# Detectar GPU
dispositivo = torch.device("cuda" if torch.cuda.is_available() else "cpu")
print("Usando:", dispositivo)

# Conversor para RGB se necessário
class ConversorRGB:
    def __call__(self, img):
        return img.repeat(3, 1, 1) if img.shape[0] == 1 else img

# Transformações por tipo de rede
def get_transform(tipo, treino=True):
    if tipo == "lenet":
        base = [transforms.ToTensor()]
        if treino:
            base.insert(0, transforms.RandomHorizontalFlip())
        base.append(transforms.Normalize((0.5,), (0.5,)))
        return transforms.Compose(base)

    elif tipo == "cifar":
        base = [transforms.ToTensor()]
        if treino:
            base = [transforms.RandomHorizontalFlip(), transforms.RandomCrop(32, padding=4)] + base
        base.append(transforms.Normalize((0.5,) * 3, (0.5,) * 3))
        return transforms.Compose(base)

    elif tipo == "pretreinada":
        base = [transforms.ToTensor(), ConversorRGB()]
        if treino:
            base.insert(0, transforms.RandomCrop(32, padding=4))
            base.insert(0, transforms.RandomHorizontalFlip())
        base.append(transforms.Normalize((0.5,) * 3, (0.5,) * 3))
        base.append(transforms.Resize(224))
        return transforms.Compose(base)

# Datasets e carregadores
def montar_dataloaders(tipo_transf):
    batch = 64
    tipos = {"EMNIST": 47, "CIFAR-10": 10, "CIFAR-100": 100}
    base_path = './data'
    dataloaders = {'train': {}, 'test': {}}

    for nome, _ in tipos.items():
        if nome == "EMNIST":
            split = 'balanced'
            treino_set = datasets.EMNIST(base_path, split=split, train=True, download=True,
                                         transform=get_transform(tipo_transf, True))
            teste_set = datasets.EMNIST(base_path, split=split, train=False, download=True,
                                        transform=get_transform(tipo_transf, False))
        elif nome == "CIFAR-10":
            treino_set = datasets.CIFAR10(base_path, train=True, download=True,
                                          transform=get_transform(tipo_transf, True))
            teste_set = datasets.CIFAR10(base_path, train=False, download=True,
                                         transform=get_transform(tipo_transf, False))
        else:
            treino_set = datasets.CIFAR100(base_path, train=True, download=True,
                                           transform=get_transform(tipo_transf, True))
            teste_set = datasets.CIFAR100(base_path, train=False, download=True,
                                          transform=get_transform(tipo_transf, False))

        dataloaders['train'][nome] = DataLoader(treino_set, batch_size=batch, shuffle=True)
        dataloaders['test'][nome] = DataLoader(teste_set, batch_size=batch, shuffle=False)

    return dataloaders

# Definição da LeNet customizada
class RedeLeNet(nn.Module):
    def __init__(self, saidas, tamanho=28):
        super().__init__()
        canais = 1 if saidas == 47 else 3
        self.camada_conv = nn.Sequential(
            nn.Conv2d(canais, 6, 5), nn.ReLU(), nn.MaxPool2d(2),
            nn.Conv2d(6, 16, 5), nn.ReLU(), nn.MaxPool2d(2)
        )
        red_dim = ((tamanho - 5 + 1) // 2)
        red_dim = ((red_dim - 5 + 1) // 2)
        self.flatten = 16 * red_dim * red_dim
        self.camada_fc = nn.Sequential(
            nn.Linear(self.flatten, 120), nn.ReLU(),
            nn.Linear(120, 84), nn.ReLU(),
            nn.Linear(84, saidas)
        )

    def forward(self, x):
        x = self.camada_conv(x)
        x = x.view(-1, self.flatten)
        return self.camada_fc(x)

# Carregar modelos transferidos
def pegar_modelo(nome_modelo, n_classes):
    if nome_modelo == "VGG16":
        modelo = models.vgg16(weights='DEFAULT')
        modelo.classifier[6] = nn.Linear(modelo.classifier[6].in_features, n_classes)
    elif nome_modelo == "ResNet50":
        modelo = models.resnet50(weights='DEFAULT')
        modelo.fc = nn.Linear(modelo.fc.in_features, n_classes)
    else:
        raise ValueError("Modelo não suportado")
    return modelo

# Treinamento e avaliação
def executar_treinamento(modelo, loader_treino, loader_teste, loss, opt, epocas=10):
    modelo.to(dispositivo)
    inicio = time.time()

    for ep in range(epocas):
        modelo.train()
        soma_loss = 0
        barra = tqdm(loader_treino, desc=f"Treinando {ep+1}/{epocas}")
        for X, y in barra:
            X, y = X.to(dispositivo), y.to(dispositivo)
            opt.zero_grad()
            saida = modelo(X)
            l = loss(saida, y)
            l.backward()
            opt.step()
            soma_loss += l.item()
            barra.set_postfix(loss=soma_loss / (barra.n + 1))
        print(f"Época {ep+1}: Loss médio = {soma_loss / len(loader_treino):.4f}")

    modelo.eval()
    y_true, y_pred = [], []
    with torch.no_grad():
        for X, y in loader_teste:
            X, y = X.to(dispositivo), y.to(dispositivo)
            pred = modelo(X).argmax(dim=1)
            y_true.extend(y.cpu().numpy())
            y_pred.extend(pred.cpu().numpy())

    rel = classification_report(y_true, y_pred, output_dict=True)
    fim = time.time()

    return {
        'acuracia': np.mean(np.array(y_true) == np.array(y_pred)) * 100,
        'precisao': rel['macro avg']['precision'] * 100,
        'revocacao': rel['macro avg']['recall'] * 100,
        'f1': rel['macro avg']['f1-score'] * 100,
        'tempo': time.strftime("%H:%M:%S", time.gmtime(fim - inicio)),
        'loss': soma_loss / len(loader_treino)
    }

# Execução principal
if __name__ == "__main__":
    configs = [
        ("LeNet", "EMNIST", 47, "lenet"),
        ("LeNet", "CIFAR-10", 10, "cifar"),
        ("LeNet", "CIFAR-100", 100, "cifar"),
        ("VGG16", "EMNIST", 47, "pretreinada"),
        ("VGG16", "CIFAR-10", 10, "pretreinada"),
        ("VGG16", "CIFAR-100", 100, "pretreinada"),
        ("ResNet50", "EMNIST", 47, "pretreinada"),
        ("ResNet50", "CIFAR-10", 10, "pretreinada"),
        ("ResNet50", "CIFAR-100", 100, "pretreinada"),
    ]

    for nome_modelo, base_dados, classes, transf in configs:
        print(f"\n### Treinamento: {nome_modelo} com {base_dados}")
        dados = montar_dataloaders(transf)
        if nome_modelo == "LeNet":
            tamanho_entrada = 28 if base_dados == "EMNIST" else 32
            modelo = RedeLeNet(classes, tamanho=tamanho_entrada)
            optimizador = optim.Adam(modelo.parameters(), lr=0.001)
        else:
            modelo = pegar_modelo(nome_modelo, classes)
            optimizador = optim.Adam(modelo.parameters(), lr=0.0001)
        criterio = nn.CrossEntropyLoss()

        metricas = executar_treinamento(modelo, dados['train'][base_dados], dados['test'][base_dados],
                                        criterio, optimizador, epocas=10)

        print(f"\n--- Resultado para {nome_modelo} em {base_dados} ---")
        for chave, valor in metricas.items():
            print(f"{chave.capitalize()}: {valor}")
