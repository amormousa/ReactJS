#include <GL/freeglut.h>
#include <cmath>
#include <cstdlib>

#pragma comment(lib, "opengl32.lib")
#pragma comment(lib, "glu32.lib")

// ==========================================
// DUALSENSE - STUDIO EDITION
// ==========================================

const float PI = 3.14159265f;

int W = 1280;
int H = 800;

float angle = 0;
float tilt = 15;
float zoom = 9;
float anim = 0;

float stickX = 0;
float stickY = 0;

float press[4] = {};

bool keys[256] = {};
bool autoRotate = true;
bool led = true;

// ==========================================
// MATERIALS
// ==========================================

void material(float r, float g, float b,
    float shine = 60)
{
    GLfloat specular[] = {
        .65f, .65f, .65f, 1
    };

    glColor3f(r, g, b);

    glMaterialfv(
        GL_FRONT_AND_BACK,
        GL_SPECULAR,
        specular
    );

    glMaterialf(
        GL_FRONT_AND_BACK,
        GL_SHININESS,
        shine
    );
}

void white()
{
    material(.94f, .95f, .98f, 85);
}

void black()
{
    material(.025f, .028f, .035f, 25);
}

// ==========================================
// BASIC 3D SHAPES
// ==========================================

void box(float x, float y, float z,
    float w, float h, float d)
{
    glPushMatrix();

    glTranslatef(x, y, z);
    glScalef(w, h, d);

    glutSolidCube(1);

    glPopMatrix();
}

void sphere(float x, float y, float z,
    float sx, float sy, float sz)
{
    glPushMatrix();

    glTranslatef(x, y, z);
    glScalef(sx, sy, sz);

    glutSolidSphere(1, 48, 32);

    glPopMatrix();
}

void cylinder(float x, float y, float z,
    float r, float h)
{
    glPushMatrix();

    glTranslatef(x, y, z);
    glRotatef(-90, 1, 0, 0);

    glutSolidCylinder(r, h, 48, 4);

    glPopMatrix();
}

void torus(float x, float y, float z,
    float inner, float outer)
{
    glPushMatrix();

    glTranslatef(x, y, z);
    glRotatef(90, 1, 0, 0);

    glutSolidTorus(inner, outer, 20, 48);

    glPopMatrix();
}

// ==========================================
// 3D TEXT
// ==========================================

void text3D(const char* text,
    float x, float y, float z,
    float size)
{
    glPushAttrib(
        GL_ENABLE_BIT |
        GL_LINE_BIT |
        GL_CURRENT_BIT
    );

    glDisable(GL_LIGHTING);

    glPushMatrix();

    glTranslatef(x, y, z);
    glScalef(size, size, size);

    glLineWidth(2);

    while (*text)
    {
        glutStrokeCharacter(
            GLUT_STROKE_ROMAN,
            *text++
        );
    }

    glPopMatrix();
    glPopAttrib();
}

// ==========================================
// CONTROLLER MAIN BODY
// ==========================================

void controllerBody()
{
    // Central black structure

    black();

    sphere(
        0, 0, 0,
        2.12f, .48f, 1.15f
    );

    // Left and right white grips

    for (int s = -1; s <= 1; s += 2)
    {
        glPushMatrix();

        glTranslatef(
            s * 1.48f,
            -.04f,
            .60f
        );

        glRotatef(s * 19, 0, 1, 0);

        // Black lower grip

        black();

        sphere(
            0, -.15f, .20f,
            .79f, .43f, 1.52f
        );

        // White outer shell

        white();

        sphere(
            0, .02f, 0,
            .80f, .49f, 1.55f
        );

        // Curved handle end

        sphere(
            0, -.07f, .78f,
            .60f, .40f, .83f
        );

        glPopMatrix();
    }

    // Upper white shell

    white();

    sphere(
        -1.28f, .07f, -.52f,
        .87f, .47f, .87f
    );

    sphere(
        1.28f, .07f, -.52f,
        .87f, .47f, .87f
    );

    // Central black face

    black();

    sphere(
        0, .13f, .62f,
        1.16f, .36f, .91f
    );

    // Lower central connector

    sphere(
        0, -.20f, .88f,
        .65f, .23f, .40f
    );
}

// ==========================================
// DIRECTIONAL PAD
// ==========================================

void dpad()
{
    glPushMatrix();

    glTranslatef(-1.35f, .49f, -.40f);

    black();

    cylinder(0, -.03f, 0, .43f, .08f);

    material(.15f, .16f, .18f, 90);

    box(0, .07f, -.23f, .23f, .15f, .27f);
    box(0, .07f, .23f, .23f, .15f, .27f);

    box(-.23f, .07f, 0, .27f, .15f, .23f);
    box(.23f, .07f, 0, .27f, .15f, .23f);

    // Direction marks

    glDisable(GL_LIGHTING);

    glColor3f(.75f, .77f, .80f);

    for (int i = 0; i < 4; i++)
    {
        glPushMatrix();

        glRotatef(i * 90, 0, 1, 0);

        glBegin(GL_TRIANGLES);

        glVertex3f(0, .151f, -.31f);
        glVertex3f(-.055f, .151f, -.21f);
        glVertex3f(.055f, .151f, -.21f);

        glEnd();

        glPopMatrix();
    }

    glEnable(GL_LIGHTING);

    glPopMatrix();
}

// ==========================================
// PLAYSTATION BUTTON SYMBOLS
// ==========================================

void symbol(int id)
{
    glPushAttrib(
        GL_ENABLE_BIT |
        GL_LINE_BIT |
        GL_CURRENT_BIT
    );

    glDisable(GL_LIGHTING);

    glLineWidth(2.5f);

    float y = .151f;

    // Triangle

    if (id == 0)
    {
        glColor3f(.20f, .85f, .40f);

        glBegin(GL_LINE_LOOP);

        glVertex3f(0, y, -.085f);
        glVertex3f(-.08f, y, .07f);
        glVertex3f(.08f, y, .07f);

        glEnd();
    }

    // Circle

    if (id == 1)
    {
        glColor3f(.95f, .20f, .30f);

        glBegin(GL_LINE_LOOP);

        for (int i = 0; i < 40; i++)
        {
            float a = i * 2 * PI / 40;

            glVertex3f(
                cosf(a) * .075f,
                y,
                sinf(a) * .075f
            );
        }

        glEnd();
    }

    // Cross

    if (id == 2)
    {
        glColor3f(.20f, .50f, 1);

        glBegin(GL_LINES);

        glVertex3f(-.065f, y, -.065f);
        glVertex3f(.065f, y, .065f);

        glVertex3f(.065f, y, -.065f);
        glVertex3f(-.065f, y, .065f);

        glEnd();
    }

    // Square

    if (id == 3)
    {
        glColor3f(.95f, .35f, .75f);

        glBegin(GL_LINE_LOOP);

        glVertex3f(-.07f, y, -.07f);
        glVertex3f(.07f, y, -.07f);
        glVertex3f(.07f, y, .07f);
        glVertex3f(-.07f, y, .07f);

        glEnd();
    }

    glPopAttrib();
}

// ==========================================
// INTERACTIVE FACE BUTTONS
// ==========================================

void faceButton(float x, float z, int id)
{
    glPushMatrix();

    // Button press translation

    glTranslatef(
        x,
        .49f - press[id] * .07f,
        z
    );

    // Button base

    black();

    cylinder(0, -.04f, 0, .165f, .05f);

    // Glossy button surface

    material(.17f, .18f, .21f, 120);

    cylinder(0, 0, 0, .145f, .15f);

    symbol(id);

    glPopMatrix();
}

void faceButtons()
{
    faceButton(1.35f, -.73f, 0);
    faceButton(1.68f, -.40f, 1);
    faceButton(1.35f, -.07f, 2);
    faceButton(1.02f, -.40f, 3);
}

// ==========================================
// ANALOG STICKS
// ==========================================

void analog(float x, float z, int id)
{
    glPushMatrix();

    glTranslatef(x, .40f, z);

    // Analog socket

    black();

    cylinder(0, 0, 0, .36f, .10f);

    material(.12f, .13f, .15f, 35);

    torus(0, .10f, 0, .035f, .30f);

    glTranslatef(0, .10f, 0);

    // Analog movement

    if (id == 0)
    {
        glRotatef(stickY, 1, 0, 0);
        glRotatef(stickX, 0, 0, 1);
    }

    // Stick stem

    black();

    cylinder(0, 0, 0, .11f, .24f);

    // Analog cap

    material(.055f, .06f, .07f, 20);

    cylinder(0, .20f, 0, .27f, .12f);

    sphere(
        0, .29f, 0,
        .26f, .06f, .26f
    );

    // Rubber outer ring

    material(.12f, .13f, .14f, 15);

    torus(0, .32f, 0, .035f, .23f);

    // Small grip details

    for (int i = 0; i < 32; i++)
    {
        float a = i * 2 * PI / 32;

        sphere(
            cosf(a) * .245f,
            .29f,
            sinf(a) * .245f,
            .022f, .025f, .022f
        );
    }

    glPopMatrix();
}

// ==========================================
// TOUCHPAD
// ==========================================

void touchpad()
{
    black();

    box(
        0, .46f, -.50f,
        1.68f, .15f, 1.04f
    );

    material(.10f, .11f, .14f, 35);

    box(
        0, .55f, -.50f,
        1.50f, .07f, .89f
    );

    // Touchpad surface details

    material(.13f, .14f, .17f, 15);

    for (int x = -6; x <= 6; x++)
    {
        for (int z = -3; z <= 3; z++)
        {
            box(
                x * .105f,
                .589f,
                -.50f + z * .11f,
                .012f, .005f, .012f
            );
        }
    }

    // Blue LED strips

    if (led)
    {
        glDisable(GL_LIGHTING);

        float glow =
            .75f + sinf(anim * 2) * .25f;

        glColor3f(.03f, glow * .65f, 1);

        box(
            -.83f, .55f, -.50f,
            .045f, .04f, 1.04f
        );

        box(
            .83f, .55f, -.50f,
            .045f, .04f, 1.04f
        );

        box(
            0, .55f, -.99f,
            1.62f, .04f, .035f
        );

        glEnable(GL_LIGHTING);
    }
}

// ==========================================
// L1 R1 L2 R2 BUTTONS
// ==========================================

void shoulderButtons()
{
    for (int s = -1; s <= 1; s += 2)
    {
        black();

        // L1 and R1

        sphere(
            s * 1.45f, .19f, -1.17f,
            .57f, .23f, .31f
        );

        // L2 and R2

        glPushMatrix();

        glTranslatef(
            s * 1.45f,
            -.18f,
            -1.23f
        );

        glRotatef(20, 1, 0, 0);

        sphere(
            0, 0, 0,
            .49f, .29f, .38f
        );

        glPopMatrix();

        // Button labels

        glPushMatrix();

        glTranslatef(
            s * 1.45f - .13f,
            .43f,
            -1.08f
        );

        glRotatef(-90, 1, 0, 0);

        glColor3f(.8f, .8f, .85f);

        text3D(
            s < 0 ? "L1" : "R1",
            0, 0, 0, .002f
        );

        glPopMatrix();
    }
}

// ==========================================
// CREATE AND OPTIONS BUTTONS
// ==========================================

void smallButtons()
{
    black();

    box(
        -.99f, .49f, -.87f,
        .14f, .10f, .30f
    );

    box(
        .99f, .49f, -.87f,
        .14f, .10f, .30f
    );

    // Small button marks

    glColor3f(.70f, .72f, .75f);

    for (int i = 0; i < 3; i++)
    {
        box(
            .99f,
            .545f,
            -.94f + i * .07f,
            .08f, .008f, .015f
        );
    }
}

// ==========================================
// CENTRAL BUTTON AND SPEAKER
// ==========================================

void centralButtons()
{
    black();

    // PlayStation button

    cylinder(0, .44f, .49f, .15f, .10f);

    glPushMatrix();

    glTranslatef(-.10f, .55f, .55f);
    glRotatef(-90, 1, 0, 0);

    glColor3f(.85f, .85f, .90f);

    text3D("PS", 0, 0, 0, .0016f);

    glPopMatrix();

    // Speaker holes

    material(.015f, .015f, .02f, 5);

    for (int i = -3; i <= 3; i++)
    {
        for (int j = 0; j < 3; j++)
        {
            cylinder(
                i * .085f,
                .48f,
                -.03f + j * .08f,
                .019f,
                .015f
            );
        }
    }

    // Microphone mute button

    material(.12f, .13f, .15f);

    box(
        0, .47f, .81f,
        .22f, .07f, .10f
    );

    // Orange microphone LED

    glDisable(GL_LIGHTING);

    glColor3f(1, .35f, .03f);

    box(
        0, .51f, .81f,
        .15f, .015f, .025f
    );

    glEnable(GL_LIGHTING);
}

// ==========================================
// USB-C PORT
// ==========================================

void usbPort()
{
    black();

    box(
        0, -.02f, -1.15f,
        .42f, .18f, .10f
    );

    material(.45f, .47f, .50f, 90);

    box(
        0, -.02f, -1.205f,
        .30f, .10f, .025f
    );

    black();

    box(
        0, -.02f, -1.225f,
        .23f, .055f, .025f
    );
}

// ==========================================
// COMPLETE CONTROLLER
// ==========================================

void controller()
{
    controllerBody();

    dpad();
    faceButtons();

    analog(-.72f, .58f, 0);
    analog(.72f, .58f, 1);

    touchpad();

    shoulderButtons();
    smallButtons();
    centralButtons();

    usbPort();
}

// ==========================================
// FLOATING CONTROLLER
// ==========================================

void floatingController()
{
    glPushMatrix();

    // Translation

    glTranslatef(
        0,
        1.7f + sinf(anim * 1.8f) * .12f,
        0
    );

    // Rotation

    glRotatef(angle, 0, 1, 0);

    glRotatef(tilt, 1, 0, 0);

    // Scaling

    glScalef(1.25f, 1.25f, 1.25f);

    controller();

    glPopMatrix();
}

// ==========================================
// STUDIO FLOOR
// ==========================================

void studio()
{
    material(.035f, .045f, .065f, 100);

    box(
        0, -.12f, 0,
        60, .20f, 60
    );

    // Soft artificial shadow

    glPushAttrib(
        GL_ENABLE_BIT |
        GL_COLOR_BUFFER_BIT |
        GL_DEPTH_BUFFER_BIT
    );

    glDisable(GL_LIGHTING);

    glEnable(GL_BLEND);

    glBlendFunc(
        GL_SRC_ALPHA,
        GL_ONE_MINUS_SRC_ALPHA
    );

    glDepthMask(GL_FALSE);

    for (int i = 0; i < 12; i++)
    {
        float r = 1 + i * .07f;

        glColor4f(0, 0, 0, .055f);

        glBegin(GL_TRIANGLE_FAN);

        glVertex3f(0, .005f, 0);

        for (int j = 0; j <= 80; j++)
        {
            float a = j * 2 * PI / 80;

            glVertex3f(
                cosf(a) * 2.1f * r,
                .005f,
                sinf(a) * 1.15f * r
            );
        }

        glEnd();
    }

    glPopAttrib();
}

// ==========================================
// PROFESSIONAL STUDIO LIGHTING
// ==========================================

void lighting()
{
    // Main white light

    GLfloat mainPos[] = {
        -5, 8, 6, 1
    };

    GLfloat mainDiffuse[] = {
        1, .98f, .95f, 1
    };

    GLfloat mainSpecular[] = {
        1, 1, 1, 1
    };

    glLightfv(
        GL_LIGHT0,
        GL_POSITION,
        mainPos
    );

    glLightfv(
        GL_LIGHT0,
        GL_DIFFUSE,
        mainDiffuse
    );

    glLightfv(
        GL_LIGHT0,
        GL_SPECULAR,
        mainSpecular
    );

    // Blue rim light

    GLfloat bluePos[] = {
        5, 4, -5, 1
    };

    GLfloat blueColor[] = {
        .12f, .40f, 1, 1
    };

    glLightfv(
        GL_LIGHT1,
        GL_POSITION,
        bluePos
    );

    glLightfv(
        GL_LIGHT1,
        GL_DIFFUSE,
        blueColor
    );

    glLightfv(
        GL_LIGHT1,
        GL_SPECULAR,
        blueColor
    );

    // Soft front fill light

    GLfloat fillPos[] = {
        0, 3, 8, 1
    };

    GLfloat fillColor[] = {
        .35f, .38f, .45f, 1
    };

    glLightfv(
        GL_LIGHT2,
        GL_POSITION,
        fillPos
    );

    glLightfv(
        GL_LIGHT2,
        GL_DIFFUSE,
        fillColor
    );
}

// ==========================================
// SCREEN TEXT
// ==========================================

void text(float x, float y,
    const char* s,
    void* font)
{
    glRasterPos2f(x, y);

    while (*s)
        glutBitmapCharacter(font, *s++);
}

void hud()
{
    glMatrixMode(GL_PROJECTION);

    glPushMatrix();
    glLoadIdentity();

    gluOrtho2D(0, W, 0, H);

    glMatrixMode(GL_MODELVIEW);

    glPushMatrix();
    glLoadIdentity();

    glPushAttrib(
        GL_ENABLE_BIT |
        GL_CURRENT_BIT
    );

    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);

    // Main title

    glColor3f(.95f, .96f, 1);

    text(
        35, H - 45,
        "DUALSENSE",
        GLUT_BITMAP_TIMES_ROMAN_24
    );

    glColor3f(.25f, .55f, 1);

    text(
        36, H - 70,
        "STUDIO EDITION",
        GLUT_BITMAP_HELVETICA_12
    );

    glColor3f(.65f, .70f, .78f);

    text(
        36, H - 92,
        "INTERACTIVE 3D PRODUCT EXPERIENCE",
        GLUT_BITMAP_HELVETICA_12
    );

    // Bottom controls

    glColor3f(.80f, .83f, .90f);

    text(
        25, 40,
        "A/D Rotate | W/S Tilt | +/- Zoom | SPACE Auto Rotate",
        GLUT_BITMAP_HELVETICA_12
    );

    text(
        25, 20,
        "1-4 Buttons | Arrows Analog | L LED | R Reset | ESC Exit",
        GLUT_BITMAP_HELVETICA_12
    );

    glPopAttrib();

    glPopMatrix();

    glMatrixMode(GL_PROJECTION);

    glPopMatrix();

    glMatrixMode(GL_MODELVIEW);
}

// ==========================================
// DISPLAY
// ==========================================

void display()
{
    glClearColor(
        .018f, .024f, .042f, 1
    );

    glClear(
        GL_COLOR_BUFFER_BIT |
        GL_DEPTH_BUFFER_BIT
    );

    glMatrixMode(GL_MODELVIEW);

    glLoadIdentity();

    // Product camera

    gluLookAt(
        0, 5.8f, zoom,
        0, 1.6f, 0,
        0, 1, 0
    );

    lighting();

    studio();

    floatingController();

    hud();

    glutSwapBuffers();
}

// ==========================================
// ANIMATION
// ==========================================

void update(int value)
{
    static int lastTime =
        glutGet(GLUT_ELAPSED_TIME);

    int now =
        glutGet(GLUT_ELAPSED_TIME);

    float dt =
        (now - lastTime) / 1000.f;

    lastTime = now;

    if (dt > .05f)
        dt = .05f;

    anim += dt;

    // Automatic rotation

    if (autoRotate)
        angle += 18 * dt;

    // Manual rotation

    if (keys['a'])
        angle -= 70 * dt;

    if (keys['d'])
        angle += 70 * dt;

    // Manual tilt

    if (keys['w'])
        tilt += 45 * dt;

    if (keys['s'])
        tilt -= 45 * dt;

    angle = fmodf(angle, 360);

    // Smooth button animation

    for (int i = 0; i < 4; i++)
    {
        float target =
            keys['1' + i] ? 1 : 0;

        press[i] +=
            (target - press[i]) * dt * 12;
    }

    // Analog return animation

    stickX *= expf(-dt * 3);
    stickY *= expf(-dt * 3);

    glutPostRedisplay();

    glutTimerFunc(16, update, 0);
}

// ==========================================
// KEYBOARD CONTROLS
// ==========================================

void keyboardDown(unsigned char key,
    int x, int y)
{
    if (key >= 'A' && key <= 'Z')
        key += 32;

    if (keys[key])
        return;

    keys[key] = true;

    switch (key)
    {
    case ' ':

        autoRotate = !autoRotate;
        break;

    case 'l':

        led = !led;
        break;

    case '+':
    case '=':

        if (zoom > 5.5f)
            zoom -= .5f;

        break;

    case '-':

        if (zoom < 16)
            zoom += .5f;

        break;

    case 'r':

        angle = 0;
        tilt = 15;
        zoom = 9;

        stickX = 0;
        stickY = 0;

        autoRotate = true;
        led = true;

        break;

    case 27:

        exit(0);
    }

    glutPostRedisplay();
}

void keyboardUp(unsigned char key,
    int x, int y)
{
    if (key >= 'A' && key <= 'Z')
        key += 32;

    keys[key] = false;
}

// ==========================================
// ANALOG CONTROL
// ==========================================

void specialKeys(int key, int x, int y)
{
    if (key == GLUT_KEY_LEFT)
        stickX = 30;

    if (key == GLUT_KEY_RIGHT)
        stickX = -30;

    if (key == GLUT_KEY_UP)
        stickY = -30;

    if (key == GLUT_KEY_DOWN)
        stickY = 30;

    glutPostRedisplay();
}

// ==========================================
// MOUSE ZOOM
// ==========================================

void mouse(int button, int state,
    int x, int y)
{
    if (state != GLUT_DOWN)
        return;

    if (button == 3 && zoom > 5.5f)
        zoom -= .5f;

    if (button == 4 && zoom < 16)
        zoom += .5f;

    glutPostRedisplay();
}

// ==========================================
// WINDOW RESIZE
// ==========================================

void reshape(int w, int h)
{
    W = w > 0 ? w : 1;
    H = h > 0 ? h : 1;

    glViewport(0, 0, W, H);

    glMatrixMode(GL_PROJECTION);

    glLoadIdentity();

    gluPerspective(
        45,
        (double)W / H,
        .1,
        100
    );

    glMatrixMode(GL_MODELVIEW);
}

// ==========================================
// INITIALIZATION
// ==========================================

void init()
{
    glEnable(GL_DEPTH_TEST);

    glEnable(GL_LIGHTING);

    glEnable(GL_LIGHT0);
    glEnable(GL_LIGHT1);
    glEnable(GL_LIGHT2);

    glEnable(GL_COLOR_MATERIAL);

    glEnable(GL_NORMALIZE);

   

    glColorMaterial(
        GL_FRONT_AND_BACK,
        GL_AMBIENT_AND_DIFFUSE
    );

    glShadeModel(GL_SMOOTH);

    GLfloat ambient[] = {
        .18f, .18f, .22f, 1
    };

    glLightModelfv(
        GL_LIGHT_MODEL_AMBIENT,
        ambient
    );

    glLightModeli(
        GL_LIGHT_MODEL_LOCAL_VIEWER,
        GL_TRUE
    );
}

// ==========================================
// MAIN FUNCTION
// ==========================================

int main(int argc, char** argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(
        GLUT_DOUBLE |
        GLUT_RGB |
        GLUT_DEPTH |
        GLUT_MULTISAMPLE
    );

    glutInitWindowSize(W, H);

    glutInitWindowPosition(80, 50);

    glutCreateWindow(
        "DualSense - Studio Edition"
    );

    init();

    glutDisplayFunc(display);

    glutReshapeFunc(reshape);

    glutKeyboardFunc(keyboardDown);

    glutKeyboardUpFunc(keyboardUp);

    glutSpecialFunc(specialKeys);

    glutMouseFunc(mouse);

    glutTimerFunc(16, update, 0);

    glutMainLoop();

    return 0;
}