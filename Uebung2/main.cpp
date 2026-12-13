/////////////////////////////////////////////////////////////////////////////
//																									//
// Code framework for lecture computer graphics WS 2025/26 assignment 2+3	//
//																									//
// A generic class for n-dimensional coordinate vectors							//
//																									//
// (c) Georg Umlauf																			//
//																									//
/////////////////////////////////////////////////////////////////////////////


#include "Vector.h"
#include "Matrix.h"
#include <cstdlib> 
#include <algorithm>
#include <cmath>
#include <stdexcept>

#include <iostream>

// maybe you have to switch to your local include path, depending on your GLUT installation
#include "glut.h"
#include "Planet.h"

////////////////////////////////////////////////////////////
//
// system relevant global variables
//

// resolution of the of the main window (can be changed by the user)
int g_WinWidth  = 800;
int g_WinHeight = 800;

// global variable to tune the timer interval
int g_iTimerMSecs;

float planetAngle = 0.0f;
float planetAngleIncrement = 0.01f;

float moonAngle = 0.0f;
float moonAngleIncrement = 0.04f;

//
/////////////////////////////////////////////////////////////

////////////////////////////////////////////////////////////
//
// private, global variables ... REPLACE BY YOUR OWN ONES
//
// some global state variables used to describe ...
float g_iPos;			// ... position and ...
float g_iPosIncr;		// ... position increment (used in display1)

CVec2i g_vecPos;		// same as above but in vector form ...
CVec2i g_vecPosIncr;	// (used in display2)

CVec3f quader1[8] = {
    CVec3f(-100, -50, -100), // 0
    CVec3f(   0, -50, -100), // 1
    CVec3f(   0,  50, -100), // 2
    CVec3f(-100,  50, -100), // 3
    CVec3f(-100, -50,    0), // 4
    CVec3f(   0, -50,    0), // 5
    CVec3f(   0,  50,    0), // 6
    CVec3f(-100,  50,    0)  // 7
};

CVec3f quader2[8] = {
    CVec3f( 50, -50, -150), // 0
    CVec3f(150, -50, -150), // 1
    CVec3f(150,  50, -150), // 2
    CVec3f( 50,  50, -150), // 3
    CVec3f( 50, -50,  -50), // 4
    CVec3f(150, -50,  -50), // 5
    CVec3f(150,  50,  -50), // 6
    CVec3f( 50,  50,  -50)  // 7
};

CVec3f quader3[8] = {
    CVec3f(-50, 100, -200), // 0
    CVec3f( 50, 100, -200), // 1
    CVec3f( 50, 180, -200), // 2
    CVec3f(-50, 180, -200), // 3
    CVec3f(-50, 100,  -80), // 4
    CVec3f( 50, 100,  -80), // 5
    CVec3f( 50, 180,  -80), // 6
    CVec3f(-50, 180,  -80)  // 7
};

float fFocus = 300.0f;

CVec4f ViewOrigin(CVec3f(0.0f, 0.0f, 0.0f), 1.0f);
CVec4f ViewDir   (CVec3f(0.0f, 0.0f, -1.0f), 0.0f);
CVec4f ViewUp    (CVec3f(0.0f, 1.0f, 0.0f), 0.0f);

CMat4f getTransform(CVec4f ViewOrigin, CVec4f ViewDir, CVec4f ViewUp);
CVec4f projectZallg(CMat4f matTransf, float fFocus, CVec4f pWorld);
//
/////////////////////////////////////////////////////////////

// Function to initialize our own variables
void init () 
{
	// init timer interval
	g_iTimerMSecs = 10;

	// init variables for display1
	g_iPos     = 0;
	g_iPosIncr = 2;

	// init variables for display2
	int aiPos    [2] = {0, 0};
	int aiPosIncr[2] = {2, 2};
	g_vecPos.setData (aiPos);
	g_vecPosIncr.setData (aiPosIncr);
}

// Function to initialize the view to ortho-projection.
// Please do not change.
void initGL () 
{
	glViewport (0, 0, g_WinWidth, g_WinHeight);		// Establish viewport to cover entire window.

	glMatrixMode (GL_PROJECTION);					// Start modifying the projection matrix.
	glLoadIdentity ();								// Init projection matrix.
	glOrtho (-g_WinWidth  /2, g_WinWidth  /2,		// Map abstract coords directly to window coords.
			 -g_WinHeight /2, g_WinHeight /2, 0, 1);	
	glDrawBuffer (GL_BACK);							// Tell GL that we draw to the back buffer and swap ...
													// ... buffers when image is ready to avoid flickering	
	float b = 70.0f / 100.0f;
	glClearColor(b, b, b, 1.0f);					// Tell which color to use to clear image
}

// Callback Function to change the window size.
// Please do not change.
void reshape(int w, int h)
{
	g_WinWidth  = w;
	g_WinHeight = h;
	glViewport(0, 0, w, h);							// Establish viewport to cover entire window.

	glMatrixMode(GL_PROJECTION);					// Start modifying the projection matrix.
	glLoadIdentity();								// Reset projection matrix.
	glOrtho(-w / 2, w / 2, -h / 2, h / 2, 0, 1);	// Map abstract coords directly to window coords.

	glutPostRedisplay();
}

// timer callback function
void timer (int value) 
{
	///////
	// UPDATE YOUR VARIABLES HERE ...
	//
	planetAngle += planetAngleIncrement;
    moonAngle += moonAngleIncrement;

	//
	///////

	// These variables are just for the heaving triangles
	int size2 = std::min (g_WinWidth, g_WinHeight) / 2;

	// variables for displayExercise3 ... REPLACE BY YOUR OWN ONES
	if (g_iPos<=-size2 || g_iPos>=size2) g_iPosIncr = -g_iPosIncr;
	g_iPos += g_iPosIncr;

	// variables for displayExercise4 ... REPLACE BY YOUR OWN ONES
	if (g_vecPos[1]<=-size2 || g_vecPos[1]>=size2) g_vecPosIncr = -g_vecPosIncr; 
	g_vecPos += g_vecPosIncr;

	// the last two lines should always be
	glutPostRedisplay ();
	glutTimerFunc (g_iTimerMSecs, timer, 0);	// call timer for next iteration
}

CVec2f rotateAroundOrigin(const CVec2f& point, float angle) {
	CMat2f roation;
	roation(0, 0) = cos(angle);
	roation(0, 1) = -sin(angle);
	roation(1, 0) = sin(angle);
	roation(1, 1) = cos(angle);

	return roation * point;
}

CVec2f rotateAroundPoint(const CVec2f& point, const CVec2f& center, float angle) {
	
	return center + rotateAroundOrigin(point - center, angle);
}




// display callback function for EXERCISE 3
void displayExercise3(void)
{

	glClear (GL_COLOR_BUFFER_BIT);

	///////
	// remove the lines from "glBegin(...)" to "glEnd();" 
	// 
	// and display your planet data of EXERCISE 3 here 
	// using the AFFINE implementation of affine maps.
	//

	Planet sun, planet, moon;
	CVec2f sunPos;

	sunPos[0] = 0.0f;
	sunPos[1] = 0.0f;

	sun.setPosition(sunPos);
	sun.setRadius(30);
	sun.setColor(Color(1.0f, 1.0f, 0.0f));
	sun.draw();

	CVec2f planetStart;
	planetStart[0] = 180.0f;
	planetStart[1] = 0.0f;

	planet.setPosition(rotateAroundOrigin(planetStart, planetAngle));
	planet.setRadius(20);
	planet.setColor(Color(0.0f, 0.0f, 1.0f));
	planet.draw();

	CVec2f moonStart = planet.getPosition();
	moonStart[0] += 50.0f;

	moon.setPosition(rotateAroundPoint(moonStart, planet.getPosition(), moonAngle));
	moon.setRadius(10);
	moon.setColor(Color(1.0f, 0.0f, 0.0f));
	moon.draw();



	// In double buffer mode the last two lines should always be
	glFlush        ();
	glutSwapBuffers(); // swap front and back buffer
}

	CMat3f rotationMatrix(float angle) {
		CMat3f matrix = CMat3f::Identity();
		matrix(0, 0) = cos(angle);
		matrix(0, 1) = -sin(angle);

		matrix(1, 0) = sin(angle);
		matrix(1, 1) = cos(angle);

		return matrix;
	}

	CMat3f rotationAroundPointMatrix(const CVec3f& center, float angle) {
		CMat3f matrix = rotationMatrix(angle);

		matrix(0, 2) = center[0] - (center[0] * cos(angle)) + (center[1] * sin(angle));
		matrix(1, 2) = center[1] - (center[0] * sin(angle)) - (center[1] * cos(angle));

		return matrix;
	}

	void setDrawingPosition(Planet& body, const CVec3f& position)
	{
		CVec2f pixelPosition;
		pixelPosition[0] = position[0] / position[2];
		pixelPosition[1] = position[1] / position[2];

		body.setPosition(pixelPosition);
	}

// display callback function for EXERCISE 4
void displayExercise4(void)
{
	glClear (GL_COLOR_BUFFER_BIT);

	///////
	// remove the lines from "glBegin(...)" to "glEnd();" 
	// 
	// and display your planet data of EXERCISE 4 here 
	// using the HOMOGENEOUS implementation of affine maps.
	//

	Planet sun, planet, moon;

	CVec3f sunPosition(0.0f, 0.0f, 1.0f);
    CVec3f planetStart(180.0f, 0.0f, 1.0f);

	CVec3f planetPosition = rotationMatrix(planetAngle) * planetStart;

	CVec3f moonStart = planetPosition;
	moonStart[0] += 50.0f;

	CVec3f moonPosition = rotationAroundPointMatrix(planetPosition, moonAngle) * moonStart;

	setDrawingPosition(sun, sunPosition);
    sun.setRadius(30);
    sun.setColor(Color(1.0, 1.0, 0.0));
    sun.draw();

    setDrawingPosition(planet, planetPosition);
    planet.setRadius(20);
    planet.setColor(Color(0.0, 0.0, 1.0));
    planet.draw();

    setDrawingPosition(moon, moonPosition);
    moon.setRadius(10);
    moon.setColor(Color(1.0, 0.0, 0.0));
    moon.draw();

	//
	///////

	// In double buffer mode the last two lines should always be
	glFlush        ();
	glutSwapBuffers(); // swap front and back buffer
}




CVec4f projectZ (float fFocus, CVec4f pView)
{
	if (std::abs(fFocus - pView[2]) < 0.0001f) {
		throw std::invalid_argument("Punkt liegt auf der Augenebene");
	}

	CVec4f pProj;
	float newX = fFocus * pView[0] /(fFocus - pView[2]);
	float newY = fFocus * pView[1] / (fFocus - pView[2]);
	
	pProj[0] = newX;
	pProj[1] = newY;
	pProj[2] = 0.0f;
	pProj[3] = 1.0f;

	return pProj;
}



void drawLine(int x0, int y0, int x1, int y1)
{
    int dx = std::abs(x1 - x0);
    int dy = -std::abs(y1 - y0);

    int stepX = (x0 < x1) ? 1 : -1;
    int stepY = (y0 < y1) ? 1 : -1;

    int error = dx + dy;

    glBegin(GL_POINTS);

    while (true) {
        glVertex2i(x0, y0);

        if (x0 == x1 && y0 == y1) {
            break;
        }

        int twiceError = 2 * error;

        if (twiceError >= dy) {
            error += dy;
            x0 += stepX;
        }

        if (twiceError <= dx) {
            error += dx;
            y0 += stepY;
        }
    }

    glEnd();
}

void drawProjectedZ(CVec3f Points[8])
{
    const int edges[12][2] = {
        {0, 1}, {1, 2}, {2, 3}, {3, 0},
        {4, 5}, {5, 6}, {6, 7}, {7, 4},
        {0, 4}, {1, 5}, {2, 6}, {3, 7}
    };

    for (int i = 0; i < 12; ++i) {
        int a = edges[i][0];
        int b = edges[i][1];

        drawLine(
            static_cast<int>(std::lround(Points[a][0])),
            static_cast<int>(std::lround(Points[a][1])),
            static_cast<int>(std::lround(Points[b][0])),
            static_cast<int>(std::lround(Points[b][1]))
        );
    }
}

void drawQuader (CVec3f cuboid[8], float fFocus, Color c)
{	
	CVec3f projectedPoints[8];
	CMat4f matTransf = getTransform(ViewOrigin, ViewDir, ViewUp);
	for (int i = 0; i < 8; ++i) {
		CVec4f point;
		point[0] = cuboid[i][0];
		point[1] = cuboid[i][1];
		point[2] = cuboid[i][2];
		point[3] = 1.0f;

		CVec4f projectedPoint = projectZallg(matTransf, fFocus, point);

		projectedPoints[i][0] = projectedPoint[0];
        projectedPoints[i][1] = projectedPoint[1];
        projectedPoints[i][2] = 1.0f;
	}

	glColor3f(c.r, c.g, c.b);
	drawProjectedZ(projectedPoints);
}

void displayExercise5()
{
    glClear(GL_COLOR_BUFFER_BIT);


    drawQuader(quader1, fFocus, Color(1.0f, 0.0f, 0.0f));
    drawQuader(quader2, fFocus, Color(0.0f, 1.0f, 0.0f));
    drawQuader(quader3, fFocus, Color(0.0f, 0.0f, 1.0f));

    glFlush();
    glutSwapBuffers();
}


CMat4f getTransform(CVec4f ViewOrigin, CVec4f ViewDir, CVec4f ViewUp) 
{
	CVec4f z = -ViewDir;
	z.normalize();

	CVec4f x = ViewUp.crossH(z);
	x.normalize();

	CVec4f y = z.crossH(x);

	CMat4f transform = CMat4f::Identity();
	transform.setCol(x, 0);
	transform.setCol(y, 1);
	transform.setCol(z, 2);
	transform.setCol(ViewOrigin, 3);

	return transform;
}

CVec4f projectZallg(CMat4f matTransf, float fFocus, CVec4f pWorld)
{
	CMat4f invMatTransf = affineInverse(matTransf);
	CVec4f pView = invMatTransf * pWorld;
	return projectZ(fFocus, pView);
}

void keyboard (unsigned char key, int x, int y) 
{
	const float angleStep = 0.05f;
    const float moveStep = 10.0f;

    auto rotate = [](const CVec4f& v, CVec4f axis, float angle)
    {
        axis[3] = 0.0f;
        axis.normalize();

        float cosine = std::cos(angle);
        float sine = std::sin(angle);

        CVec4f result =
            v * cosine
            + axis.crossH(v) * sine
            + axis * (axis.dot(v) * (1.0f - cosine));

        result[3] = v[3];
        return result;
    };

	auto rotateWorld = [&](const CVec4f& axis, float angle)
    {
        ViewOrigin = rotate(ViewOrigin, axis, angle);
        ViewDir = rotate(ViewDir, axis, angle);
        ViewUp = rotate(ViewUp, axis, angle);
    };

    auto rotateLocal = [&](const CVec4f& axis, float angle)
    {
        ViewDir = rotate(ViewDir, axis, angle);
        ViewUp = rotate(ViewUp, axis, angle);
    };

	switch (key) {
        case 'q':
        case 'Q':
            std::exit(0);
        case '1':
            glutDisplayFunc(displayExercise3);
            break;
        case '2':
            glutDisplayFunc(displayExercise4);
            break;
        case '3':
            glutDisplayFunc(displayExercise5);
            break;
        case 'F':
            fFocus += 10.0f;
            break;
        case 'f':
            fFocus = std::max(10.0f, fFocus - 10.0f);
            break;
        case 'X':
        case 'x':
            rotateWorld(CVec4f(1.0f, 0.0f, 0.0f),
                        key == 'X' ? angleStep : -angleStep);
            break;
        case 'Y':
        case 'y':
            rotateWorld(CVec4f(0.0f, 1.0f, 0.0f),
                        key == 'Y' ? angleStep : -angleStep);
            break;
        case 'Z':
        case 'z':
            rotateWorld(CVec4f(0.0f, 0.0f, 1.0f),
                        key == 'Z' ? angleStep : -angleStep);
            break;
        case 'A':
        case 'a':
            rotateLocal(ViewDir,
                        key == 'A' ? angleStep : -angleStep);
            break;
        case 'B':
        case 'b':
            rotateLocal(ViewUp,
                        key == 'B' ? angleStep : -angleStep);
            break;
        case 'C':
        case 'c': {
            CVec4f viewLeft = ViewUp.crossH(-ViewDir);
            rotateLocal(viewLeft,
                        key == 'C' ? angleStep : -angleStep);
            break;
        }
        case 'U': ViewOrigin[0] += moveStep; break;
        case 'u': ViewOrigin[0] -= moveStep; break;
        case 'V': ViewOrigin[1] += moveStep; break;
        case 'v': ViewOrigin[1] -= moveStep; break;
        case 'W': ViewOrigin[2] += moveStep; break;
        case 'w': ViewOrigin[2] -= moveStep; break;
        case 'R':
            ViewOrigin = CVec4f(CVec3f(0.0f, 0.0f, 0.0f), 1.0f);
            ViewDir = CVec4f(CVec3f(0.0f, 0.0f, -1.0f), 0.0f);
            ViewUp = CVec4f(CVec3f(0.0f, 1.0f, 0.0f), 0.0f);
            break;

        default:
            return;
    }

    glutPostRedisplay();
};

// The main
// Please do not change.
int main (int argc, char **argv) 
{
	glutInit (&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE|GLUT_RGB);
	glutCreateWindow("Computer graphics assignment 2: 2d-Rotations (WS25/26)");
	glutReshapeWindow(g_WinWidth, g_WinHeight);

	init  ();	// init my variables first
	initGL();	// init the GL (i.e. view settings, ...)

	glutTimerFunc(10, timer, 0);
	glutReshapeFunc (reshape);			// is triggered on window size changes
	glutDisplayFunc (displayExercise5);	// is triggered to redraw the viewport/display
	glutKeyboardFunc(keyboard);			// is triggered on keyboard events

	// start main loop
	glutMainLoop ();

	return 0;
}
