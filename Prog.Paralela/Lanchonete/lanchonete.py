import time
import random
import threading
from concurrent.futures import ThreadPoolExecutor
from queue import Queue

class Lanchonete:
    def __init__(self, max_chapas):
        self.fila_pedidos = Queue()
        self.max_chapas = max_chapas
    
    def adicionar_pedido(self, nome, tempo_preparo):
        self.fila_pedidos.put((nome, tempo_preparo))
        print(f"Pedido {nome} adicionado à fila pelo atendente.")
    
    def atendente(self, pedidos):
        for nome, tempo in pedidos:
            self.adicionar_pedido(nome, tempo)
    
    def preparar_pedido(self):
        while not self.fila_pedidos.empty():
            nome, tempo_preparo = self.fila_pedidos.get()
            print(f"Preparando pedido {nome}...")
            time.sleep(tempo_preparo)
            print(f"Pedido {nome} pronto!")
            self.fila_pedidos.task_done()
    
    def iniciar(self, pedidos):
        atendente_thread = threading.Thread(target=self.atendente, args=(pedidos,))
        atendente_thread.start()
        atendente_thread.join()
        
        with ThreadPoolExecutor(max_workers=self.max_chapas) as executor:
            futures = [executor.submit(self.preparar_pedido) for _ in range(self.max_chapas)]
            for future in futures:
                future.result()
        
        print("Todos os pedidos foram finalizados!")

if __name__ == "__main__":
    lanchonete = Lanchonete(max_chapas=3)
    pedidos = [
        ("Hambúrguer", random.randint(2, 5)),
        ("Batata Frita", random.randint(1, 3)),
        ("Milkshake", random.randint(3, 6)),
        ("Cachorro-Quente", random.randint(2, 4)),
        ("Pizza", random.randint(5, 7)),
        ("Esfiha", random.randint(2, 4)),
        ("Salgado", random.randint(1, 3)),
        ("Açaí", random.randint(3, 5)),
        ("Frango Frito", random.randint(4, 6)),
        ("Lasanha", random.randint(6, 8)),
    ]
    
    lanchonete.iniciar(pedidos)