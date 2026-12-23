# Program 8: Draw a square using OpenGL and animate it to rotate continuously around its center using PyOpenGL
# Simple rotating square using PyOpenGL + GLUT

from OpenGL.GL import *
from OpenGL.GLUT import *
from OpenGL.GLU import *
import sys

# rotation angle (degrees)
angle = 0.0

# window size
WIN_W, WIN_H = 600, 600


def init():
    glClearColor(0.9, 0.95, 1.0, 1.0)  # light sky background
    glShadeModel(GL_FLAT)
    # 2D orthographic projection: keep square aspect ratio simple
    glMatrixMode(GL_PROJECTION)
    glLoadIdentity()
    # coordinate system: -1..1 in both axes
    glOrtho(-1.0, 1.0, -1.0, 1.0, -1.0, 1.0)
    glMatrixMode(GL_MODELVIEW)


def display():
    global angle
    glClear(GL_COLOR_BUFFER_BIT)
    glLoadIdentity()
    # Move to center (we draw square centered at origin anyway),
    # but showing explicit translation-rotation-translation pattern:
    glPushMatrix()
    # rotate around Z axis at the origin
    glRotatef(angle, 0.0, 0.0, 1.0)
    # draw a filled square centered at origin (size 0.6)
    side = 0.6
    half = side / 2.0
    glColor3f(0.2, 0.6, 0.86)  # bluish fill
    glBegin(GL_QUADS)
    glVertex2f(-half, -half)
    glVertex2f(half, -half)
    glVertex2f(half, half)
    glVertex2f(-half, half)
    glEnd()
    # optional: draw a border for clarity
    glColor3f(0.05, 0.2, 0.3)
    glLineWidth(2.0)
    glBegin(GL_LINE_LOOP)
    glVertex2f(-half, -half)
    glVertex2f(half, -half)
    glVertex2f(half, half)
    glVertex2f(-half, half)
    glEnd()
    glPopMatrix()
    glutSwapBuffers()


def idle():
    """Update angle and request redisplay — keeps animation smooth."""
    global angle
    angle += 0.6  # degrees per frame; change for speed
    if angle >= 360.0:
        angle -= 360.0
    glutPostRedisplay()  # request redraw


def reshape(w, h):
    # Keep the projection square to avoid distortion
    side = min(w, h)
    glViewport((w - side) // 2, (h - side) // 2, side, side)


def keyboard(key, x, y):
    # close on ESC or q
    if key == b'\x1b' or key == b'q':
        glutLeaveMainLoop()
        sys.exit(0)


def main():
    glutInit(sys.argv)
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB)
    glutInitWindowSize(WIN_W, WIN_H)
    glutInitWindowPosition(100, 100)
    glutCreateWindow(b"Rotating Square - PyOpenGL")
    init()
    glutDisplayFunc(display)
    glutReshapeFunc(reshape)
    glutKeyboardFunc(keyboard)
    glutIdleFunc(idle)  # continuous animation
    glutMainLoop()


if __name__ == "__main__":
    main()
