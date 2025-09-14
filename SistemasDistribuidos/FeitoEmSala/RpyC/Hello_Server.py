from rpyc.utils import server
import rpyc

class DoStuff(rpyc.Service):

    def exposed_say_hello(self, pid):
        print("RPyC server in say_hello, pid =", str(pid))
        return "Hello, %d!" % pid
    
    def exposed_say_hello_again(self, *args, **kwargs):
        print("RPyC server in say_hello_again, pid =", str(args[0]))
        return "Hello again, %d!" % args[0]
    
if __name__ == '__main__':
    server.OneShotServer(
        DoStuff,
        hostname = 'localhost', port=8888
    ).start()