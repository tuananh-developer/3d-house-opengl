#include <GL/glut.h>
#include <GL/glu.h>
#include <initializer_list>
#include <algorithm>
#include <cmath>
#include <cstdlib>

namespace {
constexpr float PI = 3.14159265358979323846f;
float cameraYaw = 36.0f, cameraPitch = 22.0f, cameraDistance = 42.0f;
float targetY = 3.1f;
int mouseX = 0, mouseY = 0;
bool orbiting = false, nightScene = false, wireframe = false;

struct V3 { float x,y,z; };

void setMaterial(float r,float g,float b,float shine=32.0f,
                 float er=0.0f,float eg=0.0f,float eb=0.0f) {
    GLfloat ambient[]  = {r*0.30f,g*0.30f,b*0.30f,1.0f};
    GLfloat diffuse[]  = {r,g,b,1.0f};
    GLfloat specular[] = {0.22f,0.22f,0.22f,1.0f};
    GLfloat emission[] = {er,eg,eb,1.0f};
    glMaterialfv(GL_FRONT_AND_BACK,GL_AMBIENT,ambient);
    glMaterialfv(GL_FRONT_AND_BACK,GL_DIFFUSE,diffuse);
    glMaterialfv(GL_FRONT_AND_BACK,GL_SPECULAR,specular);
    glMaterialfv(GL_FRONT_AND_BACK,GL_EMISSION,emission);
    glMaterialf(GL_FRONT_AND_BACK,GL_SHININESS,shine);
    glColor4f(r,g,b,1.0f);
}
void box(float x,float y,float z,float w,float h,float d,
         float r,float g,float b,float shine=28.0f) {
    glPushMatrix();
    glTranslatef(x,y,z);
    glScalef(w,h,d);
    setMaterial(r,g,b,shine);
    glutSolidCube(1.0);
    glPopMatrix();
}
void quad(const V3&a,const V3&b,const V3&c,const V3&d,
          float nx,float ny,float nz,float r,float g,float bl,float shine=28.0f) {
    setMaterial(r,g,bl,shine);
    glNormal3f(nx,ny,nz);
    glBegin(GL_QUADS);
    glVertex3f(a.x,a.y,a.z); glVertex3f(b.x,b.y,b.z);
    glVertex3f(c.x,c.y,c.z); glVertex3f(d.x,d.y,d.z);
    glEnd();
}
void triangle(const V3&a,const V3&b,const V3&c,
              float nx,float ny,float nz,float r,float g,float bl) {
    setMaterial(r,g,bl,24);
    glNormal3f(nx,ny,nz);
    glBegin(GL_TRIANGLES);
    glVertex3f(a.x,a.y,a.z); glVertex3f(b.x,b.y,b.z); glVertex3f(c.x,c.y,c.z);
    glEnd();
}
void cylinder(float x,float y,float z,float radius,float height,
              float r,float g,float b,int slices=20) {
    glPushMatrix();
    glTranslatef(x,y,z);
    glRotatef(-90.0f,1.0f,0.0f,0.0f); // GLU cylinders are Z-aligned; rotate them upright.
    setMaterial(r,g,b,30);
    GLUquadric* q=gluNewQuadric();
    gluQuadricNormals(q,GLU_SMOOTH);
    gluCylinder(q,radius,radius,height,slices,2);
    gluDisk(q,0,radius,slices,1);
    glTranslatef(0,0,height);
    gluDisk(q,0,radius,slices,1);
    gluDeleteQuadric(q);
    glPopMatrix();
}
void sphere(float x,float y,float z,float sx,float sy,float sz,
            float r,float g,float b,float shine=28.0f) {
    glPushMatrix();
    glTranslatef(x,y,z);
    glScalef(sx,sy,sz);
    setMaterial(r,g,b,shine);
    glutSolidSphere(1.0,20,16);
    glPopMatrix();
}
void glowSphere(float x,float y,float z,float radius,float r,float g,float b) {
    glDisable(GL_LIGHTING);
    glColor3f(r,g,b);
    glPushMatrix(); glTranslatef(x,y,z); glutSolidSphere(radius,12,10); glPopMatrix();
    glEnable(GL_LIGHTING);
}
void line3(const V3&a,const V3&b,float width,float r,float g,float bl) {
    glDisable(GL_LIGHTING);
    glLineWidth(width); glColor3f(r,g,bl);
    glBegin(GL_LINES); glVertex3f(a.x,a.y,a.z); glVertex3f(b.x,b.y,b.z); glEnd();
    glEnable(GL_LIGHTING);
}
void glassPanel(float x,float y,float z,float w,float h,bool horizontalBars=true) {
    // Dark, slightly reflective blue glazing; metal mullions sit proud of the glass.
    box(x,y,z,w,h,0.045f,0.055f,0.13f,0.18f,100);
    box(x,y,z+0.035f,w-0.12f,h-0.12f,0.025f,0.10f,0.28f,0.35f,110);
    const float frame=0.075f;
    box(x-w/2,y,z+0.08f,frame,h+0.08f,0.11f,0.095f,0.105f,0.11f,75);
    box(x+w/2,y,z+0.08f,frame,h+0.08f,0.11f,0.095f,0.105f,0.11f,75);
    box(x,y-h/2,z+0.08f,w+0.08f,frame,0.11f,0.095f,0.105f,0.11f,75);
    box(x,y+h/2,z+0.08f,w+0.08f,frame,0.11f,0.105f,0.11f,75);
    // Fine vertical mullions.
    const int divisions=std::max(1,static_cast<int>(w/1.35f));
    for(int i=1;i<divisions;i++)
        box(x-w/2+w*i/divisions,y,z+0.10f,0.035f,h-0.10f,0.10f,0.12f,0.13f,0.14f,70);
    if(horizontalBars)
        box(x,y,z+0.10f,w-0.08f,0.035f,0.10f,0.12f,0.13f,0.14f,70);
    // Lit interior ceiling line behind the glazing.
    if(nightScene) {
        glDisable(GL_LIGHTING);
        glColor3f(1.0f,0.63f,0.30f);
        glBegin(GL_LINES);
        glVertex3f(x-w/2+0.18f,y+h/2-0.22f,z-0.055f);
        glVertex3f(x+w/2-0.18f,y+h/2-0.22f,z-0.055f);
        glEnd();
        glEnable(GL_LIGHTING);
    }
}
void archRing(float cx,float baseY,float springY,float z,float innerR,float outerR,
              float r,float g,float b) {
    // Individual voussoirs create a stone arch rather than a flat decorative decal.
    const int n=28;
    for(int i=0;i<n;i++) {
        float a0=PI*i/n, a1=PI*(i+1)/n;
        V3 p0{cx+innerR*std::cos(a0),springY+innerR*std::sin(a0),z};
        V3 p1{cx+outerR*std::cos(a0),springY+outerR*std::sin(a0),z};
        V3 p2{cx+outerR*std::cos(a1),springY+outerR*std::sin(a1),z};
        V3 p3{cx+innerR*std::cos(a1),springY+innerR*std::sin(a1),z};
        float shade=(i%2==0)?1.0f:0.90f;
        quad(p0,p1,p2,p3,0,0,1,r*shade,g*shade,b*shade,35);
    }
    box(cx-innerR-0.18f,(baseY+springY)/2,z,0.36f,springY-baseY,0.34f,r,g,b);
    box(cx+innerR+0.18f,(baseY+springY)/2,z,0.36f,springY-baseY,0.34f,r,g,b);
}
void archedEntry() {
    const float cx=0.35f, base=0.60f, spring=4.95f, z=5.10f;
    // Deep stone portal and shadow reveal.
    box(cx,3.48f,4.82f,5.1f,6.25f,0.55f,0.27f,0.28f,0.29f,45);
    box(cx,2.75f,5.18f,3.35f,4.30f,0.12f,0.035f,0.07f,0.09f,70);
    // Arched glass: rectangular lower field and semicircular crown.
    quad({cx-1.50f,base,z+0.10f},{cx+1.50f,base,z+0.10f},
         {cx+1.50f,spring,z+0.10f},{cx-1.50f,spring,z+0.10f},
         0,0,1,0.075f,0.22f,0.29f,100);
    setMaterial(0.08f,0.24f,0.31f,100);
    glBegin(GL_TRIANGLE_FAN);
    glNormal3f(0,0,1); glVertex3f(cx,spring,z+0.10f);
    for(int i=0;i<=40;i++) {
        float a=PI*i/40.0f;
        glVertex3f(cx+1.50f*std::cos(a),spring+1.50f*std::sin(a),z+0.10f);
    }
    glEnd();
    // Double timber door and brass pull handles.
    box(cx-0.68f,2.45f,z+0.19f,1.28f,3.65f,0.16f,0.20f,0.095f,0.045f,55);
    box(cx+0.68f,2.45f,z+0.19f,1.28f,3.65f,0.16f,0.25f,0.12f,0.055f,55);
    for(int side=-1;side<=1;side+=2) {
        float dx=cx+side*0.68f;
        box(dx,2.45f,z+0.29f,0.035f,3.25f,0.035f,0.42f,0.25f,0.10f,80);
        box(dx-side*0.43f,2.45f,z+0.29f,0.025f,3.25f,0.035f,0.42f,0.25f,0.10f,80);
        sphere(dx-side*0.10f,2.55f,z+0.34f,0.045f,0.045f,0.045f,0.85f,0.62f,0.25f,90);
    }
    // Transoms and radial muntins inside the arch.
    box(cx,4.86f,z+0.25f,2.95f,0.055f,0.08f,0.08f,0.11f,0.13f,80);
    for(int i=-2;i<=2;i++)
        box(cx+i*0.48f,5.65f,z+0.23f,0.035f,1.25f,0.08f,0.10f,0.13f,0.15f,75);
    archRing(cx,base,spring,z+0.30f,1.62f,2.02f,0.72f,0.70f,0.65f);
    // Tall pilasters, cap stones and warm wall sconces.
    for(int side=-1;side<=1;side+=2) {
        float px=cx+side*2.35f;
        box(px,3.30f,z+0.23f,0.45f,5.7f,0.45f,0.68f,0.67f,0.61f,50);
        box(px,6.18f,z+0.23f,0.72f,0.22f,0.58f,0.78f,0.75f,0.68f,55);
        box(px,3.95f,z+0.50f,0.28f,0.65f,0.18f,0.22f,0.12f,0.07f,75);
        glowSphere(px,4.35f,z+0.64f,0.12f,1.0f,0.66f,0.30f);
    }
    // Keystones across the crown.
    box(cx,7.03f,z+0.25f,0.54f,0.54f,0.50f,0.82f,0.79f,0.72f,45);
}
void roofTiles() {
    // Gabled slate roof with individually laid tile courses on both slopes.
    const float ridgeY=9.15f, eaveY=7.12f, ridgeZ=0.0f, eaveZ=5.45f;
    const float ridgeHalf=6.65f, eaveHalf=8.75f;
    quad({-ridgeHalf,ridgeY,ridgeZ},{ridgeHalf,ridgeY,ridgeZ},
         {eaveHalf,eaveY,eaveZ},{-eaveHalf,eaveY,eaveZ},
         0,0.40f,0.92f,0.075f,0.085f,0.10f,48);
    quad({ridgeHalf,ridgeY,-ridgeZ},{-ridgeHalf,ridgeY,-ridgeZ},
         {-eaveHalf,eaveY,-eaveZ},{eaveHalf,eaveY,-eaveZ},
         0,0.40f,-0.92f,0.075f,0.085f,0.10f,48);
    for(int row=0;row<11;row++) {
        float z0=0.24f+row*0.47f, z1=z0+0.42f;
        float t0=z0/eaveZ, t1=z1/eaveZ;
        float y0=ridgeY+(eaveY-ridgeY)*t0+0.025f;
        float y1=ridgeY+(eaveY-ridgeY)*t1+0.025f;
        float xh0=ridgeHalf+(eaveHalf-ridgeHalf)*t0;
        float xh1=ridgeHalf+(eaveHalf-ridgeHalf)*t1;
        int cols=static_cast<int>((xh0+xh1));
        for(int c=0;c<cols;c++) {
            float u0=-1.0f+2.0f*c/cols, u1=-1.0f+2.0f*(c+0.92f)/cols;
            float xa0=u0*xh0, xb0=u1*xh0, xa1=u0*xh1, xb1=u1*xh1;
            float tone=(c%3==0)?0.105f:0.085f;
            quad({xa0,y0,z0},{xb0,y0,z0},{xb1,y1,z1},{xa1,y1,z1},
                 0,0.40f,0.92f,tone,tone*1.08f,tone*1.16f,35);
            quad({xa0,y0,-z0},{xb0,y0,-z0},{xb1,y1,-z1},{xa1,y1,-z1},
                 0,0.40f,-0.92f,tone,tone*1.08f,tone*1.16f,35);
        }
    }
    // Ridge cap, eave fascia and roof edge trim.
    box(0,9.18f,0,13.8f,0.22f,0.28f,0.12f,0.13f,0.15f,60);
    box(0,7.08f,5.45f,18.0f,0.34f,0.42f,0.10f,0.11f,0.12f,60);
    box(0,7.08f,-5.45f,18.0f,0.34f,0.42f,0.10f,0.11f,0.12f,60);
}
void mainVilla() {
    // Foundation and pale limestone volumes.
    box(0,0.34f,0,18.8f,0.68f,11.2f,0.43f,0.43f,0.40f,25);
    box(0,2.35f,0,17.6f,3.75f,10.0f,0.78f,0.76f,0.69f,38);
    box(0,5.22f,-0.15f,16.9f,2.45f,9.5f,0.84f,0.83f,0.78f,38);
    // Horizontal string courses and dark reveal bands.
    box(0,4.20f,0,18.0f,0.22f,10.45f,0.30f,0.31f,0.32f,42);
    box(0,6.55f,0,17.8f,0.18f,10.3f,0.70f,0.68f,0.63f,42);
    // Front and side glazing.
    glassPanel(-5.05f,2.30f,5.08f,5.05f,2.65f,true);
    glassPanel(4.95f,2.30f,5.08f,4.75f,2.55f,true);
    glassPanel(-4.65f,5.34f,4.92f,4.65f,1.65f,true);
    glassPanel(4.85f,5.34f,4.92f,4.85f,1.65f,true);
    // Side windows are recessed along the right wing.
    glassPanel(8.86f,2.45f,0.2f,0.08f,2.20f,false);
    // Central dramatic entry tower.
    archedEntry();
    // Upper balcony slab, balustrade and corner columns.
    box(4.65f,3.82f,5.73f,7.4f,0.20f,1.55f,0.68f,0.66f,0.60f,48);
    box(4.65f,4.42f,6.43f,7.2f,0.10f,0.10f,0.72f,0.70f,0.65f,68);
    for(int i=0;i<17;i++)
        box(1.20f+i*0.43f,4.12f,6.43f,0.065f,0.55f,0.065f,0.76f,0.74f,0.68f,55);
    for(float x : {-7.4f,7.4f}) {
        box(x,2.28f,5.03f,0.42f,3.45f,0.48f,0.77f,0.75f,0.68f,45);
        box(x,4.05f,5.03f,0.62f,0.20f,0.62f,0.85f,0.82f,0.74f,50);
    }
    // Entry stair with layered stone treads.
    for(int i=0;i<5;i++)
        box(0.35f,0.12f+i*0.13f,7.2f-i*0.50f,5.15f,0.24f,0.55f,0.68f,0.65f,0.58f,28);
    // Roof and gable end returns.
    roofTiles();
    triangle({-6.7f,7.05f,0.0f},{-6.7f,9.10f,0.0f},{-6.7f,7.05f,5.2f},
             -1,0,0,0.74f,0.72f,0.66f);
    triangle({6.7f,7.05f,0.0f},{6.7f,7.05f,5.2f},{6.7f,9.10f,0.0f},
             1,0,0,0.74f,0.72f,0.66f);
    // Garage: separate pale stone wing with a deep illuminated portal.
    box(11.85f,2.0f,0.35f,6.7f,3.55f,7.25f,0.77f,0.75f,0.68f,36);
    box(11.85f,3.93f,0.35f,7.25f,0.28f,7.75f,0.13f,0.14f,0.15f,52);
    box(11.85f,1.95f,4.04f,5.35f,2.92f,0.12f,0.025f,0.035f,0.045f,45);
    // Garage portal surround.
    box(9.05f,1.98f,4.30f,0.36f,3.55f,0.42f,0.65f,0.63f,0.57f,42);
    box(14.65f,1.98f,4.30f,0.36f,3.55f,0.42f,0.65f,0.63f,0.57f,42);
    box(11.85f,3.73f,4.30f,5.95f,0.38f,0.42f,0.68f,0.66f,0.60f,42);
    box(11.85f,3.43f,4.56f,5.65f,0.07f,0.05f,0.94f,0.60f,0.27f,70);
    // Garage ceiling strips.
    for(int i=0;i<4;i++)
        box(10.0f+i*1.2f,3.16f,3.50f,0.70f,0.035f,0.10f,1.0f,0.65f,0.32f,60);
    // Stone bands and corner detailing.
    for(int i=0;i<5;i++)
        box(-8.55f+i*0.30f,0.95f,5.02f,0.14f,0.16f,0.17f,0.68f,0.66f,0.60f,24);
}
void wheel(float x,float y,float z) {
    glPushMatrix();
    glTranslatef(x,y,z);
    glRotatef(90,0,1,0); // Wheel axle runs along X.
    setMaterial(0.025f,0.028f,0.032f,18);
    GLUquadric* q=gluNewQuadric();
    gluCylinder(q,0.39f,0.39f,0.20f,24,1);
    gluDisk(q,0,0.39f,24,1);
    glTranslatef(0,0,0.20f);
    setMaterial(0.55f,0.57f,0.58f,95);
    gluDisk(q,0,0.25f,24,1);
    gluDeleteQuadric(q);
    glPopMatrix();
}
void luxuryCar() {
    // A low-poly executive coupe, placed inside the open garage.
    box(11.85f,0.70f,2.15f,4.35f,0.72f,1.85f,0.055f,0.075f,0.095f,90);
    box(11.85f,1.25f,2.10f,2.55f,0.90f,1.48f,0.035f,0.055f,0.075f,95);
    box(11.85f,0.62f,3.12f,3.95f,0.20f,0.08f,0.10f,0.11f,0.12f,65);
    // Glazed windshield and rear glass.
    quad({10.72f,1.45f,2.78f},{12.98f,1.45f,2.78f},
         {12.70f,1.72f,1.58f},{11.00f,1.72f,1.58f},
         0,0.8f,0.6f,0.055f,0.16f,0.20f,105);
    quad({11.00f,1.72f,1.55f},{12.70f,1.72f,1.55f},
         {12.82f,1.43f,1.20f},{10.88f,1.43f,1.20f},
         0,0.8f,-0.6f,0.045f,0.12f,0.16f,95);
    for(float x : {10.30f,13.40f}) {
        wheel(x,0.46f,1.55f); wheel(x,0.46f,2.82f);
    }
    // Headlamps and chrome grille.
    box(10.52f,0.82f,3.10f,0.62f,0.18f,0.07f,0.82f,0.88f,0.92f,100);
    box(13.18f,0.82f,3.10f,0.62f,0.18f,0.07f,0.82f,0.88f,0.92f,100);
    box(11.85f,0.72f,3.13f,1.15f,0.25f,0.06f,0.19f,0.22f,0.24f,85);
}
void poolAndWaterfall() {
    // Coping, dark tiled basin and turquoise water.
    box(-8.55f,0.05f,10.0f,9.6f,0.35f,6.7f,0.60f,0.58f,0.52f,38);
    box(-8.55f,0.19f,10.0f,8.95f,0.12f,6.05f,0.035f,0.12f,0.17f,85);
    box(-8.55f,0.27f,10.0f,8.55f,0.055f,5.72f,0.035f,0.34f,0.46f,105);
    // Subtle pool lane / mosaic seams.
    for(int i=0;i<11;i++)
        line3({-12.7f+i*0.80f,0.305f,7.25f},{-12.7f+i*0.80f,0.305f,12.75f},
              1.0f,0.10f,0.42f,0.52f);
    // Waterfall feature wall with a bright sheet of falling water.
    box(-12.15f,1.10f,6.25f,2.55f,2.25f,0.48f,0.35f,0.36f,0.36f,40);
    box(-12.15f,2.30f,6.25f,2.82f,0.24f,0.72f,0.12f,0.13f,0.14f,55);
    quad({-13.12f,2.12f,6.69f},{-11.18f,2.12f,6.69f},
         {-11.18f,0.34f,6.69f},{-13.12f,0.34f,6.69f},
         0,0,1,0.25f,0.72f,0.83f,100);
    for(int i=0;i<14;i++) {
        float x=-13.0f+(i%7)*0.28f, y=0.45f+(i/7)*0.45f;
        line3({x,y,6.72f},{x+0.04f,y-0.27f,6.72f},1.4f,0.72f,0.92f,0.98f);
    }
    // Pool steps and underwater lights.
    box(-4.35f,0.14f,10.0f,0.34f,0.26f,1.6f,0.64f,0.62f,0.55f,36);
    for(float x : {-12.0f,-8.5f,-5.0f})
        glowSphere(x,0.28f,12.65f,0.10f,0.28f,0.78f,1.0f);
}
void paving() {
    // Broad wet-look stone driveway to the garage and entrance.
    box(5.4f,-0.03f,10.2f,22.0f,0.16f,10.5f,0.31f,0.32f,0.32f,55);
    for(int row=0;row<9;row++) {
        float z=5.4f+row*1.16f;
        for(int col=0;col<12;col++) {
            float x=-5.0f+col*1.82f+((row%2)*0.88f);
            box(x,0.065f,z,1.68f,0.035f,1.02f,
                (row+col)%3==0?0.44f:0.38f,
                (row+col)%3==0?0.43f:0.37f,
                (row+col)%3==0?0.39f:0.34f,32);
        }
    }
    // Broad front steps and landing.
    box(0.25f,0.04f,7.45f,8.4f,0.18f,2.2f,0.62f,0.59f,0.53f,32);
}
void shrub(float x,float z,float scale=1.0f) {
    sphere(x,0.48f*scale,z,0.72f*scale,0.48f*scale,0.68f*scale,0.13f,0.38f,0.18f,20);
    sphere(x-0.40f*scale,0.38f*scale,z+0.08f,0.48f*scale,0.38f*scale,0.45f*scale,0.15f,0.44f,0.21f,20);
    sphere(x+0.42f*scale,0.40f*scale,z-0.10f,0.48f*scale,0.40f*scale,0.48f*scale,0.08f,0.29f,0.15f,20);
}
void tree(float x,float z,float scale=1.0f) {
    cylinder(x,0,z,0.18f*scale,2.5f*scale,0.29f,0.16f,0.08f,16);
    sphere(x,2.75f*scale,z,0.95f*scale,1.05f*scale,0.90f*scale,0.06f,0.25f,0.13f,22);
    sphere(x-0.56f*scale,2.42f*scale,z+0.12f,0.68f*scale,0.75f*scale,0.68f*scale,0.10f,0.42f,0.18f,22);
    sphere(x+0.50f*scale,2.44f*scale,z-0.15f,0.68f*scale,0.80f*scale,0.70f*scale,0.09f,0.37f,0.17f,22);
    sphere(x,3.40f*scale,z-0.08f,0.67f*scale,0.74f*scale,0.66f*scale,0.16f,0.48f,0.22f,22);
}
void palm(float x,float z,float scale=1.0f) {
    cylinder(x,0,z,0.16f*scale,3.4f*scale,0.48f,0.29f,0.14f,16);
    for(int i=0;i<9;i++) {
        float a=2.0f*PI*i/9.0f;
        float dx=std::cos(a), dz=std::sin(a);
        V3 root{x,3.25f*scale,z};
        V3 tip{x+dx*2.25f*scale,3.10f*scale,z+dz*2.25f*scale};
        V3 mid{x+dx*1.10f*scale,3.85f*scale,z+dz*1.10f*scale};
        triangle(root,mid,tip,0,1,0,0.16f,0.47f,0.24f);
        line3(root,tip,1.6f,0.36f,0.48f,0.23f);
    }
}
void garden() {
    // Lawn and low perimeter boundary.
    box(0,-0.28f,1.5f,38.0f,0.30f,34.0f,0.18f,0.39f,0.16f,15);
    box(0,0.50f,-14.8f,34.0f,1.0f,0.32f,0.45f,0.44f,0.40f,22);
    box(-17.0f,0.50f,0.5f,0.32f,1.0f,29.0f,0.45f,0.44f,0.40f,22);
    box(17.0f,0.50f,0.5f,0.32f,1.0f,29.0f,0.45f,0.44f,0.40f,22);
    paving();
    poolAndWaterfall();
    luxuryCar();
    // Layered flower beds at the water edge and along the approach.
    for(int i=0;i<8;i++) {
        float x=-13.0f+i*1.45f;
        box(x,0.06f,5.25f,1.22f,0.20f,0.95f,0.22f,0.23f,0.16f,20);
        shrub(x,5.20f,0.52f);
        for(int j=0;j<3;j++)
            sphere(x-0.35f+j*0.32f,0.48f,5.58f,0.09f,0.09f,0.09f,
                   j%2?0.87f:0.82f,0.20f,0.43f,28);
    }
    // Framing palms and canopy trees.
    palm(-15.0f,3.2f,1.15f); palm(16.0f,1.5f,1.18f);
    palm(-15.5f,12.0f,0.92f); palm(15.5f,12.5f,0.95f);
    tree(-13.8f,-6.0f,1.35f); tree(15.0f,-7.5f,1.25f);
    tree(-16.0f,8.0f,0.95f); tree(15.5f,8.0f,1.0f);
    // Clipped hedges and ornamental topiary around the entry court.
    for(int i=0;i<7;i++) {
        float x=-8.0f+i*2.55f;
        shrub(x,8.20f,0.72f);
        sphere(x,1.02f,8.20f,0.34f,0.80f,0.34f,0.07f,0.29f,0.13f,24);
    }
    // Stone bollards with amber lanterns.
    for(int i=0;i<8;i++) {
        float x=-9.2f+i*2.65f;
        box(x,0.48f,6.9f,0.32f,0.95f,0.32f,0.20f,0.21f,0.20f,35);
        box(x,1.0f,6.9f,0.42f,0.12f,0.42f,0.54f,0.50f,0.42f,45);
        glowSphere(x,1.18f,6.9f,0.12f,1.0f,0.61f,0.27f);
    }
    // Slim architectural lights washing the façade.
    for(float x : {-6.6f,-3.5f,3.5f,6.7f})
        glowSphere(x,0.82f,5.22f,0.10f,1.0f,0.70f,0.38f);
}

void skyColorAt(float t,float& r,float& g,float& b) {
    // A continuous atmospheric gradient: pale near the horizon, richer blue overhead.
    const float stops[4][3] = {
        {0.76f,0.85f,0.89f},
        {0.58f,0.76f,0.86f},
        {0.37f,0.63f,0.83f},
        {0.19f,0.43f,0.73f}
    };
    const float scaled=std::clamp(t,0.0f,1.0f)*3.0f;
    const int index=std::min(2,static_cast<int>(scaled));
    const float f=scaled-index;
    const float smooth=f*f*(3.0f-2.0f*f);
    r=stops[index][0]+(stops[index+1][0]-stops[index][0])*smooth;
    g=stops[index][1]+(stops[index+1][1]-stops[index][1])*smooth;
    b=stops[index][2]+(stops[index+1][2]-stops[index][2])*smooth;
}
void softSkyEllipse(float cx,float cy,float rx,float ry,
                    float alpha,float red,float green,float blue) {
    // Radially faded ellipse: no hard circular cloud edge.
    const int segments=64;
    glBegin(GL_TRIANGLE_FAN);
    glColor4f(red,green,blue,alpha);
    glVertex2f(cx,cy);
    for(int i=0;i<=segments;i++) {
        const float a=2.0f*PI*i/segments;
        glColor4f(red,green,blue,0.0f);
        glVertex2f(cx+std::cos(a)*rx,cy+std::sin(a)*ry);
    }
    glEnd();
}
void softCloudBank(float cx,float cy,float rx,float ry,float strength) {
    // Cool shadow underlay, followed by broad overlapping translucent cloud masses.
    softSkyEllipse(cx+rx*0.04f,cy-ry*0.28f,rx*0.98f,ry*0.76f,
                   strength*0.25f,0.48f,0.59f,0.68f);
    softSkyEllipse(cx-rx*0.30f,cy+ry*0.02f,rx*0.58f,ry*0.74f,
                   strength*0.62f,0.98f,0.99f,1.00f);
    softSkyEllipse(cx+rx*0.18f,cy+ry*0.13f,rx*0.72f,ry*0.82f,
                   strength*0.55f,0.99f,0.995f,1.00f);
    softSkyEllipse(cx+rx*0.48f,cy-ry*0.02f,rx*0.50f,ry*0.62f,
                   strength*0.38f,0.96f,0.98f,1.00f);
    // Thin, high wisps soften the silhouette and break up the repeated oval shape.
    softSkyEllipse(cx-rx*0.02f,cy+ry*0.62f,rx*1.08f,ry*0.20f,
                   strength*0.22f,0.99f,0.995f,1.00f);
}
void drawSky() {
    // Full viewport sky with a smooth zenith-to-horizon colour transition.
    GLint viewport[4]={0,0,1440,960};
    glGetIntegerv(GL_VIEWPORT,viewport);
    const float width=static_cast<float>(std::max(1,viewport[2]));
    const float height=static_cast<float>(std::max(1,viewport[3]));

    glDisable(GL_LIGHTING);
    glDisable(GL_DEPTH_TEST);
    glDepthMask(GL_FALSE);
    glDisable(GL_CULL_FACE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
    glShadeModel(GL_SMOOTH);

    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0.0,width,0.0,height);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    // Fine vertical bands avoid the visibly flat two-colour gradient.
    glBegin(GL_QUAD_STRIP);
    for(int y=0;y<=static_cast<int>(height);y+=6) {
        float r,g,b;
        skyColorAt(static_cast<float>(y)/height,r,g,b);
        glColor3f(r,g,b); glVertex2f(0.0f,static_cast<float>(y));
        glColor3f(r,g,b); glVertex2f(width,static_cast<float>(y));
    }
    glEnd();

    // Soft atmospheric veil along the distant horizon, no sharp hill cut-outs.
    glBegin(GL_QUAD_STRIP);
    for(int y=0;y<=static_cast<int>(height*0.24f);y+=6) {
        const float t=static_cast<float>(y)/(height*0.24f);
        const float a=0.12f*(1.0f-t);
        glColor4f(0.83f,0.90f,0.91f,a);
        glVertex2f(0.0f,static_cast<float>(y));
        glVertex2f(width,static_cast<float>(y));
    }
    glEnd();

    // Diffuse sunlight: a wide, low-opacity halo rather than a hard yellow disc.
    softSkyEllipse(width*0.80f,height*0.78f,width*0.13f,height*0.18f,
                   0.075f,1.0f,0.91f,0.70f);
    softSkyEllipse(width*0.80f,height*0.78f,width*0.065f,height*0.09f,
                   0.065f,1.0f,0.96f,0.84f);

    // Sparse cloud banks at different apparent distances, with low contrast.
    softCloudBank(width*0.20f,height*0.77f,width*0.16f,height*0.050f,0.20f);
    softCloudBank(width*0.54f,height*0.88f,width*0.12f,height*0.034f,0.13f);
    softCloudBank(width*0.91f,height*0.62f,width*0.13f,height*0.042f,0.17f);
    // Very thin cirrus strokes add scale without drawing cartoon cotton balls.
    softSkyEllipse(width*0.43f,height*0.69f,width*0.20f,height*0.010f,
                   0.075f,0.98f,0.99f,1.0f);
    softSkyEllipse(width*0.70f,height*0.56f,width*0.15f,height*0.008f,
                   0.055f,0.98f,0.99f,1.0f);

    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);

    glDisable(GL_BLEND);
    glDepthMask(GL_TRUE);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);
}
void flower(float x,float z,float r,float g,float b,float scale=1.0f) {
    // Stem, five rounded petals and a contrasting pollen centre.
    cylinder(x,0.0f,z,0.024f*scale,0.62f*scale,0.12f,0.38f,0.17f,10);
    const float headY=0.66f*scale;
    for(int i=0;i<5;i++) {
        float a=2.0f*PI*i/5.0f;
        sphere(x+std::cos(a)*0.12f*scale,headY,z+std::sin(a)*0.12f*scale,
               0.105f*scale,0.075f*scale,0.105f*scale,r,g,b,34);
    }
    sphere(x,headY,z,0.073f*scale,0.073f*scale,0.073f*scale,1.0f,0.78f,0.18f,45);
}
void colourfulFlowerBeds() {
    const float colours[][3]={
        {0.95f,0.22f,0.38f},{0.95f,0.58f,0.12f},{0.68f,0.34f,0.88f},
        {0.98f,0.76f,0.84f},{0.98f,0.92f,0.62f},{0.20f,0.62f,0.92f}
    };
    // Bright planting ribbons frame the driveway and pool without hiding the façade.
    for(int row=0;row<2;row++) {
        float z=7.9f+row*1.15f;
        for(int i=0;i<19;i++) {
            float x=-15.0f+i*1.65f+(row%2)*0.55f;
            if(x>-3.0f && x<2.0f) continue; // Keep the entrance stair clear.
            const float* c=colours[(i+row*2)%6];
            flower(x,z,c[0],c[1],c[2],0.80f+(i%3)*0.08f);
        }
    }
    // Coloured flowers and low groundcover along both pool edges.
    for(int i=0;i<18;i++) {
        float x=-13.0f+i*0.52f;
        const float* c=colours[i%6];
        flower(x,13.55f,c[0],c[1],c[2],0.72f);
        if(i%2==0) flower(x+0.25f,6.05f,c[2],c[0],c[1],0.62f);
    }
}
void lawnAccents() {
    // Vary the lawn greens with small ornamental planting islands.
    for(int i=0;i<10;i++) {
        float x=-15.0f+i*3.2f;
        float z=-9.0f+(i%2)*3.0f;
        box(x,-0.105f,z,2.35f,0.035f,1.25f,
            (i%2)?0.19f:0.16f,(i%2)?0.38f:0.34f,(i%2)?0.15f:0.12f,14);
        shrub(x,z,0.58f);
        for(int j=0;j<3;j++)
            flower(x-0.50f+j*0.50f,z+0.38f,
                   j==0?0.96f:0.84f,j==1?0.34f:0.24f,j==2?0.90f:0.42f,0.58f);
    }
}

void setupLighting() {
    GLfloat ambientNight[]={0.20f,0.21f,0.27f,1.0f};
    GLfloat ambientDay[]={0.72f,0.74f,0.78f,1.0f};
    GLfloat keyDiffuse[]={1.0f,0.96f,0.86f,1.0f};
    GLfloat keyPos[]={-10.0f,24.0f,10.0f,1.0f};
    GLfloat fillDiffuse[]={0.26f,0.36f,0.55f,1.0f};
    GLfloat fillPos[]={12.0f,11.0f,-12.0f,1.0f};
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT,nightScene?ambientNight:ambientDay);
    glEnable(GL_LIGHT0); glLightfv(GL_LIGHT0,GL_DIFFUSE,keyDiffuse); glLightfv(GL_LIGHT0,GL_POSITION,keyPos);
    glEnable(GL_LIGHT1); glLightfv(GL_LIGHT1,GL_DIFFUSE,fillDiffuse); glLightfv(GL_LIGHT1,GL_POSITION,fillPos);
}
void drawHud() {
    glDisable(GL_LIGHTING);
    glMatrixMode(GL_PROJECTION); glPushMatrix(); glLoadIdentity(); gluOrtho2D(0,1280,0,850);
    glMatrixMode(GL_MODELVIEW); glPushMatrix(); glLoadIdentity();
    glColor3f(0.96f,0.91f,0.82f);
    glRasterPos2i(26,812);
    const char* title=nightScene ? "AURELIA  /  PRIVATE ESTATE  -  EVENING" : "AURELIA  /  PRIVATE ESTATE  -  DAYLIGHT DESIGN";
    for(const char*p=title;*p;++p) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18,*p);
    glColor3f(0.82f,0.84f,0.88f);
    glRasterPos2i(26,786);
    const char* controls="LEFT DRAG: ORBIT     WHEEL: ZOOM     D: DAY / NIGHT     V: WIREFRAME     R: RESET     Q: QUIT";
    for(const char*p=controls;*p;++p) glutBitmapCharacter(GLUT_BITMAP_8_BY_13,*p);
    glPopMatrix(); glMatrixMode(GL_PROJECTION); glPopMatrix(); glMatrixMode(GL_MODELVIEW);
}
void display() {
    if(nightScene) glClearColor(0.025f,0.045f,0.10f,1.0f);
    else glClearColor(0.43f,0.64f,0.82f,1.0f);
    glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
    if(!nightScene) drawSky();
    glClear(GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW); glLoadIdentity();
    float ya=cameraYaw*PI/180.0f, pi=cameraPitch*PI/180.0f;
    float cx=cameraDistance*std::cos(pi)*std::sin(ya);
    float cy=cameraDistance*std::sin(pi);
    float cz=cameraDistance*std::cos(pi)*std::cos(ya);
    gluLookAt(cx,targetY+cy,cz,0.0f,targetY,1.0f,0.0f,1.0f,0.0f);
    setupLighting();
    glEnable(GL_DEPTH_TEST); glEnable(GL_NORMALIZE);
    glEnable(GL_LIGHTING); glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK,GL_AMBIENT_AND_DIFFUSE);
    glDisable(GL_CULL_FACE);
    glPolygonMode(GL_FRONT_AND_BACK,wireframe?GL_LINE:GL_FILL);
    garden();
    lawnAccents();
    colourfulFlowerBeds();
    mainVilla();
    glPolygonMode(GL_FRONT_AND_BACK,GL_FILL);
    drawHud();
    glutSwapBuffers();
}
void reshape(int w,int h) {
    glViewport(0,0,w,h);
    glMatrixMode(GL_PROJECTION); glLoadIdentity();
    gluPerspective(45.0,static_cast<double>(w)/std::max(1,h),0.1,180.0);
    glMatrixMode(GL_MODELVIEW);
}
void mouse(int button,int state,int x,int y) {
    if(button==GLUT_LEFT_BUTTON) {
        orbiting=(state==GLUT_DOWN); mouseX=x; mouseY=y;
    }
    if(button==3 && state==GLUT_DOWN) cameraDistance=std::max(22.0f,cameraDistance-1.5f);
    if(button==4 && state==GLUT_DOWN) cameraDistance=std::min(72.0f,cameraDistance+1.5f);
    glutPostRedisplay();
}
void motion(int x,int y) {
    if(orbiting) {
        cameraYaw+=(x-mouseX)*0.42f;
        cameraPitch=std::clamp(cameraPitch+(mouseY-y)*0.32f,7.0f,62.0f);
        mouseX=x; mouseY=y; glutPostRedisplay();
    }
}
void keyboard(unsigned char key,int,int) {
    if(key==27 || key=='q' || key=='Q') std::exit(0);
    if(key=='d' || key=='D') nightScene=!nightScene;
    if(key=='v' || key=='V') wireframe=!wireframe;
    if(key=='r' || key=='R') {
        cameraYaw=36.0f; cameraPitch=22.0f; cameraDistance=42.0f; targetY=3.1f;
    }
    glutPostRedisplay();
}
}
int main(int argc,char**argv) {
    glutInit(&argc,argv);
    glutInitDisplayMode(GLUT_DOUBLE|GLUT_RGB|GLUT_DEPTH);
    glutInitWindowSize(1440,960);
    glutInitWindowPosition(60,35);
    glutCreateWindow("AURELIA | Luxury Villa Architectural Visualization");
    glEnable(GL_DEPTH_TEST);
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutMouseFunc(mouse);
    glutMotionFunc(motion);
    glutKeyboardFunc(keyboard);
    glutMainLoop();
    return 0;
}
