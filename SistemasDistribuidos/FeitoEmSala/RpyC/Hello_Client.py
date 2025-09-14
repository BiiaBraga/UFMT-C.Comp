import os
import rpyc

def rpyc_call():
    conn = rpyc.connect('localhost', 8888)

    my_name = os.getpid()

    myval = conn.root.say_hello(my_name)
    print("RPyC client received: ", myval)

    myval = conn.root.say_hello_again(my_name)
    print("RPyC client received: ", myval)

    conn.close()

if __name__ == '__main__':
    rpyc_call()