#include <GL/glut.h>
#include <cmath>
#include <cstdlib>
#include <algorithm>

namespace {
constexpr float PI = 3.1415926535f;
float yaw = 42.0f, pitch = 24.0f, distance = 27.0f;
int lastX = 0, lastY = 0;
bool dragging = false, nightMode = true, wire = false;
float targetY = 2.2f;

void material(float r,float g,float b,float shine=24.f) {
    GLfloat a[]={r,g,b,1.f}, s[]={shine/128.f,shine/128.f,shine/128.f,1.f};
    glMaterialfv(GL_FRONT_AND_BACK,GL_AMBIENT_AND_DIFFUSE,a);
    glMaterialfv(GL_FRONT_AND_BACK,GL_SPECULAR,s);
    glMaterialf(GL_FRONT_AND_BACK,GL_SHININESS,shine);
}
void box(float x,float y,float z,float w,float h,float d,float r,float g,float b) {
    glPushMatrix(); glTranslatef(x,y,z); glScalef(w,h,d);
    material(r,g,b,38);
    glutSolidCube(1); glPopMatrix();
}
void slab(float x,float y,float z,float w,float d,float h,float r,float g,float b) {
    box(x,y,z,w,h,d,r,g,b);
}
void cylinder(float x,float y,float z,float radius,float height,float r,float g,float b) {
    glPushMatrix(); glTranslatef(x,y,z); glRotatef(-90.f,1.f,0.f,0.f); material(r,g,b,18);
    GLUquadric* q=gluNewQuadric(); gluCylinder(q,radius,radius,height,18,2);
    gluDisk(q,0,radius,18,1); glTranslatef(0,0,height); gluDisk(q,0,radius,18,1);
    gluDeleteQuadric(q); glPopMatrix();
}
void sphere(float x,float y,float z,float s,float r,float g,float b) {
    glPushMatrix(); glTranslatef(x,y,z); glScalef(s,s,s); material(r,g,b,45); glutSolidSphere(1,18,14); glPopMatrix();
}
void tree(float x,float z,float scale=1.f) {
    glPushMatrix(); glTranslatef(x,0,z); glScalef(scale,scale,scale);
    cylinder(0,0,0,.17f,2.3f,.34f,.19f,.09f);
    sphere(0,2.55f,0,1.05f,.08f,.32f,.22f);
    sphere(-.48f,2.35f,.12f,.72f,.10f,.40f,.25f);
    sphere(.48f,2.28f,-.08f,.78f,.07f,.29f,.18f);
    sphere(.05f,3.05f,-.12f,.68f,.12f,.43f,.27f);
    glPopMatrix();
}
void palm(float x,float z) {
    cylinder(x,0,z,.13f,2.7f,.48f,.29f,.13f);
    for(int i=0;i<7;i++){
        float a=i*2*PI/7;
        glPushMatrix(); glTranslatef(x,2.65f,z); glRotatef(a*180/PI,0,1,0);
        glRotatef(-28,0,0,1); box(.0f,.0f,-.85f,.16f,.07f,1.8f,.12f,.39f,.24f); glPopMatrix();
    }
}
void glassPanel(float x,float y,float z,float w,float h,float d) {
    glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE); material(.18f,.45f,.58f,100);
    glColor4f(.22f,.55f,.68f,.38f);
    glPushMatrix(); glTranslatef(x,y,z); glScalef(w,h,d); glutSolidCube(1); glPopMatrix();
    glDepthMask(GL_TRUE); glDisable(GL_BLEND);
    material(.12f,.13f,.15f,70);
    box(x-w/2,y,z,.07f,h,.09f,.13f,.15f,.17f);
    box(x+w/2,y,z,.07f,h,.09f,.13f,.15f,.17f);
    box(x,y-h/2,z,w,.07f,.09f,.13f,.15f,.17f);
    box(x,y+h/2,z,w,.07f,.09f,.13f,.15f,.17f);
}
void villa() {
    // plinth and two offset architectural volumes
    box(0,.28f,0,12.8f,.55f,8.4f,.36f,.37f,.38f);
    box(-.35f,2.05f,0,8.2f,3.0f,6.0f,.78f,.76f,.69f);
    box(1.25f,4.45f,-.35f,7.2f,2.0f,5.8f,.84f,.83f,.77f);
    // flat roof fascia and cantilever
    box(1.25f,5.53f,-.35f,7.8f,.20f,6.35f,.16f,.18f,.20f);
    box(-.35f,3.65f,0,8.65f,.18f,6.35f,.18f,.20f,.22f);
    // front glazing and warm interior panels
    glassPanel(-.15f,2.15f,3.03f,4.1f,2.25f,.10f);
    glassPanel(2.35f,2.15f,3.03f,1.5f,2.25f,.10f);
    glassPanel(1.15f,4.48f,2.62f,5.5f,1.45f,.10f);
    // side glazing
    glassPanel(5.0f,2.25f,-.1f,5.2f,2.2f,.10f);
    // timber entrance portal
    box(-2.9f,1.55f,3.13f,.28f,2.8f,.32f,.30f,.17f,.09f);
    box(-1.65f,1.55f,3.13f,.28f,2.8f,.32f,.30f,.17f,.09f);
    box(-2.28f,2.92f,3.13f,1.55f,.22f,.32f,.30f,.17f,.09f);
    box(-2.28f,1.35f,3.10f,.88f,2.25f,.12f,.25f,.12f,.07f);
    // balcony and slim rails
    box(1.4f,3.55f,3.5f,4.0f,.12f,1.15f,.47f,.47f,.43f);
    for(int i=0;i<9;i++) box(-.48f+i*.47f,4.05f,4.0f,.035f,.82f,.035f,.72f,.74f,.73f);
    box(1.4f,4.48f,4.0f,4.1f,.07f,.07f,.72f,.74f,.73f);
    // carport canopy and columns
    box(-5.0f,2.75f,-1.0f,3.6f,.18f,5.0f,.16f,.18f,.20f);
    box(-6.45f,1.35f,1.0f,.18f,2.7f,.18f,.60f,.60f,.55f);
    box(-3.55f,1.35f,1.0f,.18f,2.7f,.18f,.60f,.60f,.55f);
    // interior furniture silhouettes behind glass
    box(-.1f,.95f,1.2f,2.2f,.55f,1.0f,.35f,.23f,.16f);
    box(1.0f,1.05f,-.9f,2.0f,.7f,1.1f,.70f,.68f,.60f);
    box(2.8f,1.15f,-1.4f,.12f,1.7f,.12f,.18f,.16f,.13f);
    // roof garden planter
    box(3.6f,5.75f,-2.2f,1.6f,.35f,1.1f,.30f,.25f,.18f);
    tree(3.6f,-2.2f,.48f);
}
void landscape() {
    // site lawn, driveway and stepping stones
    box(0,-.18f,0,42,.25f,34,.18f,.30f,.19f);
    box(-5.3f,-.02f,0,4.3f,.12f,11.5f,.38f,.39f,.38f);
    for(int i=0;i<7;i++) box(-2.7f,-.005f,4.0f-i*1.35f,1.05f,.10f,.88f,.69f,.66f,.58f);
    // infinity pool foreground
    box(5.2f,-.01f,7.2f,12.0f,.18f,5.2f,.30f,.32f,.31f);
    box(5.2f,.10f,7.2f,11.55f,.06f,4.75f,.05f,.31f,.43f);
    // pool coping
    box(5.2f,.18f,4.72f,12.2f,.16f,.22f,.72f,.70f,.62f);
    box(5.2f,.18f,9.68f,12.2f,.16f,.22f,.72f,.70f,.62f);
    // terrace and lounge
    box(5.0f,.03f,2.2f,8.0f,.14f,2.0f,.55f,.49f,.40f);
    box(5.0f,.42f,2.0f,2.4f,.65f,1.0f,.72f,.69f,.60f);
    box(5.0f,.78f,2.0f,2.4f,.12f,1.0f,.85f,.82f,.74f);
    // stepping path across lawn
    for(int i=0;i<8;i++) box(-8.0f+i*1.55f,.0f,7.0f,.95f,.12f,.8f,.64f,.62f,.55f);
    // planting beds and sculpted greenery
    for(int i=0;i<5;i++) {
        box(-10.0f+i*2.0f,.02f,4.5f,1.5f,.18f,1.1f,.20f,.23f,.17f);
        sphere(-10.0f+i*2.0f,.45f,4.5f,.42f,.13f,.37f,.22f);
    }
    tree(-10, -5,1.25f); tree(10,-5,1.15f); tree(-12,7,1.0f); tree(12,9,1.1f);
    palm(-8,1); palm(10,1); palm(8,11);
    // low boundary wall
    box(0,.55f,-12.5f,28,1.1f,.25f,.48f,.48f,.43f);
    // warm bollard lights
    for(int i=0;i<8;i++){
        float x=-8+i*2.3f;
        cylinder(x,.0f,5.3f,.10f,.65f,.12f,.13f,.14f);
        if(nightMode){ glDisable(GL_LIGHTING); glColor3f(1.f,.68f,.32f); glPushMatrix(); glTranslatef(x,.72f,5.3f); glutSolidSphere(.13,12,8); glPopMatrix(); glEnable(GL_LIGHTING); }
    }
}
void setupLights() {
    GLfloat ambientNight[]={.20f,.22f,.29f,1}, ambientDay[]={.46f,.48f,.52f,1};
    GLfloat diffuse[]={.92f,.86f,.72f,1}, pos[]={-10,16,12,1};
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT,nightMode?ambientNight:ambientDay);
    glEnable(GL_LIGHT0); glLightfv(GL_LIGHT0,GL_DIFFUSE,diffuse); glLightfv(GL_LIGHT0,GL_POSITION,pos);
    GLfloat fill[]={.28f,.38f,.55f,1}, p2[]={10,8,-8,1};
    glEnable(GL_LIGHT1); glLightfv(GL_LIGHT1,GL_DIFFUSE,fill); glLightfv(GL_LIGHT1,GL_POSITION,p2);
}
void display() {
    if(nightMode) glClearColor(.025f,.045f,.085f,1); else glClearColor(.48f,.68f,.82f,1);
    glClear(GL_COLOR_BUFFER_BIT|GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW); glLoadIdentity();
    float yr=yaw*PI/180.f, pr=pitch*PI/180.f;
    float cx=distance*std::cos(pr)*std::sin(yr), cy=distance*std::sin(pr), cz=distance*std::cos(pr)*std::cos(yr);
    gluLookAt(cx,targetY+cy,cz,0,targetY,0,0,1,0);
    setupLights();
    glEnable(GL_LIGHTING); glEnable(GL_COLOR_MATERIAL); glColorMaterial(GL_FRONT_AND_BACK,GL_AMBIENT_AND_DIFFUSE);
    glEnable(GL_DEPTH_TEST); glEnable(GL_NORMALIZE);
    glPolygonMode(GL_FRONT_AND_BACK,wire?GL_LINE:GL_FILL);
    landscape(); villa();
    glPolygonMode(GL_FRONT_AND_BACK,GL_FILL);
    // HUD
    glDisable(GL_LIGHTING); glMatrixMode(GL_PROJECTION); glPushMatrix(); glLoadIdentity(); gluOrtho2D(0,900,0,650);
    glMatrixMode(GL_MODELVIEW); glPushMatrix(); glLoadIdentity();
    glColor3f(.92f,.92f,.88f); glRasterPos2i(22,620);
    const char* title="AURELIA / PRIVATE RESIDENCE"; for(const char*p=title;*p;p++) glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18,*p);
    glRasterPos2i(22,594); const char* keys="DRAG orbit   WHEEL zoom   D day/night   V wireframe   R reset   ESC quit";
    for(const char*p=keys;*p;p++) glutBitmapCharacter(GLUT_BITMAP_8_BY_13,*p);
    glPopMatrix(); glMatrixMode(GL_PROJECTION); glPopMatrix(); glMatrixMode(GL_MODELVIEW);
    glutSwapBuffers();
}
void reshape(int w,int h){ glViewport(0,0,w,h); glMatrixMode(GL_PROJECTION); glLoadIdentity(); gluPerspective(48.0,(double)w/std::max(1,h),.1,150); glMatrixMode(GL_MODELVIEW); }
void mouse(int b,int s,int x,int y){
    if(b==GLUT_LEFT_BUTTON){ dragging=(s==GLUT_DOWN); lastX=x; lastY=y; }
    if(b==3 && s==GLUT_DOWN) distance=std::max(12.f,distance-1.f);
    if(b==4 && s==GLUT_DOWN) distance=std::min(55.f,distance+1.f);
    glutPostRedisplay();
}
void motion(int x,int y){ if(dragging){ yaw+=(x-lastX)*.45f; pitch=std::clamp(pitch+(lastY-y)*.35f,8.f,68.f); lastX=x; lastY=y; glutPostRedisplay(); } }
void key(unsigned char k,int,int){
    if(k==27) std::exit(0);
    if(k=='d'||k=='D') nightMode=!nightMode;
    if(k=='v'||k=='V') wire=!wire;
    if(k=='r'||k=='R'){ yaw=42; pitch=24; distance=27; targetY=2.2f; }
    glutPostRedisplay();
}
}
int main(int argc,char**argv){
    glutInit(&argc,argv); glutInitDisplayMode(GLUT_DOUBLE|GLUT_RGB|GLUT_DEPTH);
    glutInitWindowSize(1280,850); glutInitWindowPosition(80,50);
    glutCreateWindow("AURELIA | Luxury Villa Visualization");
    glEnable(GL_DEPTH_TEST); glEnable(GL_CULL_FACE); glCullFace(GL_BACK);
    glutDisplayFunc(display); glutReshapeFunc(reshape); glutMouseFunc(mouse); glutMotionFunc(motion); glutKeyboardFunc(key);
    glutMainLoop(); return 0;
}
