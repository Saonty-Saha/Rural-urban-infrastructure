#include <iostream>
#include <windows.h>
#include <GL/glut.h>
#include <cmath>

#define pi 3.142857
using namespace std;

void displayProject1();
void displayProject2();
void displayProject3();
void displayProject4();

bool animationTimerStarted = false;

void keyboardProject1(unsigned char key, int x, int y);
void keyboardProject2(unsigned char key, int x, int y);
void keyboardProject3(unsigned char key, int x, int y);
void keyboardProject4(unsigned char key, int x, int y);

void mouse1(int button, int state, int x, int y);
void mouse2(int button, int state, int x, int y);
void mouse3(int button, int state, int x, int y);
void mouse4(int button, int state, int x, int y);


int currentProjectIndex = 0;

/// Function arrays for display and keyboard events
void (*displayFunctions[4])() = {displayProject1, displayProject2, displayProject3, displayProject4};
void (*keyboardFunctions[4])(unsigned char, int, int) = {keyboardProject1, keyboardProject2, keyboardProject3, keyboardProject4};
void (*mouseFunctions[4])(int button, int state, int x, int y) = {mouse1, mouse2, mouse3, mouse4};


void display()
{
    glClear(GL_COLOR_BUFFER_BIT);
    // Call the current project's display function
    displayFunctions[currentProjectIndex]();
    glFlush();
}

void keyboard(unsigned char key, int x, int y)
{
    // Call the current project's keyboard function
    keyboardFunctions[currentProjectIndex](key, x, y);
}

void mouse(int button, int state, int x, int y)
{
    // Call the current project's keyboard function
    mouseFunctions[currentProjectIndex](button, state, x, y);
}

void specialKeyboard(int key, int x, int y)
{
    switch (key)
    {
    case GLUT_KEY_RIGHT:
        currentProjectIndex = (currentProjectIndex + 1) % 4;
        cout << "Switched to Project " << currentProjectIndex + 1 << endl;
        animationTimerStarted = false; // Reset the flag when switching projects
        break;
    case GLUT_KEY_LEFT:
        currentProjectIndex = (currentProjectIndex - 1 + 4) % 4;
        cout << "Switched to Project " << currentProjectIndex + 1 << endl;
        animationTimerStarted = false; // Reset the flag when switching projects
        break;
    default:
        break;
    }

    glutPostRedisplay();
}

void init()
{
    glClearColor(0.0, 0.0, 0.0, 0.0);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-250, 250, -250, 250);
}
///ssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssss
float sunY = 210.5046396476229;
float moonY = -210.5046396476229;
float stary=-190.4427789671608;
float cloudXOffset = -500.0;
bool isDay = true;
bool cloudMovingRight = true;
float boatXOffset = -350.0; // Start boat from left

bool boatMovingRight = true;
bool animateSunMoon = false;
bool sunToDown = false; // Controls the sun's movement direction
bool moonToUp = false;  // Controls the moon's movement direction

void circle(GLfloat rx, GLfloat ry, GLfloat cx, GLfloat cy)
{
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(cx, cy);
    for (int i = 0; i <= 360; i++)
    {
        float angle = pi * i / 180;
        float x = rx * cosf(angle);
        float y = ry * sinf(angle);
        glVertex2f(x + cx, y + cy);
    }
    glEnd();
}

void drawClouds()
{
    glColor3ub(252, 254, 255); // Cloud color
    // Cloud 1
    circle(10, 12, 103.8880653126544 + cloudXOffset, 188.5046396476229);
    circle(8, 12, 93.8880653126544 + cloudXOffset, 180.5046396476229);
    circle(8, 12, 113.8880653126544 + cloudXOffset, 180.5046396476229);
    circle(8, 12, 103.8880653126544 + cloudXOffset, 178.5046396476229);

    // Cloud 2
    circle(10, 12, -83.8880653126544 + cloudXOffset, 188.5046396476229);
    circle(8, 12, -73.8880653126544 + cloudXOffset, 180.5046396476229);
    circle(8, 12, -93.8880653126544 + cloudXOffset, 180.5046396476229);
    circle(8, 12, -83.8880653126544 + cloudXOffset, 178.5046396476229);

    glColor3ub(252,254,255);        ///....Megh.......3 covering sun....///
    circle(10,12,203.8880653126544 + cloudXOffset, 158.5046396476229);
    circle(8,12,193.8880653126544 + cloudXOffset, 150.5046396476229);
    circle(8,12,213.8880653126544 + cloudXOffset, 150.5046396476229);
    circle(8,12,203.8880653126544 + cloudXOffset, 148.5046396476229);


     glColor3ub(252,254,255);        ///....Megh.......4 covering sun....///
    circle(10,12,-203.8880653126544 + cloudXOffset, 158.5046396476229);
    circle(8,12,-193.8880653126544 + cloudXOffset, 150.5046396476229);
    circle(8,12,-213.8880653126544 + cloudXOffset, 150.5046396476229);
    circle(8,12,-203.8880653126544 + cloudXOffset, 148.5046396476229);
}

void drawBoat()
{
    glPushMatrix();
    glTranslatef(boatXOffset, 0.0, 0.0);

    glBegin(GL_POLYGON); //black
    glColor3ub(0, 0, 0);
    glVertex2f(155.1961108004432, 41.197907576147);
    glVertex2f(145.9325723585098, 43.8446328452708);
    glVertex2f(137.9923965511384, 47.3735998707692);
    glVertex2f(130.53556350681, 52.6216344414023);
    glVertex2f(137.9412537317229, 50.7702118851741);
    glVertex2f(149.0497890690922, 48.6873615094173);
    glVertex2f(162.0097469626897, 47.0673667727177);
    glVertex2f(170.4883012442697, 47.5206401634983);
    glVertex2f(176.3582717734584, 47.0673667727177);
    glVertex2f(189.3182296670559, 48.2245058703603);
    glVertex2f(207.6010274098096, 52.3902066218738);
    glVertex2f(199.1611583264444, 47.079519285311);
    glVertex2f(192.2502645681766, 43.4035119670835);
    glVertex2f(186.4513530638954, 41.197907576147);
    glEnd();

    glBegin(GL_POLYGON); //brown
    glColor3ub(200, 100, 0);
    glVertex2f(162.0097469626897, 47.0673667727177);
    glVertex2f(155.4916464854512, 48.0989719202437);
    glVertex2f(155.6613770876265, 54.5487348029038);
    glVertex2f(156.5313122640887, 60.31314563093);
    glVertex2f(160.6366016314199, 66.194757340094);
    glVertex2f(164.3126089496475, 66.3417976328231);
    glVertex2f(167.2534148042295, 64.4302738273448);
    glVertex2f(169.239825261648, 59.131461061636);
    glVertex2f(170.1942206588115, 53.6963324581205);
    glVertex2f(170.4883012442697, 47.5206401634983);
    glEnd();

    glBegin(GL_POLYGON); //yallow
    glColor3ub(200, 250, 0);
    glVertex2f(192.9854660318221, 58.1075412399935);
    glVertex2f(196.2203524718623, 49.2851236762475);
    glVertex2f(189.3182296670559, 48.2245058703603);
    glVertex2f(176.3582717734584, 47.0673667727177);
    glVertex2f(170.4883012442697, 47.5206401634983);
    glVertex2f(170.1942206588115, 53.6963324581205);
    glVertex2f(169.239825261648, 59.131461061636);
    glVertex2f(167.2534148042295, 64.4302738273448);
    glVertex2f(164.3126089496475, 66.3417976328231);
    glVertex2f(171.8116638788316, 67.5181199746559);
    glVertex2f(186.6627334444708, 65.7536364619067);
    glEnd();

    glBegin(GL_POLYGON); //red
    glColor3ub(200, 00, 0);
    glVertex2f(192.0745882034645, 115.0147326051521);
    glVertex2f(179.0594985439346, 115.0147326051521);
    glVertex2f(162.1750579045444, 114.6629734251648);
    glVertex2f(167.0996864243665, 110.9695020352982);
    glVertex2f(173.4313516641379, 103.0549204855842);
    glVertex2f(176.4213046940299, 92.3262654959718);
    glVertex2f(173.9589904341188, 78.7835370664611);
    glVertex2f(166.5611694252663, 67.2081140488258);
    glVertex2f(177.6524618239854, 72.4518718266898);
    glVertex2f(184.335886243744, 71.2207146967343);
    glVertex2f(186.6627334444708, 65.7536364619067);
    glVertex2f(193.1298657434264, 70.5171963367597);
    glVertex2f(199.1097718032104, 77.5523799365056);
    glVertex2f(203.8585207330389, 88.6327941061052);
    glVertex2f(206.4967145829436, 101.1202449956541);
    glVertex2f(205.0896778629944, 109.0348265453681);
    glVertex2f(202.0997248331024, 114.4870938351712);
    glEnd();

    glBegin(GL_LINES);//bash
    glLineWidth(2);
	glColor3ub(0, 0, 0);
    glVertex2i(162.0935178918585, 120.9705988920893);
    glVertex2i(162.0097469626897, 47.0673667727177);
    glEnd();

    glBegin(GL_LINES);//bash
    glLineWidth(2);
	glColor3ub(0, 0, 0);
    glVertex2i(153.2179202365016, 114.6740568534883);
    glVertex2i(211.6081670809162, 114.9832552132285);
    glEnd();
///''''''''''''''''''''''''''''''''''''''''''''''''
int x=300;

    glBegin(GL_POLYGON); //black
    glColor3ub(0, 0, 0);
    glVertex2f(155.1961108004432-x, 41.197907576147);
    glVertex2f(145.9325723585098-x, 43.8446328452708);
    glVertex2f(137.9923965511384-x, 47.3735998707692);
    glVertex2f(130.53556350681-x, 52.6216344414023);
    glVertex2f(137.9412537317229-x, 50.7702118851741);
    glVertex2f(149.0497890690922-x, 48.6873615094173);
    glVertex2f(162.0097469626897-x, 47.0673667727177);
    glVertex2f(170.4883012442697-x, 47.5206401634983);
    glVertex2f(176.3582717734584-x, 47.0673667727177);
    glVertex2f(189.3182296670559-x, 48.2245058703603);
    glVertex2f(207.6010274098096-x, 52.3902066218738);
    glVertex2f(199.1611583264444-x, 47.079519285311);
    glVertex2f(192.2502645681766-x, 43.4035119670835);
    glVertex2f(186.4513530638954-x, 41.197907576147);
    glEnd();

    glBegin(GL_POLYGON); //brown
    glColor3ub(200, 100, 0);
    glVertex2f(162.0097469626897-x, 47.0673667727177);
    glVertex2f(155.4916464854512-x, 48.0989719202437);
    glVertex2f(155.6613770876265-x, 54.5487348029038);
    glVertex2f(156.5313122640887-x, 60.31314563093);
    glVertex2f(160.6366016314199-x, 66.194757340094);
    glVertex2f(164.3126089496475-x, 66.3417976328231);
    glVertex2f(167.2534148042295-x, 64.4302738273448);
    glVertex2f(169.239825261648-x, 59.131461061636);
    glVertex2f(170.1942206588115-x, 53.6963324581205);
    glVertex2f(170.4883012442697-x, 47.5206401634983);
    glEnd();

    glBegin(GL_POLYGON); //yallow
    glColor3ub(200, 250, 0);
    glVertex2f(192.9854660318221-x, 58.1075412399935);
    glVertex2f(196.2203524718623-x, 49.2851236762475);
    glVertex2f(189.3182296670559-x, 48.2245058703603);
    glVertex2f(176.3582717734584-x, 47.0673667727177);
    glVertex2f(170.4883012442697-x, 47.5206401634983);
    glVertex2f(170.1942206588115-x, 53.6963324581205);
    glVertex2f(169.239825261648-x, 59.131461061636);
    glVertex2f(167.2534148042295-x, 64.4302738273448);
    glVertex2f(164.3126089496475-x, 66.3417976328231);
    glVertex2f(171.8116638788316-x, 67.5181199746559);
    glVertex2f(186.6627334444708-x, 65.7536364619067);
    glEnd();

    glBegin(GL_POLYGON); //red
    glColor3ub(200, 00, 0);
    glVertex2f(192.0745882034645-x, 115.0147326051521);
    glVertex2f(179.0594985439346-x, 115.0147326051521);
    glVertex2f(162.1750579045444-x, 114.6629734251648);
    glVertex2f(167.0996864243665-x, 110.9695020352982);
    glVertex2f(173.4313516641379-x, 103.0549204855842);
    glVertex2f(176.4213046940299-x, 92.3262654959718);
    glVertex2f(173.9589904341188-x, 78.7835370664611);
    glVertex2f(166.5611694252663-x, 67.2081140488258);
    glVertex2f(177.6524618239854-x, 72.4518718266898);
    glVertex2f(184.335886243744-x, 71.2207146967343);
    glVertex2f(186.6627334444708-x, 65.7536364619067);
    glVertex2f(193.1298657434264-x, 70.5171963367597);
    glVertex2f(199.1097718032104-x, 77.5523799365056);
    glVertex2f(203.8585207330389-x, 88.6327941061052);
    glVertex2f(206.4967145829436-x, 101.1202449956541);
    glVertex2f(205.0896778629944-x, 109.0348265453681);
    glVertex2f(202.0997248331024-x, 114.4870938351712);
    glEnd();

    glBegin(GL_LINES);//bash
    glLineWidth(2);
	glColor3ub(0, 0, 0);
    glVertex2i(162.0935178918585-x, 120.9705988920893);
    glVertex2i(162.0097469626897-x, 47.0673667727177);
    glEnd();

    glBegin(GL_LINES);//bash
    glLineWidth(2);
	glColor3ub(0, 0, 0);
    glVertex2i(153.2179202365016-x, 114.6740568534883);
    glVertex2i(211.6081670809162-x, 114.9832552132285);
    glEnd();


    glPopMatrix();
}

void updateAnimation(int value)
{
    // Update sun and moon positions only if animateSunMoon is true
    if (animateSunMoon) {
        if (sunToDown && sunY > -210) {
            sunY -= 6.0f;
        } else if (!sunToDown && sunY < 210) {
            sunY += 6.0f;
        }

        if (moonToUp && moonY < 210) {
            moonY += 6.0f;
            stary += 6.0;
        } else if (!moonToUp && moonY > -210) {
            moonY -= 6.0f;
            stary -=6.0f;
        }

        // Stop animation when sun and moon reach their positions
        if ((sunToDown && sunY <= -210) || (!sunToDown && sunY >= 210)) {
            animateSunMoon = false;
        }
        if ((moonToUp && moonY >= 210) || (!moonToUp && moonY <= -210)) {
            animateSunMoon = false;
        }
    }

    // Cloud animation
    if (cloudMovingRight) {
        cloudXOffset += 1.0f;
        if (cloudXOffset > 500) cloudXOffset = -500;
    } else {
        cloudXOffset -= 1.0f;
        if (cloudXOffset < -500) cloudXOffset = 500;
    }

    // Boat animation
    if (boatMovingRight) {
        boatXOffset += 1.5f;
        if (boatXOffset > 500) boatXOffset = -500;
    } else {
        boatXOffset -= 1.5f;
        if (boatXOffset < -500) boatXOffset = 500;
    }

    glutPostRedisplay();
    glutTimerFunc(50, updateAnimation, 0); // Schedule the next update at a fixed interval
}
///                                    Project 1 Display
void displayProject1()
{
    if (!animationTimerStarted) {
        animationTimerStarted = true;
        glutTimerFunc(40, updateAnimation, 0); // Start the animation timer
    }
    glClear(GL_COLOR_BUFFER_BIT);

    /// //////////////////////////////////////////////////Sky color based on day/night
    if (isDay) {
        glBegin(GL_QUADS); // Light blue sky
        glColor3ub(102, 204, 255);
        glVertex2f(250, 250);
        glVertex2f(-250, 250);
        glColor3ub(255, 255, 147);
        glVertex2f(-250, 74);
        glVertex2f(250, 74);
        glEnd();
    } else {
        glBegin(GL_QUADS); // Dark night sky
        glColor3ub(0, 0, 64);
        glVertex2f(250, 250);
        glVertex2f(-250, 250);
        glColor3ub(32, 32, 64);
        glVertex2f(-250, 74);
        glVertex2f(250, 74);
        glEnd();
    }

    // Draw the sun or moon based on the current state
    glColor3ub(253, 183, 77); // Sun color
    circle(14, 22, 103.8880653126544, sunY);

    glColor3ub(255, 255, 170); // Moon color
    circle(14, 22, -10.8880653126544, moonY);

///./////////////////////////////////////////////////////star
    glColor3ub(255, 255, 255);

    circle(0.5,1,-100.0976597031076, stary);
    circle(0.5,1,0.0976597031076, stary);
    circle(0.5,1,-200.0976597031076, stary);
    circle(0.5,1,110.0976597031076, stary);

    circle(0.5,1,240.0976597031076, stary-10);
    circle(0.5,1,190.0976597031076, stary-30);
    circle(0.5,1,-70.0976597031076, stary-30);
    circle(0.5,1,-240.0976597031076, stary-30);
    circle(0.5,1,70.0976597031076, stary-30);


    circle(0.5,1,230.0976597031076, stary-60);
    circle(0.5,1,150.0976597031076, stary-60);
    circle(0.5,1,-20.0976597031076, stary-60);
    circle(0.5,1,30.0976597031076, stary-60);
    circle(0.5,1,100.0976597031076, stary-60);

    circle(0.5,1,-220.0976597031076, stary-60);
    circle(0.5,1,-90.0976597031076, stary-60);
    circle(0.5,1,-180.0976597031076, stary-40);


    // Draw clouds
    drawClouds();

    /// //////////////////////////////////////////////////////////////River divider

    glBegin(GL_LINES);
    glLineWidth(5);
    if (isDay) glColor3ub(12, 165, 25); // Green during the day
    else glColor3ub(50, 50, 50); // Dark color at night
    glVertex2i(-250, 74);
    glVertex2i(250, 74);
    glEnd();

    glBegin(GL_QUADS); /// //////////////////////////////////////////////// River
    if (isDay) {
        glColor3ub(255, 255, 147);
    } else {
        glColor3ub(10, 10, 50);
    }
    glVertex2f(-250, 74);
    glVertex2f(250, 74);
    glVertex2f(250, 21);
    glVertex2f(-250, 21);
    glEnd();

    drawBoat();///.////////////////////////////////////////////////////////
///. /////////////////////////////////////////////////////////////////paddy
    if (isDay)
    {
    glBegin(GL_QUADS);
    glColor3ub(254, 255, 0);
    glVertex2f(250,21);
    glVertex2f(-250,21);
    glVertex2f(-250,-250);
    glVertex2f(250,-250);
    glEnd();
    } else {
        glBegin(GL_QUADS);//paddy
    glColor3ub(255, 201, 5);
    glVertex2f(250,21);
    glVertex2f(-250,21);
    glVertex2f(-250,-250);
    glVertex2f(250,-250);
    glEnd();
    }
    for(int i=0;i<300;i=i+2)
{
    glBegin(GL_LINES);//paddy green bar
    glLineWidth(2);
	glColor3ub(61, 183, 27);
    glVertex2i(-11.5895734852519+i, -157.370252690849);
    glVertex2i(-11.5895734852519+i, -193.9325816119607);
    glEnd();
}

    glBegin(GL_LINES);//paddy Bottom bar
    glLineWidth(20);
	glColor3ub(61, 183, 27);
    glVertex2i(-11.5895734852519, -193.9325816119607);
    glVertex2i(250,-193.9325816119607);
    glEnd();

    glBegin(GL_POLYGON);// paddy field
    glColor3ub(253, 150, 0);
    glVertex2f(250, -193.9325816119607);
    glVertex2f(-11.5895734852519, -193.9325816119607);
    glVertex2f(-67.1997061874855, -247.0819726937143);
    glVertex2f(250,-250);
    glEnd();
///.////////////////////////////////////////////////////// road
    if (isDay) {
    glBegin(GL_POLYGON);
    glColor3ub(253, 190, 0);
    glVertex2f(-250.3491038408119, 13.4319913420326);
    glVertex2f(-68.9983358498525, 6.1338874516477);
    glVertex2f(-40.3217316570923, 4.7736004765126);
    glVertex2f(0,0);
    glVertex2f(20.3795377712307, -6.8605170404854);
    glVertex2f(39.2659006047025, -15.8593681532463);
    glVertex2f(49.3738209207183, -23.1244358862036);
    glVertex2f(59.4817412367341, -36.7069538217324);
    glVertex2f(66.1150639441194, -50.2894717572612);
    glVertex2f(69.9055340626254, -67.0307147940758);
    glVertex2f(67.0626814737459, -81.2449777498618);
    glVertex2f(57.2706336676056, -101.7766909082193);
    glVertex2f(44.9516057824614, -115.9909538640053);
    glVertex2f(26.3151276998073, -132.4163243906913);
    glVertex2f(-11.5895734852519, -157.370252690849);
    glVertex2f(-11.5895734852519, -193.9325816119607);
    glVertex2f(-67.1997061874855, -247.0819726937143);
    glVertex2f(-250,-250);
    glEnd();

    } else {
        glBegin(GL_POLYGON);
    glColor3ub(213, 150, 0);
    glVertex2f(-250.3491038408119, 13.4319913420326);
    glVertex2f(-68.9983358498525, 6.1338874516477);
    glVertex2f(-40.3217316570923, 4.7736004765126);
    glVertex2f(0,0);
    glVertex2f(20.3795377712307, -6.8605170404854);
    glVertex2f(39.2659006047025, -15.8593681532463);
    glVertex2f(49.3738209207183, -23.1244358862036);
    glVertex2f(59.4817412367341, -36.7069538217324);
    glVertex2f(66.1150639441194, -50.2894717572612);
    glVertex2f(69.9055340626254, -67.0307147940758);
    glVertex2f(67.0626814737459, -81.2449777498618);
    glVertex2f(57.2706336676056, -101.7766909082193);
    glVertex2f(44.9516057824614, -115.9909538640053);
    glVertex2f(26.3151276998073, -132.4163243906913);
    glVertex2f(-11.5895734852519, -157.370252690849);
    glVertex2f(-11.5895734852519, -193.9325816119607);
    glVertex2f(-67.1997061874855, -247.0819726937143);
    glVertex2f(-250,-250);
    glEnd();

    }


    if (isDay) {
            glBegin(GL_POLYGON);// green
    glColor3ub(61, 183, 27);
    glVertex2f(-250.7002759135525, -0.0989701516833);
    glVertex2f(-77.5412747595938, -6.3757931712526);
    glVertex2f(-61.2479753392076, -9.4659016844914);
    glVertex2f(-39.8981347193912, -13.1178481092281);
    glVertex2f(-20.5080227399473, -21.4163133302019);
    glVertex2f(-1.0190348640843, -35.7784846066717);
    glVertex2f(4.4909503382531, -46.8804166534458);
    glVertex2f(1.811650507983, -59.95539983564);
    glVertex2f(-4.4853713569561, -69.7663331183476);
    glVertex2f(-15.6108186140549, -79.7565306633387);
    glVertex2f(-30.0284900594787, -92.0172276503732);
    glVertex2f(-250.9072918502013, -221.8089534458373);
    glEnd();

    } else {
        glBegin(GL_POLYGON);// green
    glColor3ub(51, 143, 27);
    glVertex2f(-250.7002759135525, -0.0989701516833);
    glVertex2f(-77.5412747595938, -6.3757931712526);
    glVertex2f(-61.2479753392076, -9.4659016844914);
    glVertex2f(-39.8981347193912, -13.1178481092281);
    glVertex2f(-20.5080227399473, -21.4163133302019);
    glVertex2f(-1.0190348640843, -35.7784846066717);
    glVertex2f(4.4909503382531, -46.8804166534458);
    glVertex2f(1.811650507983, -59.95539983564);
    glVertex2f(-4.4853713569561, -69.7663331183476);
    glVertex2f(-15.6108186140549, -79.7565306633387);
    glVertex2f(-30.0284900594787, -92.0172276503732);
    glVertex2f(-250.9072918502013, -221.8089534458373);
    glEnd();

    }
    ///.//////////////////////////////////////////////////tree

    if (isDay) {
           // glColor3ub(12, 165, 25);
    glColor3ub(56, 183, 27);
    circle(20,30,-140.0976597031076, 175.4427789671608);

    circle(20,30,-170.0976597031076, 145.4427789671608);
    circle(20,30,-150.0976597031076, 145.4427789671608);
    circle(20,30,-130.0976597031076, 145.4427789671608);
    circle(20,30,-110.0976597031076, 145.4427789671608);

    circle(20,30,-185.0976597031076, 115.4427789671608);
    circle(20,30,-165.0976597031076, 115.4427789671608);
    circle(20,30,-145.0976597031076, 115.4427789671608);
    circle(20,30,-125.0976597031076, 115.4427789671608);
    circle(20,30,-105.0976597031076, 115.4427789671608);
    circle(20,30,-85.0976597031076, 115.4427789671608);

    circle(20,30,-208.1139927587826, 88.6741914954961);
    circle(20,30,-188.0976597031076, 88.4427789671608);
    circle(20,30,-168.0976597031076, 88.4427789671608);
    circle(20,30,-148.0976597031076, 88.4427789671608);
    circle(20,30,-128.0976597031076, 88.4427789671608);
    circle(20,30,-108.0976597031076, 88.4427789671608);
    circle(20,30,-88.0976597031076, 88.4427789671608);
    circle(20,30,-68.0976597031076, 88.4427789671608);

    circle(20,30,-168.0976597031076, 75.4427789671608);
    circle(20,30,-148.0976597031076, 72.4427789671608);
    circle(20,30,-128.0976597031076, 72.4427789671608);
    circle(20,30,-108.0976597031076, 75.4427789671608);

    } else {
        glColor3ub(12, 165, 25);
    //glColor3ub(56, 183, 27);
    circle(20,30,-140.0976597031076, 175.4427789671608);

    circle(20,30,-170.0976597031076, 145.4427789671608);
    circle(20,30,-150.0976597031076, 145.4427789671608);
    circle(20,30,-130.0976597031076, 145.4427789671608);
    circle(20,30,-110.0976597031076, 145.4427789671608);

    circle(20,30,-185.0976597031076, 115.4427789671608);
    circle(20,30,-165.0976597031076, 115.4427789671608);
    circle(20,30,-145.0976597031076, 115.4427789671608);
    circle(20,30,-125.0976597031076, 115.4427789671608);
    circle(20,30,-105.0976597031076, 115.4427789671608);
    circle(20,30,-85.0976597031076, 115.4427789671608);

    circle(20,30,-208.1139927587826, 88.6741914954961);
    circle(20,30,-188.0976597031076, 88.4427789671608);
    circle(20,30,-168.0976597031076, 88.4427789671608);
    circle(20,30,-148.0976597031076, 88.4427789671608);
    circle(20,30,-128.0976597031076, 88.4427789671608);
    circle(20,30,-108.0976597031076, 88.4427789671608);
    circle(20,30,-88.0976597031076, 88.4427789671608);
    circle(20,30,-68.0976597031076, 88.4427789671608);

    circle(20,30,-168.0976597031076, 75.4427789671608);
    circle(20,30,-148.0976597031076, 72.4427789671608);
    circle(20,30,-128.0976597031076, 72.4427789671608);
    circle(20,30,-108.0976597031076, 75.4427789671608);

    }
    glBegin(GL_POLYGON);  ///.///////////////////////////////////////////wood
    glColor3ub(75, 35, 5);
    glVertex2f(-139.9416628121361, 36.4616979461758);
     glVertex2f(-146.155088307794, 20.7031627900343);
     glVertex2f(-149.7848423451703, 33.8261197049092);
     glVertex2f(-150.6224778922571, 47.5075003182895);
     glVertex2f(-153.6938082315756, 51.974889906332);
     glVertex2f(-160, 60);
    glVertex2f(-156.3195688003585, 62.5549347605229);
    glVertex2f(-144.4711092359901, 50.3070889088906);
    glEnd();

    glBegin(GL_POLYGON);  ///wood......   ///
    glColor3ub(75, 35, 5);
    glVertex2f(-128.2586521593142, 45.5746202605874);
    glVertex2f(-121.2294536761832, 57.4363927103748);
    glVertex2f(-125.3298194580096, 58.6079257918353);
    glVertex2f(-133.1551647082224, 46.4463548904413);
    glVertex2f(-142.3170491255761, 32.6877563645221);
   // glVertex2f(-145.3170491255761, 21.6877563645221);
    glVertex2f(-132.3590179411406, 35.3237057978082);
    glEnd();

    glBegin(GL_TRIANGLE_FAN);  ///wood.......  ///
    glColor3ub(75, 35, 5);
    glVertex2f(-132.3590179411406, 35.3237057978082);
    glVertex2f(-149.7848423451703, 33.8261197049092);
    glVertex2f(-147.0789955259458, 8.556592852242);
    glVertex2f(-137.0789955259458, 8.556592852242);
    glEnd();

    ///.////////////////////////////////////////////////////paddy near house
if (isDay) {
        glColor3ub(253, 240, 0);
    circle(4,8,-222.0436041982992, 39.7198143968999);
    glBegin(GL_POLYGON);
    glColor3ub(253, 240, 0);
    glVertex2f(-242.8685192116651, -35.2660438664104);
    glVertex2f(-242.6906193964223, -12.4948674970818);
    glVertex2f(-241.9790201354509, 0.1360193952801);
    glVertex2f(-240.3805965219875, 10.1832966222697);
    glVertex2f(-236.8252749408528, 19.7553162714554);
    glVertex2f(-233.5434396351901, 27.959904542186);
    glVertex2f(-228.6206866766959, 33.9766026073885);
    glVertex2f(-222.0436041982992, 39.7198143968999);
    glVertex2f(-215.2940478490246, 35.7159824723559);
    glVertex2f(-211.3802519136821, 31.0905872723361);
    glVertex2f(-208.3559550545538, 26.820991703087);
    glVertex2f(-205.3316581954255, 21.4839972415256);
    glVertex2f(-205.3316581954255,  -35.2660438664104);
    glEnd();

    } else {
    glColor3ub(253, 190, 0);
    circle(4,8,-222.0436041982992, 39.7198143968999);
    glBegin(GL_POLYGON);
    glColor3ub(253, 190, 0);
    glVertex2f(-242.8685192116651, -35.2660438664104);
    glVertex2f(-242.6906193964223, -12.4948674970818);
    glVertex2f(-241.9790201354509, 0.1360193952801);
    glVertex2f(-240.3805965219875, 10.1832966222697);
    glVertex2f(-236.8252749408528, 19.7553162714554);
    glVertex2f(-233.5434396351901, 27.959904542186);
    glVertex2f(-228.6206866766959, 33.9766026073885);
    glVertex2f(-222.0436041982992, 39.7198143968999);
    glVertex2f(-215.2940478490246, 35.7159824723559);
    glVertex2f(-211.3802519136821, 31.0905872723361);
    glVertex2f(-208.3559550545538, 26.820991703087);
    glVertex2f(-205.3316581954255, 21.4839972415256);
    glVertex2f(-205.3316581954255,  -35.2660438664104);
    glEnd();
    }
///.//////////////////////////////////////////////////////////back house
if (isDay) {
    glBegin(GL_QUADS);
    glColor3ub(43, 154, 255);
    glVertex2f(-80.3052690245498, 8.5942451700412);  ///wall
    glVertex2f(-137.2157900701316, 8.5942451700412);
    glVertex2f(-137.2157900701316,-15.7555300231999);
    glVertex2f(-80.3052690245498, -15.7555300231999);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(3, 79, 148);
    glVertex2f(-96.5782340613995, 34.5250006087491);  ///roof
    glVertex2f(-123.4447573651904, 34.31510589527);
    glVertex2f(-147.0789955259458, 8.556592852242);
    glVertex2f(-71.1809737507847, 8.7079508508273);
    glEnd();

    } else {
        glBegin(GL_QUADS);
    glColor3ub(23, 94, 195);
    glVertex2f(-80.3052690245498, 8.5942451700412);  ///wall
    glVertex2f(-137.2157900701316, 8.5942451700412);
    glVertex2f(-137.2157900701316,-15.7555300231999);
    glVertex2f(-80.3052690245498, -15.7555300231999);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(3, 40, 110);
    glVertex2f(-96.5782340613995, 34.5250006087491);  ///roof
    glVertex2f(-123.4447573651904, 34.31510589527);
    glVertex2f(-147.0789955259458, 8.556592852242);
    glVertex2f(-71.1809737507847, 8.7079508508273);
    glEnd();
    }

    glBegin(GL_QUADS);
    glColor3ub(3, 79, 148);
    glVertex2f(-102.6730857539078, -0.4661362972113);  ///door
    glVertex2f(-116.5467948645223, -0.4661362972113);
    glVertex2f(-116.4158903296444, -18.0613021182221);
    glVertex2f(-102.6730857539078, -18.0613021182221);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(253, 190, 0);
    glVertex2f(-79.7389951833002, -15.7555300231999);  ///border
    glVertex2f(-77.0037158832956, -17.6900356399178);
    glVertex2f(-77.0037158832956, -22.978813268775);
    glVertex2f(-137.2157900701316, -22.978813268775);
    glVertex2f(-137.2157900701316, -15.7555300231999);
    glEnd();
    ///.///////////////////////////////////////////////////////////Front house
if (isDay) {
    glBegin(GL_QUADS);
    glColor3ub(43, 154, 255);
    glVertex2f(-196.5244400339405, 32.7469422542019); ///front house small roof
    glVertex2f(-191.5503040183654, 25.9402298063824);
    glVertex2f(-216.1591874638419, -13.0674684522758);
    glVertex2f(-226.3692561273906, -13.3292650848842);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(3, 79, 148);
    glVertex2f(-215.3737975666458, -32.7022158979091);  ///left wall
    glVertex2f(-216.1591874638419, -13.0674684522758);
    glVertex2f(-191.5503040183654, 25.9402298063824);
    glVertex2f(-160.4503188124228, -11.4023155957576);
    glVertex2f(-160.4503188124228, -42.5937467836459);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(40, 120, 148);
    glVertex2f(-134.4950432618969, -10.5985867929905);  ///right wall
    glVertex2f(-160.4503188124228, -11.9318212456357);
    glVertex2f(-160.4503188124228, -42.5937467836459);
    glVertex2f(-133.4314516258574, -26.6808933479148);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(87, 187, 255);///front house roof
    glVertex2f(-196.5244400339405, 32.7469422542019);
    glVertex2f(-157.2549451741377, 33.0087388868103);
    glVertex2f(-123.4831795947073, -11.4023155957576);
    glVertex2f(-160.4503188124228, -11.4023155957576);
    glEnd();
}
else{
        glBegin(GL_QUADS);
    glColor3ub(3, 134, 205);
    glVertex2f(-196.5244400339405, 32.7469422542019);        ///front house small roof
    glVertex2f(-191.5503040183654, 25.9402298063824);
    glVertex2f(-216.1591874638419, -13.0674684522758);
    glVertex2f(-226.3692561273906, -13.3292650848842);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(3, 40, 110);
    glVertex2f(-215.3737975666458, -32.7022158979091);  ///left wall
    glVertex2f(-216.1591874638419, -13.0674684522758);
    glVertex2f(-191.5503040183654, 25.9402298063824);
    glVertex2f(-160.4503188124228, -11.4023155957576);
    glVertex2f(-160.4503188124228, -42.5937467836459);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(4, 90, 108);
    glVertex2f(-134.4950432618969, -10.5985867929905);  ///right wall
    glVertex2f(-160.4503188124228, -11.9318212456357);
    glVertex2f(-160.4503188124228, -42.5937467836459);
    glVertex2f(-133.4314516258574, -26.6808933479148);
    glEnd();

    glBegin(GL_QUADS);
    glColor3ub(2, 147, 205);///front house roof
    glVertex2f(-196.5244400339405, 32.7469422542019);
    glVertex2f(-157.2549451741377, 33.0087388868103);
    glVertex2f(-123.4831795947073, -11.4023155957576);
    glVertex2f(-160.4503188124228, -11.4023155957576);
    glEnd();

}
glBegin(GL_QUADS);
    glColor3ub(255, 255, 255);
    glVertex2f(-198.2046064818845, -8.1875943663254);  ///door
    glVertex2f(-183.0716895234639, -9.2796605394576);
    glVertex2f(-183.0716895234639, -38.9214566673303);
    glVertex2f(-198.2046064818845, -35.9212203347154);
    glEnd();
    //floor divided
    glBegin(GL_QUADS);
    glColor3ub(255, 255, 255);
    glVertex2f(-151.4017705280064, -19.2642655509515);  ///window
    glVertex2f(-142.6652411499492, -17.8601804712102);
    glVertex2f(-142.6652411499492, -24.4125775100031);
    glVertex2f(-151.4017705280064, -28.1568043893133);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(253, 190, 0);
    glVertex2f(-215.3737975666458, -32.7022158979091);  ///left border
    glVertex2f(-218.0182650288735, -35.5923163267038);
    glVertex2f(-218.0182650288735, -39.5937467836459);
    glVertex2f(-160.4503188124228, -50.2981577781957);
    glVertex2f(-160.4503188124228, -42.5937467836459);
    glEnd();

    glBegin(GL_POLYGON);
    glColor3ub(253, 190, 0);
    glVertex2f(-160.4503188124228, -50.2981577781957);
    glVertex2f(-160.4503188124228, -42.5937467836459);
    glVertex2f(-133.2314516258574, -26.6808933479148);  ///right border
    glVertex2f(-130.9058601808396, -27.8840013114478);
    glVertex2f(-130.9058601808396, -32.4102952368886);
    glEnd();

    glFlush();
}

///                                    Keyboard Handlers
void keyboardProject1(unsigned char key, int x, int y)
{
    switch (key)
    {
    case 'n':  // Night transition (moon up, sun down)
        isDay = false;
        animateSunMoon = true;
        sunToDown = true;
        moonToUp = true;
        break;

    case 'd':  // Day transition (sun up, moon down)
        isDay = true;
        animateSunMoon = true;
        sunToDown = false;
        moonToUp = false;
        break;

    case 'r':  // Move clouds from left to right
        cloudMovingRight = true;
        break;

    case 'l':  // Move clouds from right to left
        cloudMovingRight = false;
        break;

    default:
        break;
    }

    glutPostRedisplay();
}

void mouse1(int button, int state, int x, int y)
{
    if (state == GLUT_DOWN)
    {
        if (button == GLUT_LEFT_BUTTON)
            boatMovingRight = false;
        else if (button == GLUT_RIGHT_BUTTON)
            boatMovingRight = true;
    }
}

///ssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssssss


///222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222

void drawCircle(float cx, float cy, float radius, int num_segments) {
    glBegin(GL_POLYGON);
    for (int i = 0; i < num_segments; i++) {
        float angle = 2 * 3.1416 * float(i) / float(num_segments);
        float x = radius * cosf(angle);
        float y = radius * sinf(angle);
        glVertex2f(x + cx, y + cy);
    }
    glEnd();
}
void Sky(){
glBegin(GL_POLYGON);
glColor3ub(72, 180, 245);
glVertex2f(-250, 250);
glVertex2f(250, 250);
glVertex2f(250, 30);
glVertex2f(-250, 30);
glEnd();

}
//id2
void Nightsky(){
glBegin(GL_POLYGON);
glColor3ub(0, 0, 0);
glVertex2f(-250, 250);
glVertex2f(250, 250);
glVertex2f(250, 30);
glVertex2f(-250, 30);
glEnd();

    glPointSize(3);
    glBegin(GL_POINTS);
    glColor3ub(255, 255, 255);
    glVertex2f(170, 230);
    glVertex2f(180, 246);
    glVertex2f(200, 210);
    glVertex2f(220, 220);
    glVertex2f(150, 240);
    glVertex2f(120, 210);
    glVertex2f(80, 230);
    glVertex2f(70, 240);
    glVertex2f(50, 230);
    glVertex2f(30, 210);
    glVertex2f(0, 200);
    glVertex2f(-20, 230);
    glVertex2f(-40, 220);
    glVertex2f(-70, 240);
    glVertex2f(-90, 230);
    glVertex2f(-130, 240);
    glVertex2f(-165, 230);
    glVertex2f(-175, 220);
    glVertex2f(-190, 240);
    glVertex2f(-220, 230);
    glVertex2f(-240, 220);
    glVertex2f(-209.4132304598259, 135.4968808728379);
    glVertex2f(-134.7082211693916, 138.1246952699978);
    glVertex2f(-84.7797476235234, 166.6552515820194);
    glVertex2f(-40, 160);
    glVertex2f(-22.8384082621081, 145.6327364047403);
glVertex2f(12.4493850710619, 113.7235615820845);
glVertex2f(34.2227043617412, 134.7460767593636);
glVertex2f(34.2227043617412, 134.7460767593636);
glVertex2f(107.0507033684963, 114.0989636388216);
glVertex2f(-94.1647990419197, 191.0563852699327);
glVertex2f(-249.539939752036, 205.5524334337881);
glVertex2f(-245.7441321067649, 188.8508797945383);
glVertex2f(-246.123712871292, 150.5132225771693);
glVertex2f(-213.12390281429398, 164.7309107453982);
glVertex2f(204.0590738578671, 156.9660955741522);
glVertex2f(222.2789505551686, 174.0472299779305);
glVertex2f(175.2109357538063, 180.5001029749134);
glVertex2f(75.3811946831749, 177.8430376232145);
glVertex2f(27.9335991172854, 163.0393878066067);
glVertex2f(9.3341416554568, 175.9451338005725);
glVertex2f(-66.9615920144935, 163.7985493356635);
glVertex2f(-147.0531333297148, 174.0472299779305);
glVertex2f(-201.7127634216195, 193.7854297334076);
glEnd();

}
float sun2Y = 213.3684366556908;
bool movingUp = true;

//id4
void Animated_Sun() {
    if (movingUp) {
        sun2Y += 0.02f;
        if (sun2Y >= 230.0f) movingUp = false;
    } else {
        sun2Y -= 0.02f;
        if (sun2Y <= 20.0f) movingUp = true;
    }
    glColor3f(1.0f, 1.0f, 0.0f);
    drawCircle(156.3586502474145, sun2Y, 35, 100);
}
void timer_sun(int) {
    glutPostRedisplay();
    glutTimerFunc(16, timer_sun, 0);
}
float moon2Y = 213.3684366556908;
bool movingUp_moon = true;

//id5
void Animated_Moon(){
if (movingUp_moon) {
        moon2Y += 0.09f;
        if (moon2Y >= 230.0f) movingUp_moon = false;
    } else {
        moon2Y -= 0.02f;
        if (moon2Y <= 20.0f) movingUp_moon = true;
    }
    glColor3f(1.0f, 1.0f, 1.0f);
    drawCircle(156.3586502474145, moon2Y, 30, 100);
}
float cloudX = 0.0f;
float cloud2X = 0.3f;
float cloudSpeed= 0.5f;
//id6
void Animated_Cloud(){
    //cloud1 big
glColor3f(1.0f, 1.0f, 1.0f);
drawCircle(-191.4571081384808+ cloudX, 185.8793819356364, 30.32726242751318, 100);
drawCircle(-167.1645630349137+ cloudX, 216.6053786023829,  30.40261073232624, 100);
drawCircle(-146.5240058292863+ cloudX, 190.0547112390394, 18.65820728543177, 100);
drawCircle(-121.2123206153152+ cloudX, 197.6805062395279,25.72636513575997, 100);

//cloud2 small

drawCircle(30.5164204347227+ cloud2X, 181.9456738343392,  29.447324688749624, 100);
drawCircle(65.9197933463982+ cloud2X, 179.1358823334126, 23.02288134861127, 100);


drawCircle(-77.6136036661192+ cloud2X, 213.3345206700516,  10.8280761171446, 100);
drawCircle(-60+ cloud2X, 220,  12.9640609678938, 100);
drawCircle(-45.5896784710416+ cloud2X, 218.8819722786666, 11.3722478422784, 100);
}
void updatecloud(int value) {
    cloudX += cloudSpeed;
    cloud2X += cloudSpeed;
    if (cloudX > 450) cloudX = -300;
    if (cloud2X > 300) cloud2X = -300;

    glutPostRedisplay();
    glutTimerFunc(16, updatecloud, 0);
}
//id7

void drawMountain() {
    // 1st mountain
glBegin(GL_POLYGON);
glColor3ub(218, 185, 48);
glVertex2f(-250, 60.2872209013091);
glVertex2f(-249.8609663842285, 72.3308300284493);
glVertex2f(-234.8864106496476, 76.9658115653432);
glVertex2f(-211.3549659238775, 83.0269412674353);
glVertex2f(-211.3549659238775, 83.0269412674353);
glVertex2f(-194.9542620240984, 80.174644937039);
glVertex2f(-191.3888916111029, 74.1135152349469);
glVertex2f(-127.2122241771845, 60.2085706242651);
glEnd();


//shadow
glBegin(GL_POLYGON);
glColor3ub(250, 255, 200);
glVertex2f(-127.2122241771845, 60.2085706242651);
glVertex2f(-141.7946876082547, 63.422583145831);
glVertex2f(-124.1251153455794, 71.965306378141);
glVertex2f(-124.1251153455794, 71.965306378141);
glVertex2f(-119.1557172703316, 70.9714267630915);
glVertex2f(-97.2903657392413, 78.1770539722006);
glVertex2f(-87.1030996849833, 75.195415127052);
glVertex2f(-76.9305639824395, 82.7002823738772);
glVertex2f(-44.8632160453771, 85.1342112775472);
glVertex2f(15.763440472646, 67.2443782066558);
glVertex2f(46.3252386354199, 64.2627393615072);
glVertex2f(56.7527763566073, 59.6083681940995);
glEnd();
glBegin(GL_POLYGON);
glColor3ub(250, 255, 200);
glVertex2f(-249.8609663842285, 72.3308300284493);
glVertex2f(-235.43963223113, 77.6801141646758);
glVertex2f(-217.5811052775747, 92.2234236606354);
glVertex2f(-249.8768435670739, 82.6543160193026);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(250, 205, 200);
glVertex2f(-235.43963223113, 77.6801141646758);
glVertex2f(-217.5811052775747, 92.2234236606354);
glVertex2f(-197.0473951305474, 90.62857238708);
glVertex2f(-181.2982388041867, 97.8054031180796);
glVertex2f(-164.9510132502427, 100.3970364376072);
glVertex2f(-150, 110);
glVertex2f(-163.5555183858816, 93.6189185249965);
glVertex2f(-169.7355670709092, 97.0079774813018);
glVertex2f(-194.9542620240984, 80.174644937039);
glVertex2f(-211.3549659238775, 83.0269412674353);
glVertex2f(-226.686058699758, 74.826589317546);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(157, 156, 108);
glVertex2f(-141.7946876082547, 63.422583145831);
glVertex2f(-191.3888916111029, 74.1135152349469);
glVertex2f(-194.9542620240984, 80.174644937039);
glVertex2f(-191.864128491492, 90.4292159778855);
glVertex2f(-188.9285484315302, 87.7510680360476);
glVertex2f(-169.7355670709092, 97.0079774813018);
glVertex2f(-163.5555183858816, 93.6189185249965);
glVertex2f(-150, 110);
glVertex2f(-129.664928822827, 117.7410440375229);
glVertex2f(-128.2694339584659, 112.1590645800788);
glVertex2f(-83.2145838311059, 123.2314082870831);
glVertex2f(-74.4432034759673, 118.1397568559117);
glVertex2f(-67.5101709331062, 128.1753901253422);
glVertex2f(-50, 120);
glVertex2f(-60, 110);
glVertex2f(-30.1359026266075, 118.8697003481773);
glVertex2f(-18.6431553108919, 114.9689855283608);
glVertex2f(-9.1207068800938, 107.7783470375176);
glVertex2f(-25, 80);
glVertex2f(-44.8632160453771, 85.1342112775472);
glVertex2f(-64.7408083463683, 80.413283106062);
glVertex2f(-76.9305639824395, 82.7002823738772);
glVertex2f(-87.1030996849833, 75.195415127052);
glVertex2f(-97.2903657392413, 78.1770539722006);
glVertex2f(-119.1557172703316, 70.9714267630915);
glVertex2f(-124.1251153455794, 71.965306378141);

glEnd();
glBegin(GL_POLYGON);
glColor3ub(181, 138, 132 );
glVertex2f(-128.2694339584659, 112.1590645800788);
glVertex2f(-129.664928822827, 117.7410440375229);
glVertex2f(-66.6668610108272, 135.599130948666);
glVertex2f(-67.5101709331062, 128.1753901253422);
glVertex2f(-74.4432034759673, 118.1397568559117);
glVertex2f(-83.2145838311059, 123.2314082870831);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(234, 231, 140 );
glVertex2f(-30.1359026266075, 118.8697003481773);
glVertex2f(-60, 110);
glVertex2f(-50, 120);
glVertex2f(-67.5101709331062, 128.1753901253422);
glVertex2f(-66.6668610108272, 135.599130948666);
glVertex2f(-39.566250548759, 127.0397317186036);
glEnd();


// Mountain 3 big
glBegin(GL_POLYGON);
glColor3ub(43, 47, 34 );
glVertex2f(-25, 80);
glVertex2f(-9.1207068800938, 107.7783470375176);
glVertex2f(12.8504485848973, 94.7940103313492);
glVertex2f(-14.3674580792053, 76.3655731557357);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(234, 231, 70 );
glVertex2f(146.4429628475093, 59.0093806220158);
glVertex2f(86.6996111281423, 79.9789014241772);
glVertex2f(91.6452528267654, 72.0658747063804);
glVertex2f(54.0583759172298, 88.2875794778637);
glVertex2f(60.1909716235225, 77.8028190767831);
glVertex2f(12.119334312906, 94.4201751841562);
glVertex2f(-14.3674580792053, 76.3655731557357);
glVertex2f(15.763440472646, 67.2443782066558);
glVertex2f(46.3252386354199, 64.2627393615072);
glVertex2f(56.7527763566073, 59.6083681940995);
glVertex2f(-4.0252285555106, 102.7546134613466);
glVertex2f(13.9429733800398, 113.5396037844497);
glVertex2f(100.485921977989, 84.7624864022474);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(218, 185, 48);
glVertex2f(250, 60);
glVertex2f(146.4429628475093, 59.0093806220158);
glVertex2f(183.9099929133951, 97.986108821544);
glVertex2f(204.6626576993272, 78.4541890230201);
glVertex2f(226.0256949789633, 88.220148922282);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(157, 156, 108);
glVertex2f(112.2339467569992, 70.9070817808987);
glVertex2f(137.4177736559075, 93.1705819163752);
glVertex2f(164.7398644745615, 78.4271109169176);
glVertex2f(146.4429628475093, 59.0093806220158);
glEnd();
    // 2nd mountain small
glBegin(GL_POLYGON);
glColor3ub(139, 189, 115 );

glEnd();

}
//id9
void river(){
glBegin(GL_POLYGON);
glColor3ub(24, 98, 227 );
glVertex2f(-260.987707685416, -69.4841890155549);
glVertex2f(257.1007975342358, -65.0560821333363);
glVertex2f(254.3332307328488, 61.1449640098942);
glVertex2f(-258.7736542443063, 57.2703704879529);
glEnd();

}

float waterX = 0.0f;
//id10
void Animated_water (){
glPushMatrix();
glTranslatef(waterX , 0.0f, 0.0f);
	glLineWidth(0.5);
	glBegin(GL_LINES);
	glColor3f(1.0f, 1.0f, 1.0f);
	glVertex2f(-240, 40);
	glVertex2f(-200, 40);
	glEnd();
	glBegin(GL_LINES);
	glVertex2f(-240, 20);
	glVertex2f(-220, 20);
	glEnd();
		glBegin(GL_LINES);
	glVertex2f(-160, 20);
	glVertex2f(-140, 20);
	glEnd();
		glBegin(GL_LINES);
	glVertex2f(-200, -20);
	glVertex2f(-180, -20);
	glEnd();
    glBegin(GL_LINES);
	glVertex2f(-240, -40);
	glVertex2f(-200, -40);
	glEnd();
		glBegin(GL_LINES);
	glVertex2f(-140, -60);
	glVertex2f(-100, -60);
	glEnd();
		glBegin(GL_LINES);
	glVertex2f(-64, -40);
	glVertex2f(-20, -40);
	glEnd();
		glBegin(GL_LINES);
	glVertex2f(-80, -20);
	glVertex2f(-60, -20);
	glEnd();
		glBegin(GL_LINES);
	glVertex2f(-80, 10);
	glVertex2f(-50, 10);
	glEnd();
		glBegin(GL_LINES);
	glVertex2f(-80, 40);
	glVertex2f(-40, 40);
	glEnd();

		glBegin(GL_LINES);
	glVertex2f(5, 20);
	glVertex2f(50, 20);
	glEnd();
			glBegin(GL_LINES);
	glVertex2f(4, -18);
	glVertex2f(36, -18);
	glEnd();
			glBegin(GL_LINES);
	glVertex2f(100, 10);
	glVertex2f(160, 10);
	glEnd();
			glBegin(GL_LINES);
	glVertex2f(220, 40);
	glVertex2f(200, 40);
	glEnd();
			glBegin(GL_LINES);
	glVertex2f(180, 20);
	glVertex2f(220, 20);
	glEnd();
			glBegin(GL_LINES);
	glVertex2f(240, -20);
	glVertex2f(180, -20);
	glEnd();
			glBegin(GL_LINES);
	glVertex2f(110, -30);
	glVertex2f(80, -30);
	glEnd();
			glBegin(GL_LINES);
	glVertex2f(100, 40);
	glVertex2f(140, 40);
	glEnd();
			glBegin(GL_LINES);
	glVertex2f(30, 50);
	glVertex2f(-10, 50);
	glEnd();
			glBegin(GL_LINES);
	glVertex2f(-19.9784669877716, -5.7769615484061);
	glVertex2f(-40.1323005504768, -5.3791885175619);
	glEnd();
			glBegin(GL_LINES);
	glVertex2f(-150.1610272561384, 5.9045128477643);
	glVertex2f(-189.0776044416344, 5.2515501433075);
	glEnd();
glPopMatrix();
}
void updatewater(int value) {
    waterX += 1.0f;
    if (waterX > 70.0f) {
        waterX =-100.0f;
    }
    glutPostRedisplay();
    glutTimerFunc(16, updatewater, 0);
}

float boatX = 0.0f;
float boatSpeed = 1.0f;
float boat2X = 0.0f;
//id11
void boat(){
//base
glBegin(GL_POLYGON);
glColor3ub(147, 55, 5);
glVertex2f(-150, 30);
glVertex2f(-110, 30);
glVertex2f(-100, 40);
glVertex2f(-160, 40);
glEnd();
//upperbolck
glBegin(GL_POLYGON);
glColor3ub(210, 59, 11  );
glVertex2f(-150, 40);
glVertex2f(-110, 40);
glVertex2f(-110, 50);
glVertex2f(-150, 50);
glEnd();
//sail
glBegin(GL_POLYGON);
glColor3ub(255, 0, 0  );
glVertex2f(-140, 52);
glVertex2f(-132.101851362811,52);
glVertex2f(-132.101851362811, 78.5580078888554);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(0,255, 0  );
glVertex2f(-120, 52);
glVertex2f(-130.1401728226825,52);
glVertex2f(-130.1401728226825, 86.7861517731284);
glEnd();
}
void updateboat(int value) {
    boatX += boatSpeed;
    if (boatX > 370.0f) {
        boatX = -250.0f;
    }
    glutPostRedisplay();
    glutTimerFunc(16, updateboat, 0);
}

//id1212
void boat2(){

//base
glBegin(GL_POLYGON);
glColor3ub(147, 55,5);
glVertex2f(-150, 30);
glVertex2f(-110, 30);
glVertex2f(-100, 40);
glVertex2f(-160, 40);
glEnd();
//upperbolck
glBegin(GL_POLYGON);
glColor3ub(210, 59, 11  );
glVertex2f(-150, 40);
glVertex2f(-110, 40);
glVertex2f(-110, 50);
glVertex2f(-150, 50);
glEnd();
//sail
glBegin(GL_POLYGON);
glColor3ub(210, 11, 101  );
glVertex2f(-140, 52);
glVertex2f(-132.101851362811,52);
glVertex2f(-132.101851362811, 78.5580078888554);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(0,255, 255  );
glVertex2f(-120, 52);
glVertex2f(-130.1401728226825,52);
glVertex2f(-130.1401728226825, 86.7861517731284);
glEnd();
}
void updateboat2(int value) {
    boat2X -= 1.5f;
    if (boat2X < -300.0f) {
        boat2X = 350.0f;
    }
    glutPostRedisplay();
    glutTimerFunc(16, updateboat2, 0); // Call this function again after 16ms
}

//id13
 void boat3(){
//upperbolck
glBegin(GL_POLYGON);
glColor3ub(207, 10, 243 );
glVertex2f(-100, 10);
glVertex2f(20, 10);
glVertex2f(20, -20);
glVertex2f(-100, -20);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(250, 250, 0);
glVertex2f(-80, 20);
glVertex2f(-10, 20);
glVertex2f(-10, 10);
glVertex2f(-80, 10);
glEnd();

//base
glBegin(GL_POLYGON);
glColor3ub(147, 55, 5);
glVertex2f(-120, -2);
glVertex2f(42, -2);
glVertex2f(20, -20);
glVertex2f(-100, -20);
glEnd();

//sail
glBegin(GL_POLYGON);
glColor3ub(255, 0, 0  );
glVertex2f(-44.5643648803741, 21.742657832166);
glVertex2f(-73.0809115118265, 21.9277815649442);
glVertex2f(-44.5643648803741, 131.759217747149);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(0,255, 0  );
glVertex2f(-39.3584922352154, 154.1775842682411);
glVertex2f(3.0632606429029, 21.6313246001748);
glVertex2f(-40.190430279376, 22.1325261172366);
glEnd();

}
//id54
void Animated_boat(){
glPushMatrix();
glTranslatef(boatX, 0.0f, 0.0f);
boat();
glPopMatrix();
}
//id55
void Animated_boat2(){
glPushMatrix();
glTranslatef(boat2X, 20.0f, 0.0f);
boat2();
glPopMatrix();
}
//id56
void Animated_boat3(){
glPushMatrix();
glTranslatef(boat2X, 20.0f, 0.0f);
boat3();
glPopMatrix();
}

float leafOffset = 0.0f;
//on hut
//id14
void Animated_night_tree(){
//trunk
glBegin(GL_POLYGON);
glColor3ub(101, 47, 7);
glVertex2f(155.4647636164144, -59.2988203574806);
glVertex2f(163.6318492023231, -59.3875930268926);
glVertex2f(165.466235962775, -29.3294623281942);
glVertex2f(151.0127132624881, -32.2201668682614);
glEnd();
//leaf

glColor3ub(1, 57, 6);
drawCircle(116.3242587817995+leafOffset, -26.8000958556354, 24.7957964629769, 100);
drawCircle(153.5420797350382+leafOffset, -9.455868615232, 22.6982438830622, 100);
drawCircle(192.2052529583057+leafOffset, -18.4893203029421,21.7193937322454, 100);
drawCircle(185.7011677431766+leafOffset, 12.2244154352722,32.0696441009679, 100);
drawCircle(140+leafOffset, 20,29.7193937322454, 100);
drawCircle(101.5093980140054+leafOffset, 5.7203302201209,28.7193937322454, 100);
drawCircle(123.1481492263719+leafOffset, 49.5930194765744, 25.9384361634383, 100);
drawCircle(165.8275740302821+leafOffset, 47.9968841186041,22.7549836725241, 100);
drawCircle(149.2060229249523+leafOffset, 72.5678727091755,20.7549836725241, 100);

}

void Animated_tree(){
//trunk
glBegin(GL_POLYGON);
glColor3ub(218, 121, 95 );
glVertex2f(155.4647636164144, -59.2988203574806);
glVertex2f(163.6318492023231, -59.3875930268926);
glVertex2f(165.466235962775, -29.3294623281942);
glVertex2f(151.0127132624881, -32.2201668682614);
glEnd();
//leaf

glColor3ub(26, 235, 9 );
drawCircle(116.3242587817995+leafOffset, -26.8000958556354, 24.7957964629769, 100);
drawCircle(153.5420797350382+leafOffset, -9.455868615232, 22.6982438830622, 100);
drawCircle(192.2052529583057+leafOffset, -18.4893203029421,21.7193937322454, 100);
drawCircle(185.7011677431766+leafOffset, 12.2244154352722,32.0696441009679, 100);
drawCircle(140+leafOffset, 20,29.7193937322454, 100);
drawCircle(101.5093980140054+leafOffset, 5.7203302201209,28.7193937322454, 100);
drawCircle(123.1481492263719+leafOffset, 49.5930194765744, 25.9384361634383, 100);
drawCircle(165.8275740302821+leafOffset, 47.9968841186041,22.7549836725241, 100);
drawCircle(149.2060229249523+leafOffset, 72.5678727091755,20.7549836725241, 100);

}

//id15
void Animated_tree2(){
glPushMatrix();
//trunk
glBegin(GL_POLYGON);
glColor3ub(218, 121, 95 );
glVertex2f(-10, -70);
glVertex2f(-5, -70);
glVertex2f(-4.9669803862591, -34.1349179008766);
glVertex2f(-10.3088536302043, -33.9516054885118);
glEnd();
//leaf
glBegin(GL_POLYGON);
glColor3ub(26, 235, 9 );
glVertex2f(-24.7171760310748+leafOffset, -35.5484042980533);
glVertex2f(11.4667180624161+leafOffset, -35.5484042980533);
glVertex2f(-9.9874492319546+leafOffset, 65.9586260353599);
glEnd();
glPopMatrix();
}

void Animated_night_tree2(){
glPushMatrix();
//trunk
glBegin(GL_POLYGON);
glColor3ub(101, 47, 7);
glVertex2f(-10, -70);
glVertex2f(-5, -70);
glVertex2f(-4.9669803862591, -34.1349179008766);
glVertex2f(-10.3088536302043, -33.9516054885118);
glEnd();
//leaf
glBegin(GL_POLYGON);
glColor3ub(1, 57, 6 );
glVertex2f(-24.7171760310748+leafOffset, -35.5484042980533);
glVertex2f(11.4667180624161+leafOffset, -35.5484042980533);
glVertex2f(-9.9874492319546+leafOffset, 65.9586260353599);
glEnd();
glPopMatrix();
}
//id16
void Animated_tree3(){
glPushMatrix();
glTranslatef(-40,0, 0.0f);
Animated_tree2();
glPopMatrix();
}

void Animated_night_tree3(){
glPushMatrix();
glTranslatef(-40,0, 0.0f);
Animated_night_tree2();
glPopMatrix();
}
//id17
void Animated_tree4(){
glPushMatrix();
glTranslatef(-70,-15, 0.0f);
Animated_tree2();
glPopMatrix();
}

void Animated_night_tree4(){
glPushMatrix();
glTranslatef(-70,-15, 0.0f);
Animated_night_tree2();
glPopMatrix();
}
//id18
void Animated_tree5(){
glPushMatrix();
glTranslatef(-225,-10, 0.0f);
Animated_tree2();
glPopMatrix();
}

void Animated_night_tree5(){
glPushMatrix();
glTranslatef(-225,-10, 0.0f);
Animated_night_tree2();
glPopMatrix();
}
//id19
void Animated_tree8(){
glPushMatrix();
glTranslatef(65,0, 0.0f);
Animated_tree2();
glPopMatrix();
}

void Animated_night_tree8(){
glPushMatrix();
glTranslatef(65,0, 0.0f);
Animated_night_tree2();
glPopMatrix();
}
//id20
void Animated_tree9(){
glBegin(GL_POLYGON);
glColor3ub(218, 121, 95 );
glVertex2f(-183.3650322417923, -33.5224540262571);
glVertex2f(-174.491309381118, -33.0865611165393);
glVertex2f(-170.9754434269599, 20.664790534949);
glVertex2f(-192.461002675466, 22.877470014222);
glEnd();
glColor3ub(26, 235, 9 );
drawCircle(-200.9027002046453+leafOffset, -1.3674753411784, 20.7957964629769, 100);
drawCircle(-160.8923433486004+leafOffset, 2.3963611701903, 22.6982438830622, 100);
drawCircle(-170.0760151787976+leafOffset, 22.3935894896887,22.7193937322454, 100);
drawCircle(-201.7714598145157+leafOffset, 24.1599945384541,16.0696441009679, 100);
drawCircle(-180.4932819602284+leafOffset, 45.6507300520369,16.7193937322454, 100);


}

void Animated_night_tree9(){
glBegin(GL_POLYGON);
glColor3ub(101, 47, 7);
glVertex2f(-183.3650322417923, -33.5224540262571);
glVertex2f(-174.491309381118, -33.0865611165393);
glVertex2f(-170.9754434269599, 20.664790534949);
glVertex2f(-192.461002675466, 22.877470014222);
glEnd();
glColor3ub(1, 57, 6 );
drawCircle(-200.9027002046453+leafOffset, -1.3674753411784, 20.7957964629769, 100);
drawCircle(-160.8923433486004+leafOffset, 2.3963611701903, 22.6982438830622, 100);
drawCircle(-170.0760151787976+leafOffset, 22.3935894896887,22.7193937322454, 100);
drawCircle(-201.7714598145157+leafOffset, 24.1599945384541,16.0696441009679, 100);
drawCircle(-180.4932819602284+leafOffset, 45.6507300520369,16.7193937322454, 100);


}

void timertree(int value) {
    leafOffset = 2.9f * sin(value * 0.1f);
    glutPostRedisplay();
    glutTimerFunc(30, timertree, value + 1);
}

//id24
void bush(){

glBegin(GL_POLYGON);
glColor3ub(26, 235, 9  );
glVertex2f(-60.8634820820209, -117.7093727371514);
glVertex2f(-47.5668099971519, -80.6686433577473);
glVertex2f(-66.2454684020869, -118.659135028931);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(26, 235, 9  );
glVertex2f(-66.2454684020869, -118.659135028931);
glVertex2f(-69.8862238538963, -62.7814535292317);
glVertex2f(-72.8938044445214, -119.1340161748208);
glEnd();


glBegin(GL_POLYGON);
glColor3ub(26, 235, 9  );
glVertex2f(-72.8938044445214, -119.1340161748208);
glVertex2f(-88.5648822588313, -62.9397472445283);
glVertex2f(-80, -120);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(26, 235, 9  );
glVertex2f(-80, -120);
glVertex2f(-102.8113166354766, -83.8345176636793);
glVertex2f(-85.240714237614, -118.8174287442276);
glEnd();


glBegin(GL_POLYGON);
glColor3ub(26, 235, 9  );
glVertex2f(-85.240714237614, -118.8174287442276);
glVertex2f(-113.7335829909047, -97.4477771791868);
glVertex2f(-90, -120);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(26, 235, 9  );
glVertex2f(-220, -150);
glVertex2f(-203.4938973387555, -106.453394307316);
glVertex2f(-215.3544620786754, -150.4675544079579);
glEnd();


glBegin(GL_POLYGON);
glColor3ub(26, 235, 9  );
glVertex2f(-220, -150);
glVertex2f(-225.8283071556242, -107.0737945800089);
glVertex2f(-226.7589075646604, -150.1916135321663);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(26, 235, 9  );
glVertex2f(-226.7589075646604, -150.1916135321663);
glVertex2f(-243.3546148591393, -119.9471002383868);
glVertex2f(-230, -150);
glEnd();


glBegin(GL_POLYGON);
glColor3ub(26, 235, 9  );
glVertex2f(-239.4988350222804, -150.5001859611831);
glVertex2f(-230.1711090644598, -118.2409994884813);
glVertex2f(-243.8199150636574, -149.8814133958198);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(26, 235, 9  );
glVertex2f(-243.8199150636574, -149.8814133958198);
glVertex2f(-244.9056155408663, -103.5064930120246);
glVertex2f(-246.3015161544205, -149.5712132594734);
glEnd();



glBegin(GL_POLYGON);
glColor3ub(26, 235, 9  );
glVertex2f(-246.3015161544205, -149.5712132594734);
glVertex2f(-254.0565195630555, -100.4044916485601);
glVertex2f(-250, -150);
glEnd();

}
//id25
void bush2(){
    glPushMatrix();
   glTranslatef(100,-30, 0.0f);

glBegin(GL_POLYGON);

glColor3ub(26, 235, 9  );
glVertex2f(-60.8634820820209, -117.7093727371514);
glVertex2f(-47.5668099971519, -80.6686433577473);
glVertex2f(-66.2454684020869, -118.659135028931);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(26, 235, 9  );
glVertex2f(-66.2454684020869, -118.659135028931);
glVertex2f(-69.8862238538963, -62.7814535292317);
glVertex2f(-72.8938044445214, -119.1340161748208);
glEnd();


glBegin(GL_POLYGON);
glColor3ub(26, 235, 9  );
glVertex2f(-72.8938044445214, -119.1340161748208);
glVertex2f(-88.5648822588313, -62.9397472445283);
glVertex2f(-80, -120);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(26, 235, 9  );
glVertex2f(-80, -120);
glVertex2f(-102.8113166354766, -83.8345176636793);
glVertex2f(-85.240714237614, -118.8174287442276);
glEnd();


glBegin(GL_POLYGON);
glColor3ub(26, 235, 9  );
glVertex2f(-85.240714237614, -118.8174287442276);
glVertex2f(-113.7335829909047, -97.4477771791868);
glVertex2f(-90, -120);
glEnd();
glBegin(GL_POLYGON);
glColor3ub(26, 235, 9  );
glVertex2f(-85.240714237614, -118.8174287442276);
glVertex2f(-113.7335829909047, -97.4477771791868);
glVertex2f(-90, -120);
glEnd();
glPopMatrix();
}
//id26
void bush3(){
    glPushMatrix();
       glTranslatef(-50,20, 0.0f);
bush2();
glPopMatrix();
}
//id27
void bush4(){
    glPushMatrix();
       glTranslatef(190,0, 0.0f);
bush2();
glPopMatrix();
}
//id28
void bush5(){
    glPushMatrix();
       glTranslatef(-80,20, 0.0f);
bush2();
glPopMatrix();
}
//id29
void bush6(){
    glPushMatrix();
       glTranslatef(-190,30, 0.0f);
bush2();
glPopMatrix();
}
//id30
void bush7(){
    glPushMatrix();
       glTranslatef(-220,30, 0.0f);
bush2();
glPopMatrix();
}
//id31
void bush8(){
    glPushMatrix();
       glTranslatef(-240,25, 0.0f);
bush2();
glPopMatrix();
}
//id32
void bush9(){
glPushMatrix();
glTranslatef(-225,10, 0.0f);
bush2();
glPopMatrix();
}

float  bushOffset = 0.0f;

//id33
void Animated_bush_rain(){

glBegin(GL_POLYGON);
glColor3ub(26, 235, 9  );
glVertex2f(-60.8634820820209+bushOffset, -117.7093727371514);
glVertex2f(-47.5668099971519+bushOffset, -80.6686433577473);
glVertex2f(-66.2454684020869+bushOffset, -118.659135028931);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(26, 235, 9  );
glVertex2f(-66.2454684020869+bushOffset, -118.659135028931);
glVertex2f(-69.8862238538963+bushOffset, -62.7814535292317);
glVertex2f(-72.8938044445214+bushOffset, -119.1340161748208);
glEnd();


glBegin(GL_POLYGON);
glColor3ub(26, 235, 9  );
glVertex2f(-72.8938044445214+bushOffset, -119.1340161748208);
glVertex2f(-88.5648822588313+bushOffset, -62.9397472445283);
glVertex2f(-80+bushOffset, -120);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(26, 235, 9  );
glVertex2f(-80+bushOffset, -120);
glVertex2f(-102.8113166354766+bushOffset, -83.8345176636793);
glVertex2f(-85.240714237614+bushOffset, -118.8174287442276);
glEnd();


glBegin(GL_POLYGON);
glColor3ub(26, 235, 9  );
glVertex2f(-85.240714237614+bushOffset, -118.8174287442276);
glVertex2f(-113.7335829909047+bushOffset, -97.4477771791868);
glVertex2f(-90+bushOffset, -120);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(26, 235, 9  );
glVertex2f(-220+bushOffset, -150);
glVertex2f(-203.4938973387555+bushOffset, -106.453394307316);
glVertex2f(-215.3544620786754+bushOffset, -150.4675544079579);
glEnd();


glBegin(GL_POLYGON);
glColor3ub(26, 235, 9  );
glVertex2f(-220+bushOffset, -150);
glVertex2f(-225.8283071556242+bushOffset, -107.0737945800089);
glVertex2f(-226.7589075646604+bushOffset, -150.1916135321663);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(26, 235, 9  );
glVertex2f(-226.7589075646604+bushOffset, -150.1916135321663);
glVertex2f(-243.3546148591393+bushOffset, -119.9471002383868);
glVertex2f(-230+bushOffset, -150);
glEnd();


glBegin(GL_POLYGON);
glColor3ub(26, 235, 9  );
glVertex2f(-239.4988350222804+bushOffset, -150.5001859611831);
glVertex2f(-230.1711090644598+bushOffset, -118.2409994884813);
glVertex2f(-243.8199150636574+bushOffset, -149.8814133958198);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(26, 235, 9  );
glVertex2f(-243.8199150636574+bushOffset, -149.8814133958198);
glVertex2f(-244.9056155408663+bushOffset, -103.5064930120246);
glVertex2f(-246.3015161544205+bushOffset, -149.5712132594734);
glEnd();



glBegin(GL_POLYGON);
glColor3ub(26, 235, 9  );
glVertex2f(-246.3015161544205+bushOffset, -149.5712132594734);
glVertex2f(-254.0565195630555+bushOffset, -100.4044916485601);
glVertex2f(-250+bushOffset, -150);
glEnd();

}
//id34
void Animated_bush2_rain(){
    glPushMatrix();
   glTranslatef(100,-30, 0.0f);

glBegin(GL_POLYGON);

glColor3ub(26, 235, 9  );
glVertex2f(-60.8634820820209+bushOffset, -117.7093727371514);
glVertex2f(-47.5668099971519+bushOffset, -80.6686433577473);
glVertex2f(-66.2454684020869+bushOffset, -118.659135028931);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(26, 235, 9  );
glVertex2f(-66.2454684020869+bushOffset, -118.659135028931);
glVertex2f(-69.8862238538963+bushOffset, -62.7814535292317);
glVertex2f(-72.8938044445214+bushOffset, -119.1340161748208);
glEnd();


glBegin(GL_POLYGON);
glColor3ub(26, 235, 9  );
glVertex2f(-72.8938044445214+bushOffset, -119.1340161748208);
glVertex2f(-88.5648822588313+bushOffset, -62.9397472445283);
glVertex2f(-80+bushOffset, -120);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(26, 235, 9  );
glVertex2f(-80+bushOffset, -120);
glVertex2f(-102.8113166354766+bushOffset, -83.8345176636793);
glVertex2f(-85.240714237614+bushOffset, -118.8174287442276);
glEnd();


glBegin(GL_POLYGON);
glColor3ub(26, 235, 9  );
glVertex2f(-85.240714237614+bushOffset, -118.8174287442276);
glVertex2f(-113.7335829909047+bushOffset, -97.4477771791868);
glVertex2f(-90+bushOffset, -120);
glEnd();
glBegin(GL_POLYGON);
glColor3ub(26, 235, 9  );
glVertex2f(-85.240714237614+bushOffset, -118.8174287442276);
glVertex2f(-113.7335829909047+bushOffset, -97.4477771791868);
glVertex2f(-90+bushOffset, -120);
glEnd();
glPopMatrix();
}

//id35
void Animated_bush3_rain(){
    glPushMatrix();
       glTranslatef(-50,20, 0.0f);
Animated_bush2_rain();
glPopMatrix();
}
//id36
void Animated_bush4_rain(){
    glPushMatrix();
       glTranslatef(190,0, 0.0f);
Animated_bush2_rain();
glPopMatrix();
}
//id37
void Animated_bush5_rain(){
    glPushMatrix();
       glTranslatef(-80,20, 0.0f);
Animated_bush2_rain();
glPopMatrix();
}
//id38
void Animated_bush6_rain(){
    glPushMatrix();
       glTranslatef(-190,30, 0.0f);
Animated_bush2_rain();
glPopMatrix();
}
//id39
void Animated_bush7_rain(){
    glPushMatrix();
       glTranslatef(-220,30, 0.0f);
Animated_bush2_rain();
glPopMatrix();
}
//id40
void Animated_bush8_rain(){
    glPushMatrix();
       glTranslatef(-240,25, 0.0f);
Animated_bush2_rain();
glPopMatrix();
}
//id41
void Animated_bush9_rain(){
glPushMatrix();
glTranslatef(-225,10, 0.0f);
Animated_bush2_rain();
glPopMatrix();
}
void timerbush_rain(int value) {
    bushOffset = 2.0f * sin(value * 0.4f);
    glutPostRedisplay();
    glutTimerFunc(30, timerbush_rain, value + 1);
}

//id42
void home(){
//2nd hut
//roof
glBegin(GL_POLYGON);
glColor3ub(132, 104, 229 );
glVertex2f(16.3810333361478, -80.2105541835109);
glVertex2f(6.2133582871463, -77.2672798272211);
glVertex2f(25.7459971970702, -49.9750994325336);
glVertex2f(35.1109610579925, -58.8049225014031);
glEnd();
glBegin(GL_POLYGON);
glColor3ub(132, 104, 229 );
glVertex2f(25.7459971970702, -49.9750994325336);
glVertex2f(84.0763435308153, -51.3129514126654);
glVertex2f(117.187728701767, -79.712150973378);
glVertex2f(60, -80);
glEnd();

//wall
glBegin(GL_POLYGON);
glColor3ub(252, 203, 4);
glVertex2f(17.7188853162795, -115.2622760629624);
glVertex2f(16.1431919161682, -79.225189350315);
glVertex2f(35.1109610579925, -58.8049225014031);
glVertex2f(60, -80);
glVertex2f(60.4566996149127, -123.7821778605867);
glEnd();
glBegin(GL_POLYGON);
glColor3ub(252, 170, 4);
glVertex2f(60, -80);
glVertex2f(60.4566996149127, -123.7821778605867);
glVertex2f(107.5050154289729, -114.5299070223882);
glVertex2f(110.6137467904148, -79.712150973378);

glEnd();
//base
glBegin(GL_POLYGON);
glColor3ub(138, 39, 22 );
glVertex2f(17.7188853162795, -115.2622760629624);
glVertex2f(11.2735756855369, -117.6951575722982);
glVertex2f(60.4566996149127, -129.6257173373436);
glVertex2f(60.4566996149127, -123.7821778605867);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(138, 39, 22 );
glVertex2f(60.4566996149127, -123.7821778605867);
glVertex2f(60.4566996149127, -129.6257173373436);
glVertex2f(107.8276699352188, -119.3744656032536);
glVertex2f(107.5401220528565, -114.3510151454858);
glVertex2f;

glEnd();
//door
glBegin(GL_POLYGON);
glColor3ub(255, 0,0);
glVertex2f(86.9108781688251, -118.4640937549568);
glVertex2f(86.9108781688251, -96.5323483411181);
glVertex2f(96.8085043322045, -96.5323483411181);
glVertex2f(96.8085043322045, -116.3277658279767);
glVertex2f;

glEnd();
//window
glBegin(GL_POLYGON);
glColor3ub(255, 0,0);
glVertex2f(30, -105);
glVertex2f(30.16580269434096, -90.37275672519807);
glVertex2f(42.5897174525608, -91.9018061836941);
glVertex2f(42.5897174525608, -106.3691239987765);
glVertex2f;
glEnd();

//roof
glBegin(GL_POLYGON);
glColor3ub(132, 104, 229 );
glVertex2f(102.8062712526601, -86.8998140841696);
glVertex2f(122.8740509546366, -56.9319297292187);
glVertex2f(199.6667546142001, -56.9319297292187);
glVertex2f(180.6278204192921, -87.174601182196);
glEnd();
glBegin(GL_POLYGON);
glColor3ub(132, 104, 229 );
glVertex2f(199.6667546142001, -53.7210849769025);
glVertex2f(231.8174209433238, -84.1219747582413);
glVertex2f(227.2265054049146, -87.7025252722486);
glVertex2f(196.7772029382786, -58.9168534109219);
glEnd();

//wall
glBegin(GL_POLYGON);
glColor3ub(253, 173, 77);
glVertex2f(107.8901087771608, -124.8948103199109);
glVertex2f(107.8901087771608, -86.9270963064142);
glVertex2f(176.9893704244404, -86.9270963064142);
glVertex2f(176.9893704244404, -124.8948103199109);
glEnd();
glBegin(GL_POLYGON);
glColor3ub(252, 170, 4);
glVertex2f(176.9863746581913, -125.409781673753);
glVertex2f(226.6424532186566, -119.2855319846292);
glVertex2f(227.2265054049146, -87.7025252722486);
glVertex2f(196.7772029382786, -58.9168534109219);
glVertex2f(180.6278204192921, -87.174601182196);
glVertex2f(176.9893704244404, -87.0977979998403);
glVertex2f(176.9863746581913, -125.409781673753);
glEnd();
//base
glBegin(GL_POLYGON);
glColor3ub(138, 39, 22 );
glVertex2f(176.9863746581913, -125.409781673753);
glVertex2f(177.0502821048054, -134.79634266609);
glVertex2f(102.4075898389853, -134.79634266609);
glVertex2f(107.8901087771608,-125.409781673753);
glEnd();
glBegin(GL_POLYGON);
glColor3ub(138, 39, 22 );
glVertex2f(177.0502821048054, -136.6338315357359);
glVertex2f(176.9863746581913, -125.409781673753);
glVertex2f(226.6424532186566, -119.2855319846292);
glVertex2f(232.2397323652129, -125.2709444580452);
glVertex2f;

glEnd();
//door
glBegin(GL_POLYGON);
glColor3ub(255, 0,0);
glVertex2f(130.8103179190834, -125.1086427229047);
glVertex2f(130.8103179190834, -100.8134746775396);
glVertex2f(154.7149280817727, -100.8134746775396);
glVertex2f(154.7149280817727,  -125.1086427229047);
glVertex2f;

glEnd();

glBegin(GL_POLYGON);
glColor3ub(255, 0,0);
glVertex2f(200, -115);
glVertex2f(200, -100);
glVertex2f(215, -100);
glVertex2f(215, -115);
glVertex2f;
glEnd();
}

//id43
void Nighthome(){
//2nd hut
//roof
glBegin(GL_POLYGON);
glColor3ub(67, 5, 88 );
glVertex2f(16.3810333361478, -80.2105541835109);
glVertex2f(6.2133582871463, -77.2672798272211);
glVertex2f(25.7459971970702, -49.9750994325336);
glVertex2f(35.1109610579925, -58.8049225014031);
glEnd();
glBegin(GL_POLYGON);
glColor3ub(75,15, 100 );
glVertex2f(25.7459971970702, -49.9750994325336);
glVertex2f(84.0763435308153, -51.3129514126654);
glVertex2f(117.187728701767, -79.712150973378);
glVertex2f(60, -80);
glEnd();

//wall
glBegin(GL_POLYGON);
glColor3ub(124, 117, 32 );
glVertex2f(17.7188853162795, -115.2622760629624);
glVertex2f(16.1431919161682, -79.225189350315);
glVertex2f(35.1109610579925, -58.8049225014031);
glVertex2f(60, -80);
glVertex2f(60.4566996149127, -123.7821778605867);
glEnd();
glBegin(GL_POLYGON);
glColor3ub(124, 127, 3 );
glVertex2f(60, -80);
glVertex2f(60.4566996149127, -123.7821778605867);
glVertex2f(107.5050154289729, -114.5299070223882);
glVertex2f(110.6137467904148, -79.712150973378);

glEnd();
//base
glBegin(GL_POLYGON);
glColor3ub(138, 39, 22 );
glVertex2f(17.7188853162795, -115.2622760629624);
glVertex2f(11.2735756855369, -117.6951575722982);
glVertex2f(60.4566996149127, -129.6257173373436);
glVertex2f(60.4566996149127, -123.7821778605867);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(138, 39, 22 );
glVertex2f(60.4566996149127, -123.7821778605867);
glVertex2f(60.4566996149127, -129.6257173373436);
glVertex2f(107.8276699352188, -119.3744656032536);
glVertex2f(107.5401220528565, -114.3510151454858);
glVertex2f;

glEnd();
//door
glBegin(GL_POLYGON);
glColor3ub(245, 228, 11  );
glVertex2f(86.9108781688251, -118.4640937549568);
glVertex2f(86.9108781688251, -96.5323483411181);
glVertex2f(96.8085043322045, -96.5323483411181);
glVertex2f(96.8085043322045, -116.3277658279767);
glVertex2f;

glEnd();
//window
glBegin(GL_POLYGON);
glColor3ub(245, 228, 11  );
glVertex2f(30, -105);
glVertex2f(30.16580269434096, -90.37275672519807);
glVertex2f(42.5897174525608, -91.9018061836941);
glVertex2f(42.5897174525608, -106.3691239987765);
glVertex2f;
glEnd();

//roof
glBegin(GL_POLYGON);
glColor3ub(67, 5, 88 );
glVertex2f(102.8062712526601, -86.8998140841696);
glVertex2f(122.8740509546366, -56.9319297292187);
glVertex2f(199.6667546142001, -56.9319297292187);
glVertex2f(180.6278204192921, -87.174601182196);
glEnd();
glBegin(GL_POLYGON);
glColor3ub(75,15, 100 );
glVertex2f(199.6667546142001, -53.7210849769025);
glVertex2f(231.8174209433238, -84.1219747582413);
glVertex2f(227.2265054049146, -87.7025252722486);
glVertex2f(196.7772029382786, -58.9168534109219);
glEnd();

//wall
glBegin(GL_POLYGON);
glColor3ub(124, 117, 32 );
glVertex2f(107.8901087771608, -124.8948103199109);
glVertex2f(107.8901087771608, -86.9270963064142);
glVertex2f(176.9893704244404, -86.9270963064142);
glVertex2f(176.9893704244404, -124.8948103199109);
glEnd();
glBegin(GL_POLYGON);
glColor3ub(124, 127, 3 );
glVertex2f(176.9863746581913, -125.409781673753);
glVertex2f(226.6424532186566, -119.2855319846292);
glVertex2f(227.2265054049146, -87.7025252722486);
glVertex2f(196.7772029382786, -58.9168534109219);
glVertex2f(180.6278204192921, -87.174601182196);
glVertex2f(176.9893704244404, -87.0977979998403);
glVertex2f(176.9863746581913, -125.409781673753);
glEnd();
//base
glBegin(GL_POLYGON);
glColor3ub(138, 39, 22 );
glVertex2f(176.9863746581913, -125.409781673753);
glVertex2f(177.0502821048054, -134.79634266609);
glVertex2f(102.4075898389853, -134.79634266609);
glVertex2f(107.8901087771608,-125.409781673753);
glEnd();
glBegin(GL_POLYGON);
glColor3ub(138, 39, 22 );
glVertex2f(177.0502821048054, -136.6338315357359);
glVertex2f(176.9863746581913, -125.409781673753);
glVertex2f(226.6424532186566, -119.2855319846292);
glVertex2f(232.2397323652129, -125.2709444580452);
glVertex2f;

glEnd();
//door
glBegin(GL_POLYGON);
glColor3ub(245, 228, 11 );
glVertex2f(130.8103179190834, -125.1086427229047);
glVertex2f(130.8103179190834, -100.8134746775396);
glVertex2f(154.7149280817727, -100.8134746775396);
glVertex2f(154.7149280817727,  -125.1086427229047);
glVertex2f;

glEnd();

glBegin(GL_POLYGON);
glColor3ub(245, 228, 11 );
glVertex2f(200, -115);
glVertex2f(200, -100);
glVertex2f(215, -100);
glVertex2f(215, -115);
glVertex2f;
glEnd();
}
//id44
void Nighthome2(){

glPushMatrix();
glTranslatef(-290,10, 0.0f);
glScalef(0.7f, 0.7f, 0.0f);
//roof
glBegin(GL_POLYGON);
glColor3ub(67, 5, 88 );
glVertex2f(102.8062712526601, -86.8998140841696);
glVertex2f(122.8740509546366, -56.9319297292187);
glVertex2f(199.6667546142001, -56.9319297292187);
glVertex2f(180.6278204192921, -87.174601182196);
glEnd();
glBegin(GL_POLYGON);
glColor3ub(75,15, 100  );
glVertex2f(199.6667546142001, -53.7210849769025);
glVertex2f(231.8174209433238, -84.1219747582413);
glVertex2f(227.2265054049146, -87.7025252722486);
glVertex2f(196.7772029382786, -58.9168534109219);
glEnd();

//wall
glBegin(GL_POLYGON);
glColor3ub(124, 117, 32 );
glVertex2f(107.8901087771608, -124.8948103199109);
glVertex2f(107.8901087771608, -86.9270963064142);
glVertex2f(176.9893704244404, -86.9270963064142);
glVertex2f(176.9893704244404, -124.8948103199109);
glEnd();
glBegin(GL_POLYGON);
glColor3ub(124, 127, 3);
glVertex2f(176.9863746581913, -125.409781673753);
glVertex2f(226.6424532186566, -119.2855319846292);
glVertex2f(227.2265054049146, -87.7025252722486);
glVertex2f(196.7772029382786, -58.9168534109219);
glVertex2f(180.6278204192921, -87.174601182196);
glVertex2f(176.9893704244404, -87.0977979998403);
glVertex2f(176.9863746581913, -125.409781673753);
glEnd();
//base
glBegin(GL_POLYGON);
glColor3ub(138, 39, 22 );
glVertex2f(176.9863746581913, -125.409781673753);
glVertex2f(177.0502821048054, -134.79634266609);
glVertex2f(102.4075898389853, -134.79634266609);
glVertex2f(107.8901087771608,-125.409781673753);
glEnd();
glBegin(GL_POLYGON);
glColor3ub(138, 39, 22 );
glVertex2f(177.0502821048054, -136.6338315357359);
glVertex2f(176.9863746581913, -125.409781673753);
glVertex2f(226.6424532186566, -119.2855319846292);
glVertex2f(232.2397323652129, -125.2709444580452);
glVertex2f;

glEnd();
//door
glBegin(GL_POLYGON);
glColor3ub(245, 228, 11);
glVertex2f(130.8103179190834, -125.1086427229047);
glVertex2f(130.8103179190834, -100.8134746775396);
glVertex2f(154.7149280817727, -100.8134746775396);
glVertex2f(154.7149280817727,  -125.1086427229047);
glVertex2f;

glEnd();

glBegin(GL_POLYGON);
glColor3ub(245, 228, 11 );
glVertex2f(200, -115);
glVertex2f(200, -100);
glVertex2f(215, -100);
glVertex2f(215, -115);
glVertex2f;
glEnd();
glPopMatrix();
}
float _angle1 = 0.0f;

 void update_windmill(int value) {
    _angle1 += 5.0f;
    if (_angle1 > 360.0f) {
        _angle1 -= 360.0f;
    }
    glutPostRedisplay();
    glutTimerFunc(10, update_windmill, 0);
}
//id45
void home2(){

glPushMatrix();
glTranslatef(-290,10, 0.0f);
glScalef(0.7f, 0.7f, 0.0f);
//roof
glBegin(GL_POLYGON);
glColor3ub(132, 104, 229 );
glVertex2f(102.8062712526601, -86.8998140841696);
glVertex2f(122.8740509546366, -56.9319297292187);
glVertex2f(199.6667546142001, -56.9319297292187);
glVertex2f(180.6278204192921, -87.174601182196);
glEnd();
glBegin(GL_POLYGON);
glColor3ub(132, 104, 229 );
glVertex2f(199.6667546142001, -53.7210849769025);
glVertex2f(231.8174209433238, -84.1219747582413);
glVertex2f(227.2265054049146, -87.7025252722486);
glVertex2f(196.7772029382786, -58.9168534109219);
glEnd();

//wall
glBegin(GL_POLYGON);
glColor3ub(252, 204, 4);
glVertex2f(107.8901087771608, -124.8948103199109);
glVertex2f(107.8901087771608, -86.9270963064142);
glVertex2f(176.9893704244404, -86.9270963064142);
glVertex2f(176.9893704244404, -124.8948103199109);
glEnd();
glBegin(GL_POLYGON);
glColor3ub(252, 170, 4 );
glVertex2f(176.9863746581913, -125.409781673753);
glVertex2f(226.6424532186566, -119.2855319846292);
glVertex2f(227.2265054049146, -87.7025252722486);
glVertex2f(196.7772029382786, -58.9168534109219);
glVertex2f(180.6278204192921, -87.174601182196);
glVertex2f(176.9893704244404, -87.0977979998403);
glVertex2f(176.9863746581913, -125.409781673753);
glEnd();
//base
glBegin(GL_POLYGON);
glColor3ub(138, 39, 22 );
glVertex2f(176.9863746581913, -125.409781673753);
glVertex2f(177.0502821048054, -134.79634266609);
glVertex2f(102.4075898389853, -134.79634266609);
glVertex2f(107.8901087771608,-125.409781673753);
glEnd();
glBegin(GL_POLYGON);
glColor3ub(138, 39, 22 );
glVertex2f(177.0502821048054, -136.6338315357359);
glVertex2f(176.9863746581913, -125.409781673753);
glVertex2f(226.6424532186566, -119.2855319846292);
glVertex2f(232.2397323652129, -125.2709444580452);
glVertex2f;

glEnd();
//door
glBegin(GL_POLYGON);
glColor3ub(255, 0,0);
glVertex2f(130.8103179190834, -125.1086427229047);
glVertex2f(130.8103179190834, -100.8134746775396);
glVertex2f(154.7149280817727, -100.8134746775396);
glVertex2f(154.7149280817727,  -125.1086427229047);
glVertex2f;

glEnd();

glBegin(GL_POLYGON);
glColor3ub(255, 0,0);
glVertex2f(200, -115);
glVertex2f(200, -100);
glVertex2f(215, -100);
glVertex2f(215, -115);
glVertex2f;
glEnd();
glPopMatrix();
}

 void windmillbase (){
//base
glBegin(GL_POLYGON);
glColor3ub(10, 50,50);
glVertex2f(120, 55);
glVertex2f(130, 55);
glVertex2f(130, 130);
glVertex2f(120, 130);
glEnd();}
void windmillblade1 (){

glBegin(GL_POLYGON);
glColor3ub(100, 255, 100);
glVertex2f(100, 140);
glVertex2f(100, 130);
glVertex2f(150, 130);
glVertex2f(150, 140);
glEnd();
}
 void windmillblade2 (){

glBegin(GL_POLYGON);
glColor3ub(100, 255, 100);
glVertex2f(120, 110);
glVertex2f(130, 110);
glVertex2f(130, 160);
glVertex2f(120, 160);
glEnd();
 }
 //id46
void Animation_windmill(){
windmillbase ();
glLoadIdentity();
glMatrixMode(GL_MODELVIEW);
glPushMatrix();
glTranslatef(125, 135, 0.0f);
glRotatef(_angle1, 0.0f, 0.0f, 1.0f);
glTranslatef(-125, -135, 0.0f);

windmillblade1 ();
glPopMatrix();

glPushMatrix();
glTranslatef(125.0f,135.0f, 0.0f);
glRotatef(_angle1, 0.0f, 0.0f, 1.0f);
glTranslatef(-125, -135, 0.0f);
windmillblade2 ();
glPopMatrix();
}
//id47
void ground(){
glBegin(GL_POLYGON);
glColor3ub(105, 249, 131 );
glVertex2f(-260.987707685416, -69.4841890155549);
glVertex2f(257.1007975342358, -65.0560821333363);
glVertex2f(252.9981159926384, -262.6702314529495);
glVertex2f(-257.00188400736164, -257.6702314529495);
glEnd();

}
//id48
void road(){

glBegin(GL_POLYGON);
glColor3ub(85, 87, 85);
glVertex2f(-258.5625421357067, -150.81730261879);
glVertex2f(255.7198396663639,-150.81730261879);
glVertex2f(252.9981159926384, -262.6702314529495);
glVertex2f(-257.00188400736164, -257.6702314529495);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(255,255,255);
glVertex2f(-250, -210);
glVertex2f(-160, -210);
glVertex2f(-160, -200);
glVertex2f(-250, -200);
glEnd();


glBegin(GL_POLYGON);
glColor3ub(255,255,255);
glVertex2f(-110, -200);
glVertex2f(-110, -210);
glVertex2f(60, -210);
glVertex2f(60, -200);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(255,255,255);
glVertex2f(110, -200);
glVertex2f(110, -210);
glVertex2f(240, -210);
glVertex2f(240, -200);
glEnd();

glBegin(GL_POLYGON);
glColor3ub(255,255,255);
glVertex2f;
glVertex2f;
glVertex2f;
glVertex2f;
glEnd();
}
float truckX = 0.0f;
//id49
void truck(){

//box base
glBegin(GL_POLYGON);
glColor3ub(167, 241, 235);
glVertex2f(-50, -188);
glVertex2f(-50, -180);
glVertex2f(-174, -180);
glVertex2f(-174, -188);
glEnd();
//box
glBegin(GL_POLYGON);
glColor3ub(8, 103, 232);
glVertex2f(-50, -180);
glVertex2f(-50, -124);
glVertex2f(-169, -124);
glVertex2f(-169, -180);
glEnd();
//front

glBegin(GL_POLYGON);
glColor3ub(8, 103, 232);
glVertex2f(-174, -188.8766655767676);
glVertex2f(-174, -130.9030280253211);
glVertex2f(-196.3533552521905, -132.5850947444827);
glVertex2f(-230, -165.9981507591116);
glVertex2f(-230, -188.7088447699918);
glEnd();
//window

glBegin(GL_POLYGON);
glColor3ub(167, 241, 235);
glVertex2f(-216, -161);
glVertex2f(-177, -161);
glVertex2f(-177, -139);
glVertex2f(-196, -139);
glEnd();

//light

    glBegin(GL_POLYGON);
glColor3ub(240, 240, 10);
glVertex2f(-230, -169.9763479159535);
glVertex2f(-230, -173.9481344435957);
glVertex2f(-226, -174);
glVertex2f(-226, -170);
glEnd();
//front wheel
glColor3ub(0,0,0);
 drawCircle(-207.7018782464506, -188.3374957382559, 11.656499209657484, 100);
 //back wheel

 drawCircle(-113.3645676007174, -188.3374957382559, 11.656499209657484, 100);
 drawCircle(-90.7792647099908, -188.3374957382559, 11.656499209657484, 100);

}
void updatetruck(int value) {
    truckX -= 0.9f;
    if (truckX < -280.0f) {
        truckX = 390.0f;
    }
    glutPostRedisplay();
    glutTimerFunc(16, updatetruck, 0);
}
//id57
void Animation_truck(){
glPushMatrix();
glTranslatef(truckX, 0.0f, 0.0f);
    truck();
     glPopMatrix();
}
//id50
void Night_truck(){
     truck();
glBegin(GL_POLYGON);
glColor3ub(240, 240, 10);
glVertex2f(-230.3672344421483, -173.9481344435957);
glVertex2f(-230, -173.9481344435957);
glVertex2f(-348.8480057492195, -210.0679728195539);
glVertex2f(-346.6879496460487, -139.5061401157352);
glEnd();

}
//id59
void Animation_Night_truck(){
glPushMatrix();
glTranslatef(truckX, 0.0f, 0.0f);
Night_truck();
glPopMatrix();
}
float truckX2 = 0.0f;
//id51
void truck2(){
    glBegin(GL_POLYGON);
    // back
    glColor3ub(47, 100, 0);
    glVertex2f(-122, -237);
    glVertex2f(-30, -237);
    glVertex2f(-30, -158);
    glVertex2f(-122, -158);
    glEnd();

    // front
    glBegin(GL_POLYGON);
    glColor3ub(230, 99, 172);
    glVertex2f(-30, -237.5018840561463);
    glVertex2f(-30, -174.2094016932128);
    glVertex2f(-0.0127797652263, -175.3281638124456);
    glVertex2f(30.4578687530828, -213.1313208742019);
    glVertex2f(30.03355134793, -237.5018840561463);
    glEnd();

    // window
    glBegin(GL_POLYGON);
    glColor3ub(167, 241, 235);
    glVertex2f(4.7845751918331, -181.0849897609364);
    glVertex2f(-20, -181);
    glVertex2f(-19.8887183694167, -204.6879761497487);
    glVertex2f(24.7472147399657, -205.25829689942);
    glEnd();

    // light
    glBegin(GL_POLYGON);
    glColor3ub(240, 240, 10);
    glVertex2f(30, -221);
    glVertex2f(22, -221);
    glVertex2f(22, -213);
    glVertex2f(30, -213);
    glEnd();

    // front bumper
    glBegin(GL_POLYGON);
    glColor3ub(216, 145, 234);
    glVertex2f(16, -237);
    glVertex2f(16, -229);
    glVertex2f(31, -229);
    glVertex2f(31, -237);
    glEnd();

    // back bumper
    glBegin(GL_POLYGON);
    glColor3ub(216, 145, 234);
    glVertex2f(-122.5521144504861, -237.3099898578632);
    glVertex2f(-107.584366984461, -236.9262014612972);
    glVertex2f(-108.7357321741553, -229.0585393316931);
    glVertex2f(-122.5390528486337, -229.1002022529806);
    glEnd();


//front wheel
glColor3ub(0,0,0);
 drawCircle(-9.7069997679594, -234.8621679501345,14.139222090072547, 100);
 //back wheel
 drawCircle(-84.2105136025532, -234.5126349007876,14.139222090072547, 100);

}
//id52
void night_truck2(){
    truck2();
    glBegin(GL_POLYGON);
    glColor3ub(249, 244, 126);
    glVertex2f(33.4578687530828, -222.1313208742019);
    glVertex2f(33.4578687530828, -230.7665597969381);
    glVertex2f(112.1418925187237, -261.5024802791042);
    glVertex2f(107.6337850510434, -189.6375410759428);
    glEnd();
}

//id58
void Animation_truck2(){
glPushMatrix();
glTranslatef(truckX2, 0.0f, 0.0f);
truck2();
 glPopMatrix();
}
//id60
void Animation_Night_truck2(){
glPushMatrix();
glTranslatef(truckX2, 0.0f, 0.0f);
night_truck2();
 glPopMatrix();
}

float carX = 0.0f;
//id62
void car(){
//car base
glBegin(GL_POLYGON);
glColor3ub(245, 21, 6);
glVertex2f(88.991571351146, -232.2319348524476);
glVertex2f(86.3373441323311, -209.1386911455963);
glVertex2f(229.9943441598566, -215.7094256381741);
glVertex2f(235.4499120461099, -229.0210714530702);
glVertex2f(238.6566305440094, -235.2797763579932);
glVertex2f(238.6566305440094, -235.2797763579932);

glEnd();



//back
glBegin(GL_POLYGON);
glColor3ub(6, 82, 245);
glVertex2f(88.991571351146, -232.2319348524476);
glVertex2f(88.6707459295107, -228.0612043711747);
glVertex2f(101.1829373732871, -227.7403789495383);
glVertex2f(107.4390330951753, -217.1531400355378);
glVertex2f(126.8489711041104, -216.3510764814468);
glVertex2f(136.8632316402821, -232.9668072190855);
glEnd();
//front
glBegin(GL_POLYGON);
glColor3ub(6, 82, 245);
glVertex2f(201.12005621268034, -234.31730009308407);
glVertex2f(209.6219298860156, -216.0302510598104);
glVertex2f(229.9943441598566, -215.7094256381741);
glVertex2f(239.6191068089153, -225.49460099808363);
glVertex2f(238.6566305440094, -235.2797763579932);
//light
glEnd();
glBegin(GL_POLYGON);
glColor3ub(242, 232, 25);
glVertex2f(239.6191068089153, -225.49460099808363);
glVertex2f(235.44991204610986, -229.0210714530702);
glVertex2f(238.9700616805114, -232.2755780463938);

glEnd();
//upper part
glBegin(GL_POLYGON);
glColor3ub(133, 11, 248);
glVertex2f(86.3373441323311, -209.1386911455963);
glVertex2f(175.8944923555679, -194.1175802654006);
glVertex2f(235.8553325666233, -214.6634494778602);
glVertex2f(239.6191068089153, -225.4946009980836);
glVertex2f(229.9943441598566, -215.7094256381741);
glVertex2f;
glVertex2f;
glEnd();
glBegin(GL_POLYGON);
glColor3ub(198, 143, 249);
glVertex2f(142.916352178448, -207.0552679026026);
glVertex2f(219.9059837925727, -212.1986253382192);
glVertex2f(176.18744558998, -197.7329325505475);
glVertex2f(143.6396368178292, -201.751180547123);
glEnd();
//glass
glBegin(GL_POLYGON);
glColor3ub(134, 129, 138);
glVertex2f(146, -206);
glVertex2f(145.72912577604131, -202.31373526664356);
glVertex2f(171.1559603517884, -199.5027399848945);
glVertex2f(169.1956940759624, -207.3767277423286);
glEnd();
glBegin(GL_POLYGON);
glColor3ub(134, 129, 138);
glVertex2f(172.4906574331431, -199.3402317491777);
glVertex2f(172.5710223930744, -207.9392824618492);
glVertex2f(194.5321866568657, -209.0702917555266);
glVertex2f(192.4211674960898, -205.9301584635615);
glEnd();
glColor3ub(0, 0, 0);
drawCircle(118.8283355632281, -233.1944111173567, 13.817826686122, 100);
drawCircle(219.0862798242567, -231.750696719993,13.817826686122, 100);

}
//id64
void Animation_car(){
glPushMatrix();
glTranslatef(carX, 0.0f, 0.0f);
car();
 glPopMatrix();
}
void updatecar(int value) {
    carX += 1.0f;
    if (carX > 280.0f) {
       carX = -410.0f;
    }
    glutPostRedisplay();
    glutTimerFunc(16, updatecar, 0);
}
//id63
void Night_car(){

car();
glBegin(GL_POLYGON);
glColor3ub(250, 245, 138);
glVertex2f(238.9700616805114, -232.2755780463938);
glVertex2f(239.6191068089153, -225.49460099808363);
glVertex2f(336.187547667143, -184.0761365662153);
glVertex2f(343.1104015079057, -255.6685762855752);

glEnd();
}
//id65
void Animation_Night_car(){
glPushMatrix();
glTranslatef(carX, 0.0f, 0.0f);
Night_car();
 glPopMatrix();
}

void updatetruck2(int value) {
    truckX2 += 1.0f;
    if (truckX2 > 400.0f) {
        truckX2=-350.0f;
    }
    glutPostRedisplay();
    glutTimerFunc(16, updatetruck2, 0);
}
void Day(){
    glClear(GL_COLOR_BUFFER_BIT);
Sky();
Animated_Sun();
Animated_Cloud();
drawMountain();
Animation_windmill();
river();
Animated_water();
Animated_water();
Animated_boat();
Animated_boat2();
Animated_boat3();
ground();
Animated_tree();
Animated_tree2();
Animated_tree3();
Animated_tree4();
Animated_tree5();
Animated_tree8();
Animated_tree9();
home();
home2();
Animated_tree2();
road();
bush();
bush2();
bush3();
bush4();
bush5();
bush6();
bush7();
bush8();
bush9();
Animation_truck();
Animation_truck2();
Animation_car();
glutSwapBuffers();
}
void Night(){
glClear(GL_COLOR_BUFFER_BIT);
Nightsky();
Animated_Moon();
drawMountain();
Animation_windmill();
river();
Animated_water();
Animated_boat();
Animated_boat2();
Animated_boat3();
ground();
Animated_night_tree();
Animated_night_tree2();
Animated_night_tree3();
Animated_night_tree4();
Animated_night_tree5();
Animated_night_tree8();
Animated_night_tree9();

Nighthome();
Nighthome2();
road();
bush();
bush2();
bush3();
bush4();
bush5();
bush6();
bush7();
bush8();
bush9();
Animation_Night_truck();
Animation_Night_truck2();
Animation_Night_car();
glutSwapBuffers();
}


int currentScene = 0;

// Sample Project 2 Display
void displayProject2()
{
    switch (currentScene) {
        case 0:
            Day();
            break;
        case 1:
          Night();

            break;

    }
}

void keyboardProject2(unsigned char key, int x, int y)
{
    switch (key) {
        case 'd':
           currentScene = 0;
            break;
        case 'n':
        currentScene = 1;
            break;
        case '+':
            boatSpeed += 0.5f;
            break;
        case '-':
            boatSpeed -= 0.5f;
            if (boatSpeed < 0.0f) {
                boatSpeed = 0.0f;
            }
            break;
        case '0':
            boatSpeed = 1.0f;
            break;
        default:
            return;
    }
    glutPostRedisplay();
}

void mouse2(int button, int state, int x, int y) {
    if (state == GLUT_DOWN) {
        if (button == GLUT_LEFT_BUTTON) {
            currentScene = 0;
        } else if (button == GLUT_RIGHT_BUTTON) {
            currentScene = 1;
        }
        glutPostRedisplay();
    }
}

///22222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222222

///3333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333

// Coordinate conversion functions
float convertX(float x) { return x * 5.0f - 250.0f; }
float convertY(float y) { return y * 5.0f - 250.0f; }
float scaleSize(float s) { return s * 5.0f; }

// Tree positions
float tree1 = 3.0f, tree2 = 10.0f, tree3 = 17.0f, tree4 = 24.0f;
float tree5 = 31.0f, tree6 = 38.0f, tree7 = 45.0f, tree8 = 52.0f;
float tree9 = 59.0f, tree10 = 66.0f, tree11 = 73.0f, tree12 = 80.0f;
float tree13 = 87.0f, tree14 = 94.0f;

// Other variables
float cloud1 = 20.0f, cloud2 = 75.0f;
float sun = 100.0f, moon = 200.0f;
float skyRed = 0.5f, skyGreen = 0.8f, skyBlue = 0.9f;
float boat1_x = 10.0f, boat2_x = 40.0f, boat3_x = 70.0f;
GLfloat speed = 0.5f;
const float SPEED_CHANGE_FACTOR = 0.4f;





void drawRectangle(float x1, float y1, float x2, float y2) {
    x1 = convertX(x1);
    y1 = convertY(y1);
    x2 = convertX(x2);
    y2 = convertY(y2);

    glBegin(GL_QUADS);
    glVertex2f(x1, y1);
    glVertex2f(x2, y1);
    glVertex2f(x2, y2);
    glVertex2f(x1, y2);
    glEnd();
}

void drawTriangle(float x1, float y1, float x2, float y2, float x3, float y3) {
    x1 = convertX(x1);
    y1 = convertY(y1);
    x2 = convertX(x2);
    y2 = convertY(y2);
    x3 = convertX(x3);
    y3 = convertY(y3);

    glBegin(GL_TRIANGLES);
    glVertex2f(x1, y1);
    glVertex2f(x2, y2);
    glVertex2f(x3, y3);
    glEnd();
}

void drawboat(float x, float offset, float y1, float x2, float y2, float x3, float y3) {
    x = convertX(x + offset);
    float baseY = convertY(10.0f);

    glColor3f(0.6f, 0.3f, 0.0f);
    drawRectangle(x - 5.0f, 10.0f, x + 5.0f, 16.0f);
    drawTriangle(x - 5.0f, 10.0f, x - 5.0f, 16.0f, x - 13.0f, 16.0f);
    drawTriangle(x + 5.0f, 10.0f, x + 5.0f, 16.0f, x + 13.0f, 16.0f);

    glColor3f(0.36f, 0.25f, 0.20f);
    drawTriangle(x - 3.0f, 22.0f, x - 3.0f, 16.0f, x - 6.0f, 16.0f);
    drawTriangle(x + 3.0f, 16.0f, x + 3.0f, 22.0f, x + 6.0f, 16.0f);

    glColor3f(0.0f, 0.0f, 0.0f);
    drawTriangle(x - 2.0f, 21.0f, x - 2.0f, 16.0f, x - 5.0f, 16.0f);
    drawTriangle(x + 2.0f, 16.0f, x + 2.0f, 21.0f, x + 5.0f, 16.0f);
    glColor3f(0.36f, 0.25f, 0.20f);
    drawRectangle(x - 3.0f, 16.0f, x + 3.0f, 22.0f);
}

void drawsun(float x, float y, float length, float r) {
    glColor3ub(242, 186, 15);
    circle(5.0f, 5.0f, sun, 95.0f);
}

void drawmoon(float x, float y, float length, float r) {
    glColor3f(0.9f, 0.9f, 1.0f);
    circle(5.0f, 5.0f, moon, 95);
}

void drawclouds(float x, float y, float length, float r) {
    if (moon > -10.0f && moon < 100.0f) {
        glColor3f(0.0f, 0.0f, 0.5f);
    } else {
        glColor3f(1.0f, 1.0f, 1.0f);
    }
    circle(5.0f, 5.0f, length, 85);
    circle(5.0f, 4.0f, length - 5, 85);
    circle(5.0f, 4.0f, length + 5, 85);
}

void drawVillage() {
    // Grass
    glColor3ub(86, 255, 0);
    drawRectangle(0.0f, 0.0f, 100.0f, 50.0f);

    // River
    glColor3ub(69, 163, 250);
    drawRectangle(0.0f, 0.0f, 100.0f, 25.0f);

    // House 1
    glColor3f(1.0f, 0.5f, 0.0f);
    drawRectangle(76.0f, 50.0f, 89.0f, 56.0f);
    glColor3f(0.8f, 0.4f, 0.1f);
    drawTriangle(74.0f, 56.0f, 91.0f, 56.0f, 82.5f, 64.0f);

    // House 1 details
    glColor3f(0.82f, 0.71f, 0.55f);
    drawRectangle(77.0f, 51.0f, 79.0f, 53.0f);
    drawRectangle(86.0f, 51.0f, 88.0f, 53.0f);
    glColor3f(0.4f, 0.26f, 0.13f);
    drawRectangle(81.0f, 50.0f, 84.0f, 53.0f);

    // House 2
    glColor3f(0.0f, 0.5f, 1.0f);
    drawRectangle(46.0f, 50.0f, 59.0f, 56.0f);
    glColor3f(0.6f, 0.3f, 0.1f);
    drawTriangle(44.0f, 56.0f, 61.0f, 56.0f, 52.5f, 64.0f);

    // House 2 details
    glColor3f(0.82f, 0.71f, 0.55f);
    drawRectangle(47.0f, 51.0f, 49.0f, 53.0f);
    drawRectangle(56.0f, 51.0f, 58.0f, 53.0f);
    glColor3f(0.4f, 0.26f, 0.13f);
    drawRectangle(51.0f, 50.0f, 54.0f, 53.0f);

    // Farmland
    glColor3f(1.0f, 0.84f, 0.0f);
    drawRectangle(0.0f, 28.0f, 65.0f, 47.0f);
    drawRectangle(90.0f, 30.0f, 95.0f, 38.0f);
    drawTriangle(95.0f, 30.0f, 95.0f, 35.0f, 97.0f, 30.0f);
    drawTriangle(88.0f, 30.0f, 90.0f, 35.0f, 90.0f, 30.0f);

    glColor3f(0.6f, 0.4f, 0.2f);
    drawRectangle(92.0f, 38.0f, 93.0f, 40.0f);
    drawRectangle(0.0f, 47.0f, 65.0f, 48.0f);
    drawRectangle(0.0f, 27.0f, 90.0f, 28.0f);
    glColor3f(1.0f, 0.84f, 0.0f);
    drawTriangle(65.0f, 28.0f, 65.0f, 47.0f, 90.0f, 28.0f);

    // Trees
    glColor3ub(61, 49, 32);
    glBegin(GL_POLYGON);
    glVertex2d(convertX(86), convertY(48));
    glVertex2d(convertX(86.8), convertY(48));
    glVertex2d(convertX(86.8), convertY(58));
    glVertex2d(convertX(86), convertY(58));
    glEnd();

    glColor3ub(46, 182, 56);
    circle(3, 4, 86.2, 60);
    circle(2.6, 3.6, 84, 59);
    circle(2.6, 3.6, 83.8, 62.4);
    circle(2.6, 3.6, 86.2, 64.4);
    circle(2.6, 3.6, 88.4, 59);
    circle(2.6, 3.6, 89, 62.4);

    // Mountains
    glColor3ub(112, 204, 73);
    drawTriangle(0.0f, 50.0f, 25.0f, 50.0f, 12.5f, 80.0f);
    drawTriangle(20.0f, 50.0f, 45.0f, 50.0f, 32.5f, 80.0f);

    drawsun(sun, 0.0, 0.0, 0.0);
    drawmoon(moon, 0.0, 0.0, 0.0);
    drawclouds(0.0, 0.0, cloud1, 0.0);
    drawclouds(0.0, 0.0, cloud2, 0.0);

    drawboat(boat1_x, 5.0f, 20.0f, 10.0f, 1.0f, 0.0f, 0.0f);
    drawboat(boat2_x, 5.0f, 20.0f, 10.0f, 0.0f, 0.0f, 1.0f);
    drawboat(boat3_x, 5.0f, 20.0f, 10.0f, 0.0f, 1.0f, 0.0f);
}
// Sample Project 3 Display
void displayProject3()
{
    glClear(GL_COLOR_BUFFER_BIT);
    drawVillage();
    glFlush();
}

void update(int value) {
    sun -= speed;
    moon -= speed;

    if (sun < -10.0f) sun = 200.0f;
    if (moon < -10.0f) moon = 200.0f;

    if (sun > -10.0f) {
        skyRed = 0.5f;
        skyGreen = 0.8f;
        skyBlue = 0.9f;
    }
    if (moon > -10.0f && moon < 100.0f) {
        skyRed = 0.0f;
        skyGreen = 0.0f;
        skyBlue = 0.2f;
    }

    glClearColor(skyRed, skyGreen, skyBlue, 1.0f);

    cloud1 += speed;
    cloud2 += speed;
    if (cloud1 > 110) cloud1 = -20;
    if (cloud2 > 110) cloud2 = -20;

    boat1_x += speed;
    boat2_x += speed;
    boat3_x += speed;
    if (boat1_x > 100) boat1_x = -20;
    if (boat2_x > 100) boat2_x = -20;
    if (boat3_x > 100) boat3_x = -20;

    glutPostRedisplay();
    glutTimerFunc(30, update, 0);
}

void keyboardProject3(unsigned char key, int x, int y)
{
     switch (key) {
        case ' ':
            speed = 0.0f;
            break;
        case 's':
            speed = 0.1f;
            break;
    }
    glutPostRedisplay();
}

void mouse3(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        speed += SPEED_CHANGE_FACTOR;
    }
    if (button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN) {
        speed = max(0.0f, speed - SPEED_CHANGE_FACTOR);
    }
    if (speed > 4.0f) speed = 4.0f;
    glutPostRedisplay();
}

///33333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333333

///44444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444
//  Project 4 Display
void displayProject4()
{
    //glColor3f(1.0, 1.0, 0.0);
    //glRectf(-50, -50, 50, 50);  // Draw yellow square for project 4
}

void keyboardProject4(unsigned char key, int x, int y)
{
    cout << "Project 4 key pressed: " << key << endl;
}
void mouse4(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        speed += SPEED_CHANGE_FACTOR;
    }
    if (button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN) {
        speed = max(0.0f, speed - SPEED_CHANGE_FACTOR);
    }
    if (speed > 4.0f) speed = 4.0f;
    glutPostRedisplay();
}


///444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444444
int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(1040, 650);
    glutInitWindowPosition(200, 100);
    glutCreateWindow("Combined Projects");

    init();

    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);
    glutMouseFunc(mouse);
    glutSpecialFunc(specialKeyboard);

    glutTimerFunc(16,updatecloud, 0);
    glMatrixMode(GL_MODELVIEW);
    glutTimerFunc(0,timer_sun,0);
    glutTimerFunc(2,update_windmill,0);
    glutTimerFunc(16, updatewater, 0);
    glutTimerFunc(16,updateboat,0);
    glutTimerFunc(16,updateboat2,0);
    glutTimerFunc(0,timertree, 0);
    glutTimerFunc(16,updatetruck,0);
    glutTimerFunc(16,updatetruck2,0);
    glutTimerFunc(16,updatecar,0);
    glutTimerFunc(16, updateboat, 0);
    glutTimerFunc(30, update, 0);

    glutMainLoop();
    return 0;
}
