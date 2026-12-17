#define _CRT_SECURE_NO_WARNINGS

#include <GL/freeglut.h>
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <fstream>
#include <utility>
#include <vector>

#pragma comment(lib,"opengl32.lib")
#pragma comment(lib,"glu32.lib")

// ============================================
// MTI DUALSENSE - BEYOND GRAVITY V1
// ============================================

const float PI = 3.14159265f;

int W = 1280;
int H = 800;

int cameraMode = 0;
int lastTime = 0;

float anim = 0;
float rotation = 0;
float rotationSpeed = 18;

float cameraAngle = 0;
float cameraHeight = 12;
float cameraDistance = 42;

float controllerScale = 3.5f;
float controllerHeight = 8;

float moveX = 0;
float moveZ = 0;

float stickX = 0;
float stickY = 0;

float buttonPress[4] = {};

bool night = false;
bool paused = false;
bool autoRotate = true;
bool energyEnabled = true;

bool keys[256] = {};

struct PortraitImage
{
    int width = 0;
    int height = 0;
    std::vector<unsigned char> pixels;
};

PortraitImage portraits[2];
int activePortrait = 0;

// ============================================
// BASIC GRAPHICS FUNCTIONS
// ============================================

float clamp(float v, float a, float b)
{
    return v < a ? a : v > b ? b : v;
}

void color(float r, float g, float b)
{
    glColor3f(r, g, b);
}

void box(float x, float y, float z,
         float w, float h, float d)
{
    glPushMatrix();

    glTranslatef(x, y, z);

    glScalef(w, h, d);

    glutSolidCube(1);

    glPopMatrix();
}

void ball(float x, float y, float z,
          float r)
{
    glPushMatrix();

    glTranslatef(x, y, z);

    glutSolidSphere(r, 24, 20);

    glPopMatrix();
}

void ellipsoid(float x, float y, float z,
               float sx, float sy, float sz)
{
    glPushMatrix();

    glTranslatef(x, y, z);

    glScalef(sx, sy, sz);

    glutSolidSphere(1, 40, 30);

    glPopMatrix();
}

void cylinder(float x, float y, float z,
              float radius, float height)
{
    glPushMatrix();

    glTranslatef(x, y, z);

    glRotatef(-90, 1, 0, 0);

    glutSolidCylinder(
        radius,
        height,
        32,
        4
    );

    glPopMatrix();
}

void label3D(const char* text,
             float x, float y, float z,
             float size)
{
    glPushAttrib(
        GL_ENABLE_BIT |
        GL_CURRENT_BIT |
        GL_LINE_BIT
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

// ============================================
// UNIVERSITY GROUND
// ============================================

void ground()
{
    color(.59f, .55f, .49f);

    box(
        0, -.25f, 0,
        110, .5f, 130
    );

    glDisable(GL_LIGHTING);

    color(.39f, .37f, .34f);

    glBegin(GL_LINES);

    for (int x = -54; x <= 54; x += 2)
    {
        glVertex3f(x, .012f, -64);
        glVertex3f(x, .012f, 64);
    }

    for (int z = -64; z <= 64; z += 2)
    {
        glVertex3f(-54, .012f, z);
        glVertex3f(54, .012f, z);
    }

    glEnd();

    // Decorative pavement pattern

    color(.47f, .44f, .40f);

    glBegin(GL_LINES);

    for (int x = -52; x < 54; x += 2)
    {
        for (int z = -62; z < 64; z += 2)
        {
            glVertex3f(x, .015f, z + 1);
            glVertex3f(x + 1, .015f, z);

            glVertex3f(x + 1, .015f, z);
            glVertex3f(x + 2, .015f, z + 1);

            glVertex3f(x + 2, .015f, z + 1);
            glVertex3f(x + 1, .015f, z + 2);

            glVertex3f(x + 1, .015f, z + 2);
            glVertex3f(x, .015f, z + 1);
        }
    }

    glEnd();

    glEnable(GL_LIGHTING);
}

// ============================================
// GREEN UNIVERSITY WINDOWS
// ============================================

void windowGlass(float x, float y, float z,
                 float w, float h)
{
    if (night)
        color(.40f, .65f, .32f);
    else
        color(.08f, .31f, .24f);

    box(x, y, z, w, h, .12f);

    color(.07f, .16f, .13f);

    for (int i = 0; i <= 4; i++)
    {
        float px = x - w / 2 + w * i / 4;

        box(
            px, y, z + .08f,
            .055f, h, .05f
        );
    }

    for (int i = 0; i <= 8; i++)
    {
        float py = y - h / 2 + h * i / 8;

        box(
            x, py, z + .08f,
            w, .055f, .05f
        );
    }
}

// ============================================
// UNIVERSITY STAIRS
// ============================================

void stairs(float width,
            float startZ,
            int count,
            float totalHeight)
{
    float stepHeight = totalHeight / count;

    for (int i = 0; i < count; i++)
    {
        float height = (i + 1) * stepHeight;

        float depth = (count - i) * .48f;

        color(.48f, .34f, .27f);

        box(
            0,
            height / 2,
            startZ + depth / 2,
            width,
            height,
            depth
        );

        color(.69f, .64f, .57f);

        box(
            0,
            height,
            startZ + depth / 2,
            width,
            .045f,
            depth
        );

        color(.83f, .78f, .69f);

        box(
            0,
            height - .04f,
            startZ + depth,
            width,
            .05f,
            .06f
        );
    }
}

// ============================================
// UNIVERSITY MAIN BUILDING
// ============================================

void mainBuilding(float x, float z,
                  float angle)
{
    glPushMatrix();

    glTranslatef(x, 0, z);

    glRotatef(angle, 0, 1, 0);

    // Red walls

    color(.68f, .22f, .14f);

    box(
        0, 10.5f, -5,
        64, 21, 10
    );

    // Side sections

    color(.63f, .19f, .12f);

    box(-23, 11.5f, -.3f, 15, 23, 1);
    box(23, 11.5f, -.3f, 15, 23, 1);

    // Roof

    color(.43f, .14f, .09f);

    box(
        0, 21.2f, -5,
        64.5f, .5f, 10.5f
    );

    // Tall green windows

    for (int i = -4; i <= 4; i++)
    {
        float wx = i * 6.5f;

        if (fabsf(wx) < 12)
        {
            windowGlass(
                wx, 17, .3f,
                3.4f, 5
            );
        }
        else
        {
            windowGlass(
                wx, 11, .3f,
                3.7f, 18
            );
        }
    }

    // Entrance platform

    color(.48f, .34f, .27f);

    box(
        0, .75f, 2.5f,
        23, 1.5f, 5
    );

    color(.68f, .63f, .57f);

    box(
        0, 1.5f, 2.5f,
        23, .05f, 5
    );

    stairs(23, 5, 6, 1.5f);

    // Entrance doors

    for (int i = -1; i <= 1; i++)
    {
        windowGlass(
            i * 5.5f,
            5.5f,
            .45f,
            4,
            8
        );
    }

    // Four golden columns

    for (int i = 0; i < 4; i++)
    {
        float cx = -9 + i * 6;

        color(.86f, .74f, .51f);

        cylinder(
            cx, 1.5f, 4.1f,
            .62f, 9
        );

        box(
            cx, 1.65f, 4.1f,
            1.65f, .35f, 1.65f
        );

        box(
            cx, 10.5f, 4.1f,
            1.65f, .45f, 1.65f
        );
    }

    // Golden beam

    color(.87f, .75f, .53f);

    box(
        0, 11, 3.3f,
        23.5f, 1, 5.2f
    );

    // Triangular entrance roof

    glBegin(GL_TRIANGLES);

    glNormal3f(0, 0, 1);

    glVertex3f(-11.75f, 11.5f, 6);
    glVertex3f(11.75f, 11.5f, 6);
    glVertex3f(0, 15.5f, 6);

    glEnd();

    // Roof border

    color(.66f, .52f, .31f);

    glPushMatrix();

    glTranslatef(-5.9f, 13.5f, 6.05f);

    glRotatef(18.7f, 0, 0, 1);

    box(0, 0, 0, 12.4f, .23f, .2f);

    glPopMatrix();

    glPushMatrix();

    glTranslatef(5.9f, 13.5f, 6.05f);

    glRotatef(-18.7f, 0, 0, 1);

    box(0, 0, 0, 12.4f, .23f, .2f);

    glPopMatrix();

    // University identity

    color(.30f, .13f, .07f);

    label3D(
        "MTI",
        -2.2f, 12.2f, 6.12f,
        .019f
    );

    glPopMatrix();
}

// ============================================
// SIDE UNIVERSITY BUILDINGS
// ============================================

void sideBuilding(float x, float z,
                  float angle, float width)
{
    glPushMatrix();

    glTranslatef(x, 0, z);

    glRotatef(angle, 0, 1, 0);

    color(.65f, .19f, .12f);

    box(
        0, 11, -5,
        width, 22, 10
    );

    color(.43f, .13f, .08f);

    box(
        0, 22.2f, -5,
        width + .4f, .5f, 10.4f
    );

    for (float wx = -width / 2 + 3;
         wx < width / 2 - 1;
         wx += 5.5f)
    {
        for (int floor = 0; floor < 4; floor++)
        {
            windowGlass(
                wx,
                3.5f + floor * 5,
                .15f,
                2.5f,
                2.8f
            );
        }

        color(.72f, .26f, .16f);

        box(
            wx - 2.4f,
            11,
            .2f,
            .7f,
            22,
            .7f
        );
    }

    glPopMatrix();
}

// ============================================
// SIDE BUILDING PASSAGES
// ============================================

void passage(float x, float z, float angle)
{
    glPushMatrix();

    glTranslatef(x, 0, z);

    glRotatef(angle, 0, 1, 0);

    color(.48f, .34f, .27f);

    box(
        0, .5f, -2.5f,
        6, 1, 5
    );

    stairs(6, 0, 5, 1);

    color(.65f, .19f, .12f);

    box(
        0, 4, -5,
        6, 8, .5f
    );

    windowGlass(
        0, 3, -4.65f,
        4, 4
    );

    glPopMatrix();
}

// ============================================
// PALM TREES
// ============================================

void palm(float x, float z)
{
    color(.44f, .30f, .17f);

    cylinder(x, 0, z, .23f, 6.5f);

    // Palm leaves

    for (int i = 0; i < 10; i++)
    {
        glPushMatrix();

        glTranslatef(x, 6.5f, z);

        glRotatef(
            i * 36 +
            sinf(anim * 1.4f + i) * 3,
            0, 1, 0
        );

        color(.12f, .37f, .15f);

        glBegin(GL_TRIANGLES);

        glNormal3f(0, 1, 0);

        glVertex3f(0, 0, 0);
        glVertex3f(-.55f, .5f, 1.6f);
        glVertex3f(0, -.8f, 3.3f);

        glVertex3f(0, 0, 0);
        glVertex3f(0, -.8f, 3.3f);
        glVertex3f(.55f, .5f, 1.6f);

        glEnd();

        glPopMatrix();
    }
}

// ============================================
// PLANTS AND FLOWER POTS
// ============================================

void plant(float x, float z)
{
    color(.48f, .20f, .12f);

    cylinder(x, 0, z, .48f, .65f);

    color(.12f, .35f, .10f);

    ball(x, .95f, z, .65f);
    ball(x + .4f, 1.2f, z, .4f);
    ball(x - .35f, 1.3f, z, .45f);

    color(.20f, .48f, .16f);

    ball(x, 1.5f, z, .45f);
}

// ============================================
// UNIVERSITY CAFETERIA
// ============================================

void cafe(float x, float z)
{
    color(.64f, .65f, .57f);

    box(
        x, 1.7f, z,
        6, 3.4f, 15
    );

    // Glass front

    color(.15f, .30f, .26f);

    box(
        x, 1.8f, z + 7.53f,
        4.5f, 2.5f, .1f
    );

    // Brown triangular roof

    color(.65f, .26f, .13f);

    glPushMatrix();

    glTranslatef(x, 3.4f, z);

    glBegin(GL_QUADS);

    glNormal3f(-.4f, .8f, 0);

    glVertex3f(-3.5f, 0, -8);
    glVertex3f(0, 1.5f, -8);
    glVertex3f(0, 1.5f, 8);
    glVertex3f(-3.5f, 0, 8);

    glNormal3f(.4f, .8f, 0);

    glVertex3f(0, 1.5f, -8);
    glVertex3f(3.5f, 0, -8);
    glVertex3f(3.5f, 0, 8);
    glVertex3f(0, 1.5f, 8);

    glEnd();

    glBegin(GL_TRIANGLES);

    glNormal3f(0, 0, 1);

    glVertex3f(-3.5f, 0, 8);
    glVertex3f(3.5f, 0, 8);
    glVertex3f(0, 1.5f, 8);

    glNormal3f(0, 0, -1);

    glVertex3f(3.5f, 0, -8);
    glVertex3f(-3.5f, 0, -8);
    glVertex3f(0, 1.5f, -8);

    glEnd();

    glPopMatrix();

    color(1, .9f, .7f);

    label3D(
        "MTI CAFE",
        x - 2.1f,
        2.9f,
        z + 7.65f,
        .007f
    );
}

// ============================================
// CAFETERIA TABLES AND UMBRELLAS
// ============================================

void table(float x, float z, int id)
{
    color(.19f, .16f, .14f);

    cylinder(x, 0, z, .07f, 1.1f);

    cylinder(x, 1.1f, z, .85f, .1f);

    cylinder(x, 1.2f, z, .04f, 1.6f);

    if (id % 2)
        color(.48f, .09f, .13f);
    else
        color(.31f, .40f, .34f);

    glPushMatrix();

    glTranslatef(x, 2.8f, z);

    glRotatef(-90, 1, 0, 0);

    glutSolidCone(1.9f, .55f, 24, 4);

    glPopMatrix();

    // Chairs

    for (int i = 0; i < 4; i++)
    {
        glPushMatrix();

        glTranslatef(x, 0, z);

        glRotatef(i * 90, 0, 1, 0);

        color(.15f, .15f, .16f);

        box(
            0, .48f, 1.25f,
            .55f, .12f, .55f
        );

        box(
            0, .83f, 1.5f,
            .55f, .7f, .08f
        );

        for (int s = -1; s <= 1; s += 2)
        {
            box(
                s * .2f, .22f, 1.08f,
                .07f, .45f, .07f
            );

            box(
                s * .2f, .22f, 1.43f,
                .07f, .45f, .07f
            );
        }

        glPopMatrix();
    }
}

// ============================================
// ANIMATED STUDENTS
// ============================================

void student(float x, float z,
             float angle, int id)
{
    glPushMatrix();

    glTranslatef(x, 0, z);

    glRotatef(angle, 0, 1, 0);

    float walk = sinf(anim * 3 + id) * 18;

    // Legs

    for (int s = -1; s <= 1; s += 2)
    {
        glPushMatrix();

        glTranslatef(s * .13f, .9f, 0);

        glRotatef(walk * s, 1, 0, 0);

        color(.10f, .13f, .19f);

        box(
            0, -.43f, 0,
            .19f, .86f, .22f
        );

        color(.06f, .06f, .07f);

        box(
            0, -.83f, .07f,
            .22f, .14f, .32f
        );

        glPopMatrix();
    }

    // Clothes

    float clothes[5][3] =
    {
        {.70f,.12f,.16f},
        {.15f,.30f,.65f},
        {.90f,.90f,.90f},
        {.12f,.12f,.15f},
        {.22f,.52f,.27f}
    };

    color(
        clothes[id % 5][0],
        clothes[id % 5][1],
        clothes[id % 5][2]
    );

    box(
        0, 1.2f, 0,
        .48f, .65f, .3f
    );

    // Arms

    for (int s = -1; s <= 1; s += 2)
    {
        glPushMatrix();

        glTranslatef(s * .32f, 1.43f, 0);

        glRotatef(-walk * s, 1, 0, 0);

        box(
            0, -.24f, 0,
            .14f, .5f, .16f
        );

        color(.74f, .52f, .36f);

        ball(0, -.53f, 0, .085f);

        color(
            clothes[id % 5][0],
            clothes[id % 5][1],
            clothes[id % 5][2]
        );

        glPopMatrix();
    }

    // Head

    color(.74f, .52f, .36f);

    ball(0, 1.75f, 0, .19f);

    color(.08f, .06f, .04f);

    ellipsoid(
        0, 1.85f, -.025f,
        .19f, .12f, .19f
    );

    glPopMatrix();
}

// ============================================
// COMPLETE MTI CAMPUS
// ============================================

void campus()
{
    ground();

    // Two identical main buildings

    mainBuilding(0, -38, 0);

    mainBuilding(0, 42, 180);

    // Left buildings

    sideBuilding(-32, -25, 90, 22);

    sideBuilding(-32, 0, 90, 22);

    sideBuilding(-32, 25, 90, 22);

    // Right buildings

    sideBuilding(32, -25, -90, 22);

    sideBuilding(32, 0, -90, 22);

    sideBuilding(32, 25, -90, 22);

    // Building passages

    passage(-32, -12.5f, 90);

    passage(-32, 12.5f, 90);

    passage(32, -12.5f, -90);

    passage(32, 12.5f, -90);

    // Cafeterias on both sides

    cafe(-24, -14);

    cafe(24, -14);

    // Decorations on both sides

    for (int s = -1; s <= 1; s += 2)
    {
        for (int i = 0; i < 5; i++)
        {
            float z = -25 + i * 12;

            palm(s * 27, z);

            table(s * 19, z, i);

            plant(s * 23, z + 3);
        }
    }

    // Students around the floating controller

    for (int i = 0; i < 18; i++)
    {
        float a = i * 2 * PI / 18;

        float r = 13 + (i % 3) * 2;

        float x = cosf(a) * r;

        float z = sinf(a) * r;

        student(
            x, z,
            -a * 180 / PI - 90,
            i
        );
    }

    // Walking students on side paths

    for (int i = 0; i < 6; i++)
    {
        float z =
            fmodf(anim * .8f + i * 9, 60)
            - 30;

        student(-15, z, 0, i);

        student(15, -z, 180, i + 2);
    }
}

// ============================================
// CONTROLLER MATERIALS
// ============================================

void whiteMaterial()
{
    color(.94f, .95f, .98f);

    GLfloat specular[] =
    {
        .65f, .65f, .65f, 1
    };

    glMaterialfv(
        GL_FRONT_AND_BACK,
        GL_SPECULAR,
        specular
    );

    glMaterialf(
        GL_FRONT_AND_BACK,
        GL_SHININESS,
        70
    );
}

void blackMaterial()
{
    color(.025f, .028f, .035f);

    GLfloat specular[] =
    {
        .20f, .20f, .20f, 1
    };

    glMaterialfv(
        GL_FRONT_AND_BACK,
        GL_SPECULAR,
        specular
    );

    glMaterialf(
        GL_FRONT_AND_BACK,
        GL_SHININESS,
        25
    );
}

// ============================================
// CONTROLLER BODY
// ============================================

void controllerBody()
{
    // Black central body

    blackMaterial();

    ellipsoid(
        0, 0, 0,
        2.05f, .48f, 1.13f
    );

    // White left and right grips

    for (int s = -1; s <= 1; s += 2)
    {
        glPushMatrix();

        glTranslatef(
            s * 1.53f,
            -.04f,
            .58f
        );

        glRotatef(
            s * 20,
            0, 1, 0
        );

        whiteMaterial();

        ellipsoid(
            0, 0, 0,
            .77f, .52f, 1.55f
        );

        ellipsoid(
            0, -.05f, .85f,
            .61f, .44f, .95f
        );

        glPopMatrix();
    }

    // White upper shell

    whiteMaterial();

    ellipsoid(
        -1.25f, .08f, -.52f,
        .85f, .46f, .85f
    );

    ellipsoid(
        1.25f, .08f, -.52f,
        .85f, .46f, .85f
    );

    // Central black lower panel

    blackMaterial();

    ellipsoid(
        0, .12f, .65f,
        1.13f, .36f, .9f
    );
}

// ============================================
// DIRECTIONAL PAD
// ============================================

void dpad()
{
    glPushMatrix();

    glTranslatef(-1.32f, .51f, -.40f);

    blackMaterial();

    // Vertical buttons

    box(
        0, .03f, -.22f,
        .22f, .15f, .25f
    );

    box(
        0, .03f, .22f,
        .22f, .15f, .25f
    );

    // Horizontal buttons

    box(
        -.22f, .03f, 0,
        .25f, .15f, .22f
    );

    box(
        .22f, .03f, 0,
        .25f, .15f, .22f
    );

    color(.65f, .67f, .70f);

    box(0, .115f, -.22f, .12f, .015f, .025f);

    box(0, .115f, .22f, .12f, .015f, .025f);

    box(-.22f, .115f, 0, .025f, .015f, .12f);

    box(.22f, .115f, 0, .025f, .015f, .12f);

    glPopMatrix();
}

// ============================================
// FACE BUTTON SYMBOLS
// ============================================

void buttonSymbol(int id)
{
    glPushAttrib(
        GL_ENABLE_BIT |
        GL_LINE_BIT |
        GL_CURRENT_BIT
    );

    glDisable(GL_LIGHTING);

    glLineWidth(3);

    // Triangle

    if (id == 0)
    {
        color(.15f, .90f, .35f);

        glBegin(GL_LINE_LOOP);

        glVertex3f(0, .12f, -.085f);

        glVertex3f(-.085f, .12f, .07f);

        glVertex3f(.085f, .12f, .07f);

        glEnd();
    }

    // Circle

    if (id == 1)
    {
        color(.95f, .16f, .22f);

        glBegin(GL_LINE_LOOP);

        for (int i = 0; i < 36; i++)
        {
            float a = i * 2 * PI / 36;

            glVertex3f(
                cosf(a) * .075f,
                .12f,
                sinf(a) * .075f
            );
        }

        glEnd();
    }

    // Cross

    if (id == 2)
    {
        color(.15f, .48f, 1);

        glBegin(GL_LINES);

        glVertex3f(-.065f, .12f, -.065f);

        glVertex3f(.065f, .12f, .065f);

        glVertex3f(.065f, .12f, -.065f);

        glVertex3f(-.065f, .12f, .065f);

        glEnd();
    }

    // Square

    if (id == 3)
    {
        color(.95f, .30f, .70f);

        glBegin(GL_LINE_LOOP);

        glVertex3f(-.07f, .12f, -.07f);

        glVertex3f(.07f, .12f, -.07f);

        glVertex3f(.07f, .12f, .07f);

        glVertex3f(-.07f, .12f, .07f);

        glEnd();
    }

    glPopAttrib();
}

// ============================================
// INTERACTIVE FACE BUTTONS
// ============================================

void faceButton(float x, float z, int id)
{
    glPushMatrix();

    glTranslatef(
        x,
        .49f - buttonPress[id] * .08f,
        z
    );

    blackMaterial();

    cylinder(0, 0, 0, .145f, .11f);

    buttonSymbol(id);

    glPopMatrix();
}

void faceButtons()
{
    faceButton(1.35f, -.70f, 0);

    faceButton(1.65f, -.40f, 1);

    faceButton(1.35f, -.10f, 2);

    faceButton(1.05f, -.40f, 3);
}

// ============================================
// ANIMATED ANALOG STICKS
// ============================================

void analogStick(float x, float z, int id)
{
    glPushMatrix();

    glTranslatef(x, .38f, z);

    blackMaterial();

    // Analog base

    cylinder(0, 0, 0, .34f, .10f);

    glTranslatef(0, .10f, 0);

    // Interactive rotation

    if (id == 0)
    {
        glRotatef(stickY, 1, 0, 0);

        glRotatef(stickX, 0, 0, 1);
    }
    else
    {
        glRotatef(
            sinf(anim * 1.7f) * 8,
            1, 0, 0
        );

        glRotatef(
            cosf(anim * 1.7f) * 8,
            0, 0, 1
        );
    }

    // Stick stem

    cylinder(0, 0, 0, .10f, .22f);

    // Stick cap

    color(.045f, .045f, .055f);

    cylinder(
        0, .20f, 0,
        .26f, .11f
    );

    // Textured-looking outer ring

    color(.13f, .14f, .16f);

    glPushMatrix();

    glTranslatef(0, .30f, 0);

    glRotatef(90, 1, 0, 0);

    glutSolidTorus(
        .025f,
        .23f,
        12,
        36
    );

    glPopMatrix();

    glPopMatrix();
}

// ============================================
// TOUCHPAD WITH MTI IDENTITY
// ============================================

void touchpad()
{
    // Dark touchpad border

    blackMaterial();

    box(
        0, .46f, -.48f,
        1.65f, .14f, 1.02f
    );

    // Blue touchpad

    color(.055f, .14f, .26f);

    box(
        0, .545f, -.48f,
        1.48f, .06f, .86f
    );

    // Animated blue light strips

    float glow =
        .65f + .35f * sinf(anim * 3);

    glDisable(GL_LIGHTING);

    color(.08f, glow * .7f, 1);

    box(
        -.82f, .54f, -.48f,
        .045f, .04f, 1.03f
    );

    box(
        .82f, .54f, -.48f,
        .045f, .04f, 1.03f
    );

    glEnable(GL_LIGHTING);

    // MTI text on top surface

    glPushMatrix();

    glTranslatef(
        -.49f,
        .585f,
        -.20f
    );

    glRotatef(-90, 1, 0, 0);

    color(.95f, .83f, .50f);

    label3D(
        "MTI",
        0, 0, 0,
        .0045f
    );

    glPopMatrix();

    glPushMatrix();

    glTranslatef(
        -.40f,
        .585f,
        -.55f
    );

    glRotatef(-90, 1, 0, 0);

    color(.80f, .90f, 1);

    label3D(
        "PS5",
        0, 0, 0,
        .0035f
    );

    glPopMatrix();
}

// ============================================
// SHOULDER BUTTONS AND TRIGGERS
// ============================================

void shoulderButtons()
{
    for (int s = -1; s <= 1; s += 2)
    {
        blackMaterial();

        // L1 and R1

        ellipsoid(
            s * 1.45f,
            .18f,
            -1.12f,
            .54f,
            .22f,
            .30f
        );

        // L2 and R2

        glPushMatrix();

        glTranslatef(
            s * 1.45f,
            -.15f,
            -1.17f
        );

        glRotatef(18, 1, 0, 0);

        ellipsoid(
            0, 0, 0,
            .48f, .28f, .35f
        );

        glPopMatrix();

        color(.85f, .85f, .90f);

        glPushMatrix();

        glTranslatef(
            s * 1.45f - .14f,
            .40f,
            -1.02f
        );

        glRotatef(-90, 1, 0, 0);

        label3D(
            s < 0 ? "L1" : "R1",
            0, 0, 0,
            .002f
        );

        glPopMatrix();
    }
}

// ============================================
// CREATE AND OPTIONS BUTTONS
// ============================================

void smallButtons()
{
    blackMaterial();

    box(
        -.98f, .47f, -.87f,
        .16f, .12f, .32f
    );

    box(
        .98f, .47f, -.87f,
        .16f, .12f, .32f
    );

    color(.85f, .85f, .9f);

    glPushMatrix();

    glTranslatef(-1.12f, .55f, -.64f);

    glRotatef(-90, 1, 0, 0);

    label3D(
        "CREATE",
        0, 0, 0,
        .001f
    );

    glPopMatrix();

    glPushMatrix();

    glTranslatef(.80f, .55f, -.64f);

    glRotatef(-90, 1, 0, 0);

    label3D(
        "OPTIONS",
        0, 0, 0,
        .001f
    );

    glPopMatrix();
}

// ============================================
// PLAYSTATION CENTRAL BUTTON
// ============================================

void psButton()
{
    blackMaterial();

    cylinder(
        0, .43f, .48f,
        .15f, .10f
    );

    color(.85f, .85f, .90f);

    glPushMatrix();

    glTranslatef(
        -.105f,
        .54f,
        .54f
    );

    glRotatef(-90, 1, 0, 0);

    label3D(
        "PS",
        0, 0, 0,
        .0016f
    );

    glPopMatrix();

    // Orange LED

    glDisable(GL_LIGHTING);

    color(1, .45f, .04f);

    box(
        0, .46f, .83f,
        .20f, .035f, .055f
    );

    glEnable(GL_LIGHTING);

    // Speaker holes

    color(.015f, .015f, .02f);

    for (int i = -3; i <= 3; i++)
    {
        for (int j = 0; j < 2; j++)
        {
            cylinder(
                i * .09f,
                .477f,
                .03f + j * .09f,
                .018f,
                .008f
            );
        }
    }
}

// ============================================
// COMPLETE PS5 CONTROLLER MODEL
// ============================================

void controller()
{
    controllerBody();

    dpad();

    faceButtons();

    analogStick(-.72f, .57f, 0);

    analogStick(.72f, .57f, 1);

    touchpad();

    shoulderButtons();

    smallButtons();

    psButton();
}

// ============================================
// CONTROLLER SHADOW
// ============================================

void controllerShadow()
{
    float height =
        controllerHeight +
        sinf(anim * 1.5f) * .65f;

    float shadowScale =
        1 + height * .025f;

    glPushAttrib(
        GL_ENABLE_BIT |
        GL_COLOR_BUFFER_BIT |
        GL_DEPTH_BUFFER_BIT |
        GL_CURRENT_BIT
    );

    glDisable(GL_LIGHTING);

    glEnable(GL_BLEND);

    glBlendFunc(
        GL_SRC_ALPHA,
        GL_ONE_MINUS_SRC_ALPHA
    );

    glDepthMask(GL_FALSE);

    glPushMatrix();

    glTranslatef(
        moveX + 1.5f,
        .035f,
        moveZ + 1.2f
    );

    glRotatef(rotation, 0, 1, 0);

    glScalef(
        controllerScale * shadowScale,
        1,
        controllerScale * shadowScale
    );

    glColor4f(0, 0, 0, .25f);

    glBegin(GL_TRIANGLE_FAN);

    glVertex3f(0, 0, 0);

    for (int i = 0; i <= 80; i++)
    {
        float a = i * 2 * PI / 80;

        glVertex3f(
            cosf(a) * 2.2f,
            0,
            sinf(a) * 1.4f
        );
    }

    glEnd();

    glPopMatrix();

    glPopAttrib();
}

// ============================================
// ENERGY RINGS
// ============================================

void energyRing(float radius,
                float height,
                float angle,
                float alpha)
{
    glPushMatrix();

    glTranslatef(
        moveX,
        height,
        moveZ
    );

    glRotatef(angle, 0, 1, 0);

    glRotatef(90, 1, 0, 0);

    glColor4f(
        .05f,
        .55f,
        1,
        alpha
    );

    glutSolidTorus(
        .035f,
        radius,
        12,
        100
    );

    glPopMatrix();
}

void energyEffects()
{
    if (!energyEnabled)
        return;

    glPushAttrib(
        GL_ENABLE_BIT |
        GL_COLOR_BUFFER_BIT |
        GL_DEPTH_BUFFER_BIT |
        GL_CURRENT_BIT |
        GL_LINE_BIT
    );

    glDisable(GL_LIGHTING);

    glEnable(GL_BLEND);

    glBlendFunc(
        GL_SRC_ALPHA,
        GL_ONE
    );

    glDepthMask(GL_FALSE);

    // Animated expanding rings

    for (int i = 0; i < 4; i++)
    {
        float phase =
            fmodf(anim * .35f + i * .25f, 1);

        float radius = 3 + phase * 6;

        float alpha = (1 - phase) * .65f;

        energyRing(
            radius,
            .12f + i * .10f,
            anim * 30,
            alpha
        );
    }

    // Floating ring

    energyRing(
        7.5f,
        2 + sinf(anim * 2) * .4f,
        -anim * 35,
        .65f
    );

    // Rotating energy particles

    for (int i = 0; i < 50; i++)
    {
        float a =
            i * 2 * PI / 50 +
            anim * .8f;

        float r =
            7 + sinf(anim * 2 + i) * .6f;

        float y =
            .5f +
            fmodf(anim * 1.8f + i * .27f, 7);

        glColor4f(
            .10f,
            .60f,
            1,
            .65f
        );

        ball(
            moveX + cosf(a) * r,
            y,
            moveZ + sinf(a) * r,
            .055f
        );
    }

    glPopAttrib();
}

// ============================================
// FLOATING CONTROLLER ANIMATION
// ============================================

void floatingController()
{
    float floatingY =
        controllerHeight +
        sinf(anim * 1.5f) * .65f;

    glPushMatrix();

    // TRANSLATION

    glTranslatef(
        moveX,
        floatingY,
        moveZ
    );

    // ROTATION

    glRotatef(
        rotation,
        0, 1, 0
    );

    glRotatef(
        24 + sinf(anim) * 5,
        1, 0, 0
    );

    // SCALING

    glScalef(
        controllerScale,
        controllerScale,
        controllerScale
    );

    // Draw the entire controller

    controller();

    glPopMatrix();
}

// ============================================
// CLOUDS AND SKY
// ============================================

void cloud(float x, float y, float z)
{
    ball(x, y, z, 2.2f);

    ball(x + 2, y, z, 1.6f);

    ball(x - 2, y, z, 1.6f);

    ball(x, y + 1, z, 1.6f);
}

void sky()
{
    glDisable(GL_LIGHTING);

    if (!night)
    {
        color(1, .91f, .55f);

        ball(-35, 65, -45, 4.5f);

        color(.96f, .97f, 1);

        for (int i = 0; i < 5; i++)
        {
            float x =
                fmodf(anim * .5f + i * 24, 140)
                - 70;

            cloud(
                x,
                35 + i * 3,
                -48 + i * 10
            );
        }
    }
    else
    {
        color(.88f, .90f, 1);

        ball(-35, 65, -45, 3.8f);

        glPointSize(2);

        glBegin(GL_POINTS);

        for (int i = 0; i < 120; i++)
        {
            float a = i * 2.39996f;

            float r = 45 + (i % 30);

            float y = 25 + (i % 40);

            glVertex3f(
                cosf(a) * r,
                y,
                sinf(a) * r
            );
        }

        glEnd();
    }

    glEnable(GL_LIGHTING);
}

// ============================================
// 2D DASHBOARD FUNCTIONS
// ============================================

void text(float x, float y,
          const char* s,
          void* font = GLUT_BITMAP_HELVETICA_18)
{
    glRasterPos2f(x, y);

    while (*s)
    {
        glutBitmapCharacter(
            font,
            *s++
        );
    }
}

void rect(float x, float y,
          float w, float h)
{
    glBegin(GL_QUADS);

    glVertex2f(x, y);

    glVertex2f(x + w, y);

    glVertex2f(x + w, y + h);

    glVertex2f(x, y + h);

    glEnd();
}

unsigned short bmpU16(const unsigned char* bytes)
{
    return static_cast<unsigned short>(
        bytes[0] | (bytes[1] << 8)
    );
}

unsigned int bmpU32(const unsigned char* bytes)
{
    return static_cast<uint32_t>(bytes[0]) |
        (static_cast<uint32_t>(bytes[1]) << 8) |
        (static_cast<uint32_t>(bytes[2]) << 16) |
        (static_cast<uint32_t>(bytes[3]) << 24);
}

bool loadPortraitBmp(const char* path, PortraitImage& image)
{
    std::ifstream file(path, std::ios::binary);
    unsigned char header[54] = {};

    if (!file.read(
            reinterpret_cast<char*>(header),
            sizeof(header)) ||
        header[0] != 'B' ||
        header[1] != 'M' ||
        bmpU32(header + 14) < 40 ||
        bmpU16(header + 26) != 1 ||
        bmpU16(header + 28) != 24 ||
        bmpU32(header + 30) != 0)
    {
        std::fprintf(stderr, "Unable to load portrait BMP: %s\n", path);
        return false;
    }

    const int width =
        static_cast<int32_t>(bmpU32(header + 18));
    const int signedHeight =
        static_cast<int32_t>(bmpU32(header + 22));

    if (width <= 0 ||
        signedHeight == 0 ||
        width > 4096 ||
        signedHeight < -4096 ||
        signedHeight > 4096)
    {
        std::fprintf(stderr, "Invalid portrait dimensions: %s\n", path);
        return false;
    }

    const int height =
        signedHeight < 0 ? -signedHeight : signedHeight;
    const size_t rowStride =
        (static_cast<size_t>(width) * 3 + 3) & ~size_t(3);

    if (rowStride > 4096 * 4 ||
        static_cast<size_t>(height) >
            static_cast<size_t>(-1) / (static_cast<size_t>(width) * 3))
    {
        std::fprintf(stderr, "Portrait is too large: %s\n", path);
        return false;
    }

    const unsigned int pixelOffset = bmpU32(header + 10);
    if (pixelOffset < sizeof(header))
    {
        std::fprintf(stderr, "Invalid portrait pixel data: %s\n", path);
        return false;
    }

    file.seekg(pixelOffset, std::ios::beg);
    if (!file)
    {
        std::fprintf(stderr, "Unable to read portrait pixels: %s\n", path);
        return false;
    }

    std::vector<unsigned char> row(rowStride);
    std::vector<unsigned char> pixels(
        static_cast<size_t>(width) * height * 3
    );

    for (int fileY = 0; fileY < height; fileY++)
    {
        if (!file.read(
                reinterpret_cast<char*>(row.data()),
                static_cast<std::streamsize>(row.size())))
        {
            std::fprintf(stderr, "Incomplete portrait image: %s\n", path);
            return false;
        }

        const int imageY =
            signedHeight > 0 ? fileY : height - fileY - 1;
        unsigned char* output =
            pixels.data() +
            static_cast<size_t>(imageY) * width * 3;

        for (int x = 0; x < width; x++)
        {
            output[x * 3] = row[x * 3 + 2];
            output[x * 3 + 1] = row[x * 3 + 1];
            output[x * 3 + 2] = row[x * 3];
        }
    }

    image.width = width;
    image.height = height;
    image.pixels = std::move(pixels);
    return true;
}

void drawActivePortrait()
{
    const PortraitImage& image = portraits[activePortrait];
    if (image.pixels.empty())
        return;

    const float panelX = W - 210.f;
    const float panelY = H - 260.f;
    const float imageX = panelX + 12;
    const float imageY = panelY + 36;
    const float imageMaxWidth = 166;
    const float imageMaxHeight = 178;
    const float scale = std::min(
        imageMaxWidth / image.width,
        imageMaxHeight / image.height
    );
    const float drawWidth = image.width * scale;
    const float drawHeight = image.height * scale;
    GLint oldUnpackAlignment = 4;

    glColor4f(.025f, .035f, .06f, .9f);
    rect(panelX, panelY, 190, 240);

    color(.08f, .55f, 1);
    rect(panelX, panelY + 235, 190, 5);

    color(.95f, .82f, .48f);
    text(
        panelX + 14,
        panelY + 215,
        activePortrait == 0 ? "PHOTO 1 / 2" : "PHOTO 2 / 2",
        GLUT_BITMAP_HELVETICA_12
    );

    glColor4f(0, 0, 0, 1);
    rect(panelX + 10, panelY + 32, 170, 180);

    glGetIntegerv(GL_UNPACK_ALIGNMENT, &oldUnpackAlignment);
    glPixelStorei(GL_UNPACK_ALIGNMENT, 1);
    glPixelZoom(scale, scale);
    glRasterPos2f(
        imageX + (imageMaxWidth - drawWidth) / 2,
        imageY + (imageMaxHeight - drawHeight) / 2
    );
    glDrawPixels(
        image.width,
        image.height,
        GL_RGB,
        GL_UNSIGNED_BYTE,
        image.pixels.data()
    );
    glPixelZoom(1, 1);
    glPixelStorei(GL_UNPACK_ALIGNMENT, oldUnpackAlignment);

    color(1, 1, 1);
    text(
        panelX + 14,
        panelY + 12,
        "G: SWITCH PHOTO",
        GLUT_BITMAP_HELVETICA_12
    );
}

// ============================================
// PROFESSIONAL HUD
// ============================================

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
        GL_COLOR_BUFFER_BIT |
        GL_CURRENT_BIT
    );

    glDisable(GL_DEPTH_TEST);

    glDisable(GL_LIGHTING);

    glEnable(GL_BLEND);

    glBlendFunc(
        GL_SRC_ALPHA,
        GL_ONE_MINUS_SRC_ALPHA
    );

    // Main information panel

    glColor4f(
        .025f, .035f, .06f, .88f
    );

    rect(
        20,
        H - 185,
        365,
        165
    );

    color(.08f, .55f, 1);

    rect(
        20,
        H - 25,
        365,
        5
    );

    color(.95f, .82f, .48f);

    text(
        35,
        H - 50,
        "MTI UNIVERSITY"
    );

    color(1, 1, 1);

    text(
        35,
        H - 76,
        "DUALSENSE | BEYOND GRAVITY"
    );

    char buffer[160];

    snprintf(
        buffer,
        sizeof(buffer),
        "HEIGHT: %.1f m  |  SCALE: %.1fx",
        controllerHeight,
        controllerScale
    );

    text(
        35,
        H - 105,
        buffer,
        GLUT_BITMAP_HELVETICA_12
    );

    snprintf(
        buffer,
        sizeof(buffer),
        "ROTATION: %.1f deg/s",
        rotationSpeed
    );

    text(
        35,
        H - 126,
        buffer,
        GLUT_BITMAP_HELVETICA_12
    );

    color(
        paused ? .98f : .25f,
        paused ? .58f : .85f,
        paused ? .35f : .65f
    );

    text(
        35,
        H - 147,
        paused ?
        "PAUSED - PRESS SPACE TO PLAY" :
        "PLAYING - PRESS SPACE TO PAUSE",
        GLUT_BITMAP_HELVETICA_12
    );

    char activeKeys[64] = {};
    size_t activeKeyLength = 0;
    int activeKeyCount = 0;

    for (int key = ' '; key <= '~'; key++)
    {
        if (!keys[key])
            continue;

        char label[8] = {};

        if (key == ' ')
        {
            snprintf(label, sizeof(label), "SPACE");
        }
        else
        {
            label[0] = key >= 'a' && key <= 'z'
                ? static_cast<char>(key - 'a' + 'A')
                : static_cast<char>(key);
        }

        size_t remaining =
            sizeof(activeKeys) - activeKeyLength;

        int written = snprintf(
            activeKeys + activeKeyLength,
            remaining,
            "%s%s",
            activeKeyCount ? ", " : "",
            label
        );

        if (written < 0 ||
            static_cast<size_t>(written) >= remaining)
        {
            break;
        }

        activeKeyLength += static_cast<size_t>(written);
        activeKeyCount++;

        if (activeKeyCount == 6)
        {
            snprintf(
                activeKeys + activeKeyLength,
                sizeof(activeKeys) - activeKeyLength,
                ", ..."
            );
            break;
        }
    }

    if (activeKeyCount == 0)
        snprintf(activeKeys, sizeof(activeKeys), "NONE");

    color(.35f, .78f, 1);

    text(
        35,
        H - 168,
        "ACTIVE KEYS:",
        GLUT_BITMAP_HELVETICA_12
    );

    color(1, 1, 1);

    text(
        115,
        H - 168,
        activeKeys,
        GLUT_BITMAP_HELVETICA_12
    );

    drawActivePortrait();

    // Bottom control panel

    glColor4f(
        .025f, .035f, .06f, .92f
    );

    rect(0, 0, W, 58);

    color(1, 1, 1);

    text(
        15, 35,
        "WASD Move | Q/E Height | +/- Scale | Arrows Analog | 1-4 Buttons",
        GLUT_BITMAP_HELVETICA_12
    );

    text(
        15, 14,
        "C Camera | N Night | F Effects | R Reverse | G Switch Photo | SPACE Play/Pause | Z/X Zoom | ESC Exit",
        GLUT_BITMAP_HELVETICA_12
    );

    // Pause message

    if (paused)
    {
        glColor4f(
            .025f, .035f, .06f, .85f
        );

        rect(
            W / 2.f - 100,
            H / 2.f - 33,
            200,
            66
        );

        color(1, 1, 1);

        text(
            W / 2.f - 35,
            H / 2.f + 7,
            "PAUSED"
        );

        text(
            W / 2.f - 67,
            H / 2.f - 15,
            "PRESS SPACE TO PLAY",
            GLUT_BITMAP_HELVETICA_12
        );
    }

    glPopAttrib();

    glPopMatrix();

    glMatrixMode(GL_PROJECTION);

    glPopMatrix();

    glMatrixMode(GL_MODELVIEW);
}

// ============================================
// CAMERA SYSTEM
// ============================================

void camera()
{
    float a =
        cameraAngle * PI / 180;

    // Camera 1: Front cinematic view

    if (cameraMode == 0)
    {
        gluLookAt(
            sinf(a) * cameraDistance,
            cameraHeight,
            cosf(a) * cameraDistance,

            0, 8, 0,

            0, 1, 0
        );
    }

    // Camera 2: Close-up controller

    else if (cameraMode == 1)
    {
        gluLookAt(
            moveX + 15 * sinf(a + .5f),
            controllerHeight + 9,
            moveZ + 19 * cosf(a),

            moveX,
            controllerHeight,
            moveZ,

            0, 1, 0
        );
    }

    // Camera 3: Full campus overview

    else if (cameraMode == 2)
    {
        gluLookAt(
            75 * cosf(a + .6f),
            65,
            75 * sinf(a + .6f),

            0, 4, 0,

            0, 1, 0
        );
    }

    // Camera 4: Automatic cinematic orbit

    else
    {
        float orbit = anim * .20f;

        gluLookAt(
            cosf(orbit) * 34,
            15 + sinf(anim * .4f) * 4,
            sinf(orbit) * 34,

            moveX,
            controllerHeight,
            moveZ,

            0, 1, 0
        );
    }
}

// ============================================
// LIGHTING SYSTEM
// ============================================

void lighting()
{
    GLfloat lightPosition[] =
    {
        -30, 60, 35, 1
    };

    GLfloat ambient[] =
    {
        night ? .15f : .48f,
        night ? .16f : .48f,
        night ? .24f : .48f,
        1
    };

    GLfloat diffuse[] =
    {
        night ? .35f : .95f,
        night ? .40f : .93f,
        night ? .70f : .88f,
        1
    };

    GLfloat specular[] =
    {
        .9f, .9f, .9f, 1
    };

    glLightfv(
        GL_LIGHT0,
        GL_POSITION,
        lightPosition
    );

    glLightfv(
        GL_LIGHT0,
        GL_AMBIENT,
        ambient
    );

    glLightfv(
        GL_LIGHT0,
        GL_DIFFUSE,
        diffuse
    );

    glLightfv(
        GL_LIGHT0,
        GL_SPECULAR,
        specular
    );

    // Blue light below controller

    GLfloat bluePosition[] =
    {
        moveX,
        2,
        moveZ,
        1
    };

    GLfloat blueDiffuse[] =
    {
        .05f, .35f, .95f, 1
    };

    glLightfv(
        GL_LIGHT1,
        GL_POSITION,
        bluePosition
    );

    glLightfv(
        GL_LIGHT1,
        GL_DIFFUSE,
        blueDiffuse
    );

    glLightf(
        GL_LIGHT1,
        GL_CONSTANT_ATTENUATION,
        1
    );

    glLightf(
        GL_LIGHT1,
        GL_LINEAR_ATTENUATION,
        .08f
    );

    if (energyEnabled)
        glEnable(GL_LIGHT1);
    else
        glDisable(GL_LIGHT1);
}

// ============================================
// DISPLAY FUNCTION
// ============================================

void display()
{
    glClearColor(
        night ? .025f : .43f,
        night ? .035f : .68f,
        night ? .085f : .94f,
        1
    );

    glClear(
        GL_COLOR_BUFFER_BIT |
        GL_DEPTH_BUFFER_BIT
    );

    glMatrixMode(GL_MODELVIEW);

    glLoadIdentity();

    camera();

    lighting();

    sky();

    // Draw MTI university

    campus();

    // Draw controller shadow

    controllerShadow();

    // Draw floating controller

    floatingController();

    // Draw transparent energy effects

    energyEffects();

    // Draw interface

    hud();

    glutSwapBuffers();
}

// ============================================
// ANIMATION AND UPDATE
// ============================================

void update(int)
{
    int now =
        glutGet(GLUT_ELAPSED_TIME);

    float dt =
        (now - lastTime) / 1000.f;

    lastTime = now;

    dt = clamp(dt, 0, .05f);

    if (!paused)
    {
        anim += dt;

        // Automatic rotation

        if (autoRotate)
        {
            rotation +=
                rotationSpeed * dt;

            rotation =
                fmodf(rotation, 360);
        }

        // Controller translation

        if (keys['w'])
            moveZ -= 6 * dt;

        if (keys['s'])
            moveZ += 6 * dt;

        if (keys['a'])
            moveX -= 6 * dt;

        if (keys['d'])
            moveX += 6 * dt;

        moveX = clamp(moveX, -8, 8);

        moveZ = clamp(moveZ, -12, 12);

        // Height control

        if (keys['q'])
            controllerHeight += 4 * dt;

        if (keys['e'])
            controllerHeight -= 4 * dt;

        controllerHeight =
            clamp(controllerHeight, 6, 22);

        // Scale control

        if (keys['+'] || keys['='])
            controllerScale += dt;

        if (keys['-'])
            controllerScale -= dt;

        controllerScale =
            clamp(controllerScale, 1, 5);

        // Camera zoom

        if (keys['z'])
            cameraDistance -= 15 * dt;

        if (keys['x'])
            cameraDistance += 15 * dt;

        cameraDistance =
            clamp(cameraDistance, 22, 90);

        // Camera rotation

        if (keys['j'])
            cameraAngle -= 40 * dt;

        if (keys['l'])
            cameraAngle += 40 * dt;

        // Smooth button press animation

        for (int i = 0; i < 4; i++)
        {
            float target =
                keys['1' + i] ? 1 : 0;

            buttonPress[i] +=
                (target - buttonPress[i]) *
                clamp(dt * 15, 0, 1);
        }

        // Return analog sticks smoothly

        stickX *= expf(-dt * 2);

        stickY *= expf(-dt * 2);
    }

    glutPostRedisplay();

    glutTimerFunc(
        16,
        update,
        0
    );
}

// ============================================
// KEYBOARD CONTROLS
// ============================================

void keyboardDown(unsigned char key,
                  int, int)
{
    if (key >= 'A' && key <= 'Z')
        key += 32;

    if (keys[key])
        return;

    keys[key] = true;

    // Change camera

    if (key == 'c')
    {
        cameraMode =
            (cameraMode + 1) % 4;
    }

    // Day and night

    if (key == 'n')
        night = !night;

    // Pause

    if (key == ' ')
        paused = !paused;

    // Reverse rotation

    if (key == 'r')
        rotationSpeed = -rotationSpeed;

    // Toggle energy effects

    if (key == 'f')
        energyEnabled = !energyEnabled;

    // Switch the HUD portrait

    if (key == 'g')
        activePortrait = (activePortrait + 1) % 2;

    // Toggle automatic rotation

    if (key == 't')
        autoRotate = !autoRotate;

    // Reset

    if (key == 'b')
    {
        moveX = 0;
        moveZ = 0;

        rotation = 0;

        controllerScale = 3.5f;

        controllerHeight = 8;

        cameraDistance = 42;

        cameraAngle = 0;

        cameraMode = 0;

        rotationSpeed = 18;
    }

    // Exit

    if (key == 27)
        exit(0);
}

void keyboardUp(unsigned char key,
                int, int)
{
    if (key >= 'A' && key <= 'Z')
        key += 32;

    keys[key] = false;
}

// ============================================
// ANALOG STICK CONTROLS
// ============================================

void specialKeys(int key, int, int)
{
    if (paused)
        return;

    if (key == GLUT_KEY_LEFT)
        stickX = 28;

    if (key == GLUT_KEY_RIGHT)
        stickX = -28;

    if (key == GLUT_KEY_UP)
        stickY = -28;

    if (key == GLUT_KEY_DOWN)
        stickY = 28;

    glutPostRedisplay();
}

// ============================================
// MOUSE ZOOM
// ============================================

void mouse(int button, int state,
           int, int)
{
    if (state != GLUT_DOWN)
        return;

    if (button == 3)
        cameraDistance -= 2;

    if (button == 4)
        cameraDistance += 2;

    cameraDistance =
        clamp(cameraDistance, 22, 90);

    glutPostRedisplay();
}

// ============================================
// WINDOW RESIZE
// ============================================

void reshape(int w, int h)
{
    W = w > 0 ? w : 1;

    H = h > 0 ? h : 1;

    glViewport(
        0, 0, W, H
    );

    glMatrixMode(GL_PROJECTION);

    glLoadIdentity();

    gluPerspective(
        60,
        (double)W / H,
        .1,
        350
    );

    glMatrixMode(GL_MODELVIEW);
}

// ============================================
// INITIALIZATION
// ============================================

void init()
{
    glEnable(GL_DEPTH_TEST);

    glEnable(GL_LIGHTING);

    glEnable(GL_LIGHT0);

    glEnable(GL_LIGHT1);

    glEnable(GL_NORMALIZE);

    glEnable(GL_COLOR_MATERIAL);

    glColorMaterial(
        GL_FRONT_AND_BACK,
        GL_AMBIENT_AND_DIFFUSE
    );

    glShadeModel(GL_SMOOTH);

    glEnable(GL_LINE_SMOOTH);

    glHint(
        GL_LINE_SMOOTH_HINT,
        GL_NICEST
    );

    glEnable(0x809D);

    GLfloat globalAmbient[] =
    {
        .20f, .20f, .20f, 1
    };

    glLightModelfv(
        GL_LIGHT_MODEL_AMBIENT,
        globalAmbient
    );
}

// ============================================
// MAIN FUNCTION
// ============================================

int main(int argc, char** argv)
{
    glutInit(&argc, argv);

    glutInitDisplayMode(
        GLUT_DOUBLE |
        GLUT_RGB |
        GLUT_DEPTH |
        GLUT_MULTISAMPLE
    );

    glutInitWindowSize(
        W, H
    );

    glutInitWindowPosition(
        100, 60
    );

    glutCreateWindow(
        "MTI DualSense - Beyond Gravity V1"
    );

    init();

    loadPortraitBmp("cpp\\assets\\portrait1.bmp", portraits[0]);
    loadPortraitBmp("cpp\\assets\\portrait2.bmp", portraits[1]);

    glutDisplayFunc(display);

    glutReshapeFunc(reshape);

    glutKeyboardFunc(keyboardDown);

    glutKeyboardUpFunc(keyboardUp);

    glutSpecialFunc(specialKeys);

    glutMouseFunc(mouse);

    lastTime =
        glutGet(GLUT_ELAPSED_TIME);

    glutTimerFunc(
        16,
        update,
        0
    );

    glutMainLoop();

    return 0;
}