from OpenGL.GL import *
from OpenGL.GLUT import *

#pip install pyopengl
#
#se n funcionar, entrar em:
#https://www.lfd.uci.edu/~gohlke/pythonlibs/
#encontrar versão do PyOpenGL e PyOpenGL_accelerate

i = 0.0

def display():
    glClear(GL_COLOR_BUFFER_BIT)
    glColor3f(1.0, 0.0, 0.0)
    glBegin(GL_POLYGON)
    glVertex2f(-1.0, -1.0)
    glColor3f(0.0, i, 0.0)
    glVertex2f(1.0, -1.0)
    glColor3f(0.0, 0.0, i)
    glVertex2f(1.0, 1.0)
    glColor3f(i, i, i)
    i += 0.1
    glEnd()
    
    
    glFlush()

def animacao(value):
    glutPostRedisplay()
    glutTimerFunc(30, animacao,1)

glutInit()
glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB)
glutInitWindowSize(350, 350)
glutInitWindowPosition(100, 100)
wind = glutCreateWindow("hello")
glClearColor(0.0, 0.0, 0.0, 0.0)
glutDisplayFunc(display)
glutTimerFunc(30,animacao,1)
glutMainLoop()
