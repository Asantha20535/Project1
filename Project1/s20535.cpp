#include <windows.h>
#include <glut.h>
#include <SOIL2.h>
#include <cmath>
#include <cstdio>

float camX = 3, camY = 4.2, camZ = -5;  
float camYaw = 180, camPitch = 0;
double M_PI = 3.14159265358979323846;


bool doorOpen = false;
float doorAngle = 0.0f;

GLuint texWall, texFloor, texCeil, texDoor, texWood;
GLuint texTable, texChair;  

GLuint loadTexture(const char* filename) {
    GLuint tex = SOIL_load_OGL_texture(filename, SOIL_LOAD_AUTO, SOIL_CREATE_NEW_ID,
        SOIL_FLAG_MIPMAPS | SOIL_FLAG_INVERT_Y);
    if (!tex) printf("Failed to load texture: %s\n", filename);
    glBindTexture(GL_TEXTURE_2D, tex);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    return tex;
}

void initTextures() {
    glEnable(GL_TEXTURE_2D);
    texWall = loadTexture("wall4.jpg");
    texFloor = loadTexture("floor.jpg");
    texCeil = loadTexture("ceiling.jpg");
    texDoor = loadTexture("door1.jpg");
    
    texTable = loadTexture("img3.jpg");  
    texChair = loadTexture("img3.jpg");  
}


void drawTexturedQuad(GLuint tex, float x1, float y1, float z1,
    float x2, float y2, float z2,
    float x3, float y3, float z3,
    float x4, float y4, float z4) {

    glBindTexture(GL_TEXTURE_2D, tex);
    glBegin(GL_QUADS);
    glTexCoord2f(0, 0); glVertex3f(x1, y1, z1);
    glTexCoord2f(1, 0); glVertex3f(x2, y2, z2);
    glTexCoord2f(1, 1); glVertex3f(x3, y3, z3);
    glTexCoord2f(0, 1); glVertex3f(x4, y4, z4);
    glEnd();
}

void drawTexturedCube(GLuint tex, float sizeX, float sizeY, float sizeZ) {
    glBindTexture(GL_TEXTURE_2D, tex);
    glBegin(GL_QUADS);

    // Front
    glNormal3f(0, 0, 1);
    glTexCoord2f(0, 0); glVertex3f(-sizeX / 2, -sizeY / 2, sizeZ / 2);
    glTexCoord2f(1, 0); glVertex3f(sizeX / 2, -sizeY / 2, sizeZ / 2);
    glTexCoord2f(1, 1); glVertex3f(sizeX / 2, sizeY / 2, sizeZ / 2);
    glTexCoord2f(0, 1); glVertex3f(-sizeX / 2, sizeY / 2, sizeZ / 2);

    // Back
    glNormal3f(0, 0, -1);
    glTexCoord2f(0, 0); glVertex3f(-sizeX / 2, -sizeY / 2, -sizeZ / 2);
    glTexCoord2f(1, 0); glVertex3f(sizeX / 2, -sizeY / 2, -sizeZ / 2);
    glTexCoord2f(1, 1); glVertex3f(sizeX / 2, sizeY / 2, -sizeZ / 2);
    glTexCoord2f(0, 1); glVertex3f(-sizeX / 2, sizeY / 2, -sizeZ / 2);

    // Left
    glNormal3f(-1, 0, 0);
    glTexCoord2f(0, 0); glVertex3f(-sizeX / 2, -sizeY / 2, -sizeZ / 2);
    glTexCoord2f(1, 0); glVertex3f(-sizeX / 2, -sizeY / 2, sizeZ / 2);
    glTexCoord2f(1, 1); glVertex3f(-sizeX / 2, sizeY / 2, sizeZ / 2);
    glTexCoord2f(0, 1); glVertex3f(-sizeX / 2, sizeY / 2, -sizeZ / 2);

    // Right
    glNormal3f(1, 0, 0);
    glTexCoord2f(0, 0); glVertex3f(sizeX / 2, -sizeY / 2, -sizeZ / 2);
    glTexCoord2f(1, 0); glVertex3f(sizeX / 2, -sizeY / 2, sizeZ / 2);
    glTexCoord2f(1, 1); glVertex3f(sizeX / 2, sizeY / 2, sizeZ / 2);
    glTexCoord2f(0, 1); glVertex3f(sizeX / 2, sizeY / 2, -sizeZ / 2);

    // Top
    glNormal3f(0, 1, 0);
    glTexCoord2f(0, 0); glVertex3f(-sizeX / 2, sizeY / 2, sizeZ / 2);
    glTexCoord2f(1, 0); glVertex3f(sizeX / 2, sizeY / 2, sizeZ / 2);
    glTexCoord2f(1, 1); glVertex3f(sizeX / 2, sizeY / 2, -sizeZ / 2);
    glTexCoord2f(0, 1); glVertex3f(-sizeX / 2, sizeY / 2, -sizeZ / 2);

    // Bottom
    glNormal3f(0, -1, 0);
    glTexCoord2f(0, 0); glVertex3f(-sizeX / 2, -sizeY / 2, sizeZ / 2);
    glTexCoord2f(1, 0); glVertex3f(sizeX / 2, -sizeY / 2, sizeZ / 2);
    glTexCoord2f(1, 1); glVertex3f(sizeX / 2, -sizeY / 2, -sizeZ / 2);
    glTexCoord2f(0, 1); glVertex3f(-sizeX / 2, -sizeY / 2, -sizeZ / 2);

    glEnd();
}

void drawRoom() {
    float roomSizeX = 9.0f;   
    float roomSizeZ = 9.0f;   
    float roomHeight = 10.0f;

    // Floor
    drawTexturedQuad(texFloor, -roomSizeX, 0, -roomSizeZ,
        roomSizeX, 0, -roomSizeZ,
        roomSizeX, 0, roomSizeZ,
        -roomSizeX, 0, roomSizeZ);

    // Ceiling
    drawTexturedQuad(texCeil, -roomSizeX, roomHeight, -roomSizeZ,
        roomSizeX, roomHeight, -roomSizeZ,
        roomSizeX, roomHeight, roomSizeZ,
        -roomSizeX, roomHeight, roomSizeZ);

    // Back wall
    drawTexturedQuad(texWall, -roomSizeX, 0, -roomSizeZ,
        roomSizeX, 0, -roomSizeZ,
        roomSizeX, roomHeight, -roomSizeZ,
        -roomSizeX, roomHeight, -roomSizeZ);

    //  FRONT WALL 
    float doorWidth = 3.5f;   
    float doorHeight = 6.0f;  
    float doorX = -doorWidth / 2.0f;
    float wallZ = roomSizeZ;

    // Left part of front wall
    drawTexturedQuad(texWall, -roomSizeX, 0, wallZ,
        doorX, 0, wallZ,
        doorX, roomHeight, wallZ,
        -roomSizeX, roomHeight, wallZ);

    // Right part of front wall
    drawTexturedQuad(texWall, doorX + doorWidth, 0, wallZ,
        roomSizeX, 0, wallZ,
        roomSizeX, roomHeight, wallZ,
        doorX + doorWidth, roomHeight, wallZ);

    // Top part above door
    glBindTexture(GL_TEXTURE_2D, texWall);
    glBegin(GL_QUADS);
    glTexCoord2f(0.0f, 0.0f); glVertex3f(doorX, doorHeight, wallZ);
    glTexCoord2f(1.0f, 0.0f); glVertex3f(doorX + doorWidth, doorHeight, wallZ);
    glTexCoord2f(1.0f, 1.0f); glVertex3f(doorX + doorWidth, roomHeight, wallZ);
    glTexCoord2f(0.0f, 1.0f); glVertex3f(doorX, roomHeight, wallZ);
    glEnd();

    // Left wall
    drawTexturedQuad(texWall, -roomSizeX, 0, -roomSizeZ,
        -roomSizeX, 0, roomSizeZ,
        -roomSizeX, roomHeight, roomSizeZ,
        -roomSizeX, roomHeight, -roomSizeZ);

    // Right wall
    drawTexturedQuad(texWall, roomSizeX, 0, -roomSizeZ,
        roomSizeX, 0, roomSizeZ,
        roomSizeX, roomHeight, roomSizeZ,
        roomSizeX, roomHeight, -roomSizeZ);
}

void drawDoor() {
    float doorWidth = 3.5f;   
    float doorHeight = 6.0f;  
    float doorDepth = 0.1f;
    float wallZ = 9.0f; // match room depth (roomSizeZ)

    glPushMatrix();
    
    glTranslatef(-doorWidth / 2.0f, 0, wallZ);
    glRotatef(doorAngle, 0, 1, 0);

    // Front face
    drawTexturedQuad(texDoor,
        0, 0, 0,
        doorWidth, 0, 0,
        doorWidth, doorHeight, 0,
        0, doorHeight, 0);

    // Back face
    drawTexturedQuad(texDoor,
        0, 0, -doorDepth,
        doorWidth, 0, -doorDepth,
        doorWidth, doorHeight, -doorDepth,
        0, doorHeight, -doorDepth);

    // Top edge
    drawTexturedQuad(texDoor,
        0, doorHeight, 0,
        doorWidth, doorHeight, 0,
        doorWidth, doorHeight, -doorDepth,
        0, doorHeight, -doorDepth);

    // Left edge 
    drawTexturedQuad(texDoor,
        0, 0, 0,
        0, 0, -doorDepth,
        0, doorHeight, -doorDepth,
        0, doorHeight, 0);

    // Right edge
    drawTexturedQuad(texDoor,
        doorWidth, 0, 0,
        doorWidth, 0, -doorDepth,
        doorWidth, doorHeight, -doorDepth,
        doorWidth, doorHeight, 0);

    glPopMatrix();
}


void drawCubeChair(float x, float y, float z) {
    glPushMatrix();
    glTranslatef(x, y, z);
    glRotatef(-135, 0, 1, 0);
    glBindTexture(GL_TEXTURE_2D, texChair);

    float legThickness = 0.2f;
    float legHeight = 1.5f;
    float seatSize = 1.5f;

    // Seat
    glPushMatrix();
    glTranslatef(0, legHeight, 0);
    drawTexturedCube(texChair, seatSize, 0.2f, seatSize);
    glPopMatrix();

    // Legs
    glPushMatrix();
    glTranslatef(-seatSize / 2 + legThickness / 2, legHeight / 2, -seatSize / 2 + legThickness / 2);
    drawTexturedCube(texChair, legThickness, legHeight, legThickness);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(seatSize / 2 - legThickness / 2, legHeight / 2, -seatSize / 2 + legThickness / 2);
    drawTexturedCube(texChair, legThickness, legHeight, legThickness);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(-seatSize / 2 + legThickness / 2, legHeight / 2, seatSize / 2 - legThickness / 2);
    drawTexturedCube(texChair, legThickness, legHeight, legThickness);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(seatSize / 2 - legThickness / 2, legHeight / 2, seatSize / 2 - legThickness / 2);
    drawTexturedCube(texChair, legThickness, legHeight, legThickness);
    glPopMatrix();

    // Backrest
    float backrestHeight = 3.0f;
    float backrestThickness = 0.2f;
    glPushMatrix();
    glTranslatef(0, legHeight + backrestHeight / 2, seatSize / 2 - backrestThickness / 2);
    drawTexturedCube(texChair, seatSize, backrestHeight, backrestThickness);
    glPopMatrix();

    glPopMatrix();
}

void drawRectTable(float x, float y, float z) {
    glPushMatrix();
    glTranslatef(x, y, z);
    glRotatef(90, 0, 1, 0);
    glScalef(1.5, 1.5, 1.5);
    glBindTexture(GL_TEXTURE_2D, texTable);

    float legHeight = 1.7f;
    float legThickness = 0.25f;
    float topThickness = 0.3f;
    float topLength = 3.5f;   
    float topWidth = 2.0f;

    // Tabletop
    glPushMatrix();
    glTranslatef(0, legHeight, 0);
    drawTexturedCube(texTable, topLength + 0.5, topThickness, topWidth + 0.3);
    glPopMatrix();

    float xoff = topLength / 2 - legThickness / 2;
    float zoff = topWidth / 2 - legThickness / 2;

    // Legs
    glPushMatrix();
    glTranslatef(-xoff, legHeight / 2, zoff);
    drawTexturedCube(texTable, legThickness, legHeight, legThickness);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(xoff, legHeight / 2, zoff);
    drawTexturedCube(texTable, legThickness, legHeight, legThickness);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(-xoff, legHeight / 2, -zoff);
    drawTexturedCube(texTable, legThickness, legHeight, legThickness);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(xoff, legHeight / 2, -zoff);
    drawTexturedCube(texTable, legThickness, legHeight, legThickness);
    glPopMatrix();

    glPopMatrix();
}



float rockingAngle = 0.0f;
bool rockingForward = true;

void drawRockingChair(float x, float y, float z) {
    glPushMatrix();
    glTranslatef(x, y, z);
    glRotatef(45, 0, 1, 0);

    
    glRotatef(rockingAngle, 1, 0, 0);
    glBindTexture(GL_TEXTURE_2D, texChair);

    float legHeight = 1.2f;
    float legThickness = 0.15f;
    float seatSizeX = 1.6f;   
    float seatSizeZ = 1.6f;   

    // Seat 
    glPushMatrix();
    glTranslatef(0, legHeight, 0);
    drawTexturedCube(texChair, seatSizeX, 0.2f, seatSizeZ);
    glPopMatrix();

    // Legs
    // Front left
    glPushMatrix();
    glTranslatef(-0.08 - seatSizeX / 2 + legThickness / 2, 0.35 + legHeight / 2, -seatSizeZ / 2 + legThickness / 2);
    drawTexturedCube(texChair, legThickness, legHeight + 0.7, legThickness);
    glPopMatrix();

    // Front right
    glPushMatrix();
    glTranslatef(+0.08 + seatSizeX / 2 - legThickness / 2, 0.35 + legHeight / 2, -seatSizeZ / 2 + legThickness / 2);
    drawTexturedCube(texChair, legThickness, legHeight + 0.7, legThickness);
    glPopMatrix();

    // Back left
    glPushMatrix();
    glTranslatef(-seatSizeX / 2 + legThickness / 2, 1.1 + legHeight / 2, seatSizeZ / 2 - legThickness / 2);
    drawTexturedCube(texChair, legThickness, legHeight + 1.8, legThickness);
    glPopMatrix();

    // Back right
    glPushMatrix();
    glTranslatef(seatSizeX / 2 - legThickness / 2, 1.1 + legHeight / 2, seatSizeZ / 2 - legThickness / 2);
    drawTexturedCube(texChair, legThickness, legHeight + 1.8, legThickness);
    glPopMatrix();

    //backrest
    glPushMatrix();
    glTranslatef(0, legHeight + (0.7f), seatSizeZ / 2 - 0.05f);
    drawTexturedCube(texChair, seatSizeX, 0.15f, 0.15f);  
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0, legHeight + (1.6f), seatSizeZ / 2 - 0.07f);
    drawTexturedCube(texChair, seatSizeX + 0.2, 0.55f, 0.15f);  
    glPopMatrix();

    // === Armrests ===
    float armHeight = 0.7f;
    // Left armrest
    glPushMatrix();
    glTranslatef(-seatSizeX / 2, legHeight + armHeight, -0.15);
    drawTexturedCube(texChair, 0.15f, 0.15f, seatSizeZ + 0.3);
    glPopMatrix();

    // Right armrest
    glPushMatrix();
    glTranslatef(seatSizeX / 2, legHeight + armHeight, -0.15);
    drawTexturedCube(texChair, 0.15f, 0.15f, seatSizeZ + 0.3);
    glPopMatrix();

    
    float rockerThickness = 0.15f;

    // Left rocker
    glPushMatrix();
    glTranslatef(-seatSizeX / 2, 0.1f, 0);
    drawTexturedCube(texChair, rockerThickness, rockerThickness, seatSizeZ + 0.6f);
    glPopMatrix();

    // Right rocker
    glPushMatrix();
    glTranslatef(seatSizeX / 2, 0.1f, 0);
    drawTexturedCube(texChair, rockerThickness, rockerThickness, seatSizeZ + 0.6f);
    glPopMatrix();

    glPopMatrix();
}



void updateRockingChair() {
    if (rockingForward) rockingAngle += 0.005f; 
    else rockingAngle -= 0.005f;

    if (rockingAngle > 10) rockingForward = false;
    if (rockingAngle < -10) rockingForward = true;
}


void drawChandelier(float cx, float cy, float cz,
    int   numBulbs = 8,
    float ringR = 1.6f,   
    float tubeR = 0.12f,  
    float chainLen = 0.8f,
    float bulbR = 0.30f,
    float stemLen = 1.0f)
{
    GLboolean wasTex = glIsEnabled(GL_TEXTURE_2D);
    if (wasTex) glDisable(GL_TEXTURE_2D);

    glPushMatrix();
    glTranslatef(cx, cy, cz);
    glScalef(0.75f, 0.75f, 0.75f);

    glColor3f(0.25f, 0.13f, 0.05f);  


    // Torus ring 
    glPushMatrix();
    glRotatef(90.0f, 1, 0, 0);
    glutSolidTorus(tubeR, ringR, 32, 64);
    glPopMatrix();

    // Short stem 
    GLUquadric* q = gluNewQuadric();
    gluQuadricNormals(q, GLU_SMOOTH);
    glPushMatrix();
    glTranslatef(0.0f, +tubeR, 0.0f);
    glRotatef(-90.0f, 1, 0, 0);
    gluCylinder(q, 0.08, 0.08, stemLen, 16, 1);
    glPopMatrix();

    
    int numConnectors = 6;
    float stemBottomY = 0.0f;  
    float torusY = tubeR;      

    for (int i = 0; i < numConnectors; ++i) {
        float ang = i * (360.0f / numConnectors) * (float)M_PI / 180.0f;
        float xRing = cosf(ang) * ringR;
        float zRing = sinf(ang) * ringR;

        float vx = xRing - 0.0f;
        float vy = torusY - stemBottomY;
        float vz = zRing - 0.0f;
        float len = sqrtf(vx * vx + vy * vy + vz * vz);

        float ux = vx / len;
        float uy = vy / len;
        float uz = vz / len;

        float dot = uz;
        float angleDeg = acosf(dot) * 180.0f / (float)M_PI;

        float ax = -uy;
        float ay = ux;
        float az = 0.0f;
        if (fabs(ax) < 1e-6 && fabs(ay) < 1e-6 && fabs(az) < 1e-6) {
            ax = 1.0f; ay = 0.0f; az = 0.0f;
        }

        glPushMatrix();
        glTranslatef(0.0f, stemBottomY, 0.0f);
        glRotatef(angleDeg, ax, ay, az);
        gluCylinder(q, 0.025, 0.025, len, 12, 1);

        glPopMatrix();
    }

    
    for (int i = 0; i < numBulbs; ++i) {
        const float ang = i * (360.0f / numBulbs);
        const float rad = ang * (float)M_PI / 180.0f;

        const float bx = cosf(rad) * ringR;
        const float bz = sinf(rad) * ringR;
        const float yAttach = -tubeR;

        // ---- Chain 
        glColor3f(0.35f, 0.2f, 0.05f);
        glPushMatrix();
        glTranslatef(bx, yAttach, bz);
        glRotatef(90.0f, 1, 0, 0);
        gluCylinder(q, 0.05, 0.05, chainLen, 12, 1);
        glPopMatrix();

        // small cap
        glPushMatrix();
        glTranslatef(bx, yAttach, bz);
        glutSolidSphere(0.06, 12, 12);
        glPopMatrix();

        const float yBulbCenter = yAttach - chainLen - bulbR;
        glColor3f(1.0f, 0.85f, 0.4f); 


        glPushMatrix();
        glTranslatef(bx, yBulbCenter, bz);
        glutSolidSphere(bulbR, 24, 24);
        glPopMatrix();
    }

    gluDeleteQuadric(q);
    glPopMatrix();

    if (wasTex) glEnable(GL_TEXTURE_2D);
}



void updateLight() {
    GLfloat ambientLight[] = { 0.2f, 0.2f, 0.2f, 1.0f };   
    GLfloat diffuseLight[] = { 0.3f, 0.3f, 0.3f, 1.0f };   

    GLfloat lightPos[] = { 0.0f, 7.0f, 5.0f, 1.0f };

    glLightfv(GL_LIGHT0, GL_AMBIENT, ambientLight);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuseLight);
    glLightfv(GL_LIGHT0, GL_POSITION, lightPos);


}


void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    float lx = sin(camYaw * M_PI / 180.0f) * cos(camPitch * M_PI / 180.0f);
    float ly = sin(camPitch * M_PI / 180.0f);
    float lz = -cos(camYaw * M_PI / 180.0f) * cos(camPitch * M_PI / 180.0f);

    gluLookAt(camX, camY, camZ, camX + lx, camY + ly, camZ + lz, 0, 1, 0);

    glColor3f(1.0f, 1.0f, 1.0f);
    drawRoom();

    drawDoor();

    drawRectTable(-7.0f, 0, 3.0f);
    drawCubeChair(-7.0f, 0, -1.0f);
    drawRockingChair(7.0f, 0.1, 7.0f);
    
    drawChandelier(0.0f, 9.0f, 2.0f);   


    glutSwapBuffers();
}


void updateDoor() {
    if (doorOpen && doorAngle < 90) doorAngle += 0.02f;
    if (!doorOpen && doorAngle > 0) doorAngle -= 0.02f;
}


void idle() {
    updateDoor();
    updateLight();
    updateRockingChair();

    glutPostRedisplay();
}

void keyboard(unsigned char key, int, int) {
    float speed = 0.5f;
    float lx = sin(camYaw * M_PI / 180.0f);
    float lz = -cos(camYaw * M_PI / 180.0f);

    switch (key) {
    case 'w': camX += lx * speed; camZ += lz * speed; break;
    case 's': camX -= lx * speed; camZ -= lz * speed; break;
    case 'a': camX += lz * speed; camZ -= lx * speed; break;
    case 'd': camX -= lz * speed; camZ += lx * speed; break;
    case 'e': doorOpen = !doorOpen; break;
    case 27: exit(0);
    }
}

void specialKeys(int key, int, int) {
    switch (key) {
    case GLUT_KEY_LEFT:  camYaw -= 2; break;
    case GLUT_KEY_RIGHT: camYaw += 2; break;
    case GLUT_KEY_UP:    camPitch += 2; if (camPitch > 89) camPitch = 89; break;
    case GLUT_KEY_DOWN:  camPitch -= 2; if (camPitch < -89) camPitch = -89; break;
    }
}

void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(60, (float)w / h, 1, 100);
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(1000, 600);
    glutCreateWindow("Haunted Room ");

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);       
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);


    initTextures();

    glutDisplayFunc(display);
    glutIdleFunc(idle);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);
    glutReshapeFunc(reshape);

    glutMainLoop();
    return 0;
}
