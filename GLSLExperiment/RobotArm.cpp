// Chương trình mô phỏng trạm sạc điện + đồi núi bằng OpenGL hiện đại

#include "Angel.h"

void generateGeometry(void);
void initGPUBuffers(void);
void shaderSetup(void);
void display(void);
void keyboard(unsigned char key, int x, int y);

void drawCube();
void setObjectColor(GLfloat r, GLfloat g, GLfloat b);

void drawGround();
void drawMountain(float x, float z);
void drawMountains();
void drawChargingStation(float x, float z);

typedef vec4 point4;
typedef vec4 color4;
using namespace std;

const int NumPoints = 36;

point4 points[NumPoints];
color4 colors[NumPoints];

point4 vertices[8];
color4 vertex_colors[8];

GLuint program;

mat4 model_view;
GLuint model_view_loc;

GLuint object_color_loc;
GLuint use_object_color_loc;

void initCube()
{
	vertices[0] = point4(-0.5, -0.5, 0.5, 1.0);
	vertices[1] = point4(-0.5, 0.5, 0.5, 1.0);
	vertices[2] = point4(0.5, 0.5, 0.5, 1.0);
	vertices[3] = point4(0.5, -0.5, 0.5, 1.0);
	vertices[4] = point4(-0.5, -0.5, -0.5, 1.0);
	vertices[5] = point4(-0.5, 0.5, -0.5, 1.0);
	vertices[6] = point4(0.5, 0.5, -0.5, 1.0);
	vertices[7] = point4(0.5, -0.5, -0.5, 1.0);

	vertex_colors[0] = color4(0.0, 0.0, 0.0, 1.0);
	vertex_colors[1] = color4(1.0, 0.0, 0.0, 1.0);
	vertex_colors[2] = color4(1.0, 1.0, 0.0, 1.0);
	vertex_colors[3] = color4(0.0, 1.0, 0.0, 1.0);
	vertex_colors[4] = color4(0.0, 0.0, 1.0, 1.0);
	vertex_colors[5] = color4(1.0, 0.0, 1.0, 1.0);
	vertex_colors[6] = color4(1.0, 1.0, 1.0, 1.0);
	vertex_colors[7] = color4(0.0, 1.0, 1.0, 1.0);
}

int Index = 0;

void quad(int a, int b, int c, int d)
{
	colors[Index] = vertex_colors[a]; points[Index] = vertices[a]; Index++;
	colors[Index] = vertex_colors[b]; points[Index] = vertices[b]; Index++;
	colors[Index] = vertex_colors[c]; points[Index] = vertices[c]; Index++;

	colors[Index] = vertex_colors[a]; points[Index] = vertices[a]; Index++;
	colors[Index] = vertex_colors[c]; points[Index] = vertices[c]; Index++;
	colors[Index] = vertex_colors[d]; points[Index] = vertices[d]; Index++;
}

void makeColorCube(void)
{
	quad(1, 0, 3, 2);
	quad(2, 3, 7, 6);
	quad(3, 0, 4, 7);
	quad(6, 5, 1, 2);
	quad(4, 5, 6, 7);
	quad(5, 4, 0, 1);
}

void generateGeometry(void)
{
	initCube();
	makeColorCube();
}

void initGPUBuffers(void)
{
	GLuint vao;
	glGenVertexArrays(1, &vao);
	glBindVertexArray(vao);

	GLuint buffer;
	glGenBuffers(1, &buffer);
	glBindBuffer(GL_ARRAY_BUFFER, buffer);

	glBufferData(GL_ARRAY_BUFFER, sizeof(points) + sizeof(colors), NULL, GL_STATIC_DRAW);
	glBufferSubData(GL_ARRAY_BUFFER, 0, sizeof(points), points);
	glBufferSubData(GL_ARRAY_BUFFER, sizeof(points), sizeof(colors), colors);
}

void shaderSetup(void)
{
	program = InitShader("vshader1.glsl", "fshader1.glsl");
	glUseProgram(program);

	GLuint loc_vPosition = glGetAttribLocation(program, "vPosition");
	glEnableVertexAttribArray(loc_vPosition);
	glVertexAttribPointer(loc_vPosition, 4, GL_FLOAT, GL_FALSE, 0, BUFFER_OFFSET(0));

	GLuint loc_vColor = glGetAttribLocation(program, "vColor");
	glEnableVertexAttribArray(loc_vColor);
	glVertexAttribPointer(loc_vColor, 4, GL_FLOAT, GL_FALSE, 0, BUFFER_OFFSET(sizeof(points)));

	model_view_loc = glGetUniformLocation(program, "Model_View");

	object_color_loc = glGetUniformLocation(program, "ObjectColor");
	use_object_color_loc = glGetUniformLocation(program, "UseObjectColor");

	glUniform1i(use_object_color_loc, 1);

	glClearColor(0.0, 0.0, 0.0, 1.0);
}

void drawCube()
{
	glDrawArrays(GL_TRIANGLES, 0, NumPoints);
}

void setObjectColor(GLfloat r, GLfloat g, GLfloat b)
{
	glUniform4f(object_color_loc, r, g, b, 1.0);
	glUniform1i(use_object_color_loc, 1);
}

void drawGround()
{
	setObjectColor(0.15, 0.55, 0.20);

	model_view = Translate(0.0, -0.68, 0.2)
		* Scale(2.2, 0.08, 1.5);

	glUniformMatrix4fv(model_view_loc, 1, GL_TRUE, model_view);
	drawCube();
}

void drawMountain(float x, float z)
{
	// Tầng đáy núi
	setObjectColor(0.28, 0.38, 0.22);
	model_view = Translate(x, -0.48, z)
		* Scale(0.55, 0.18, 0.25);
	glUniformMatrix4fv(model_view_loc, 1, GL_TRUE, model_view);
	drawCube();

	// Tầng giữa
	setObjectColor(0.22, 0.32, 0.18);
	model_view = Translate(x, -0.30, z)
		* Scale(0.42, 0.18, 0.22);
	glUniformMatrix4fv(model_view_loc, 1, GL_TRUE, model_view);
	drawCube();

	// Tầng trên
	setObjectColor(0.18, 0.26, 0.16);
	model_view = Translate(x, -0.12, z)
		* Scale(0.28, 0.18, 0.18);
	glUniformMatrix4fv(model_view_loc, 1, GL_TRUE, model_view);
	drawCube();

	// Đỉnh núi
	setObjectColor(0.85, 0.85, 0.82);
	model_view = Translate(x, 0.03, z)
		* Scale(0.14, 0.12, 0.12);
	glUniformMatrix4fv(model_view_loc, 1, GL_TRUE, model_view);
	drawCube();
}

void drawMountains()
{
	drawMountain(-0.75, 0.55);
	drawMountain(-0.35, 0.60);
	drawMountain(0.05, 0.55);
	drawMountain(0.45, 0.60);
	drawMountain(0.82, 0.55);
}

void drawChargingStation(float x, float z)
{
	// Nền trạm
	setObjectColor(0.42, 0.42, 0.42);
	model_view = Translate(x, -0.55, z)
		* Scale(0.95, 0.07, 0.48);
	glUniformMatrix4fv(model_view_loc, 1, GL_TRUE, model_view);
	drawCube();

	// Thân máy chính
	setObjectColor(0.92, 0.92, 0.88);
	model_view = Translate(x - 0.12, -0.08, z)
		* Scale(0.30, 0.75, 0.22);
	glUniformMatrix4fv(model_view_loc, 1, GL_TRUE, model_view);
	drawCube();

	// Phần đầu máy phía trên
	setObjectColor(0.75, 0.75, 0.72);
	model_view = Translate(x - 0.12, 0.34, z)
		* Scale(0.36, 0.13, 0.24);
	glUniformMatrix4fv(model_view_loc, 1, GL_TRUE, model_view);
	drawCube();

	// Bảng EV màu xanh lá
	setObjectColor(0.05, 0.75, 0.25);
	model_view = Translate(x - 0.12, 0.30, z + 0.14)
		* Scale(0.20, 0.08, 0.03);
	glUniformMatrix4fv(model_view_loc, 1, GL_TRUE, model_view);
	drawCube();

	// Màn hình màu xanh dương
	setObjectColor(0.05, 0.35, 0.95);
	model_view = Translate(x - 0.12, 0.12, z + 0.14)
		* Scale(0.18, 0.13, 0.035);
	glUniformMatrix4fv(model_view_loc, 1, GL_TRUE, model_view);
	drawCube();

	// Cổng sạc màu đen
	setObjectColor(0.02, 0.02, 0.02);
	model_view = Translate(x - 0.12, -0.13, z + 0.14)
		* Scale(0.09, 0.09, 0.04);
	glUniformMatrix4fv(model_view_loc, 1, GL_TRUE, model_view);
	drawCube();

	// Cột treo dây bên phải
	setObjectColor(0.30, 0.30, 0.30);
	model_view = Translate(x + 0.24, -0.12, z)
		* Scale(0.07, 0.55, 0.07);
	glUniformMatrix4fv(model_view_loc, 1, GL_TRUE, model_view);
	drawCube();

	// Dây sạc
	setObjectColor(0.0, 0.0, 0.0);
	model_view = Translate(x + 0.08, -0.14, z + 0.14)
		* RotateZ(-28.0)
		* Scale(0.035, 0.42, 0.035);
	glUniformMatrix4fv(model_view_loc, 1, GL_TRUE, model_view);
	drawCube();

	// Đầu sạc màu đỏ
	setObjectColor(0.85, 0.05, 0.05);
	model_view = Translate(x + 0.23, -0.35, z + 0.14)
		* RotateZ(-28.0)
		* Scale(0.10, 0.12, 0.04);
	glUniformMatrix4fv(model_view_loc, 1, GL_TRUE, model_view);
	drawCube();

	// Mái che
	setObjectColor(0.25, 0.25, 0.25);
	model_view = Translate(x, 0.57, z)
		* Scale(0.85, 0.06, 0.45);
	glUniformMatrix4fv(model_view_loc, 1, GL_TRUE, model_view);
	drawCube();

	// Cột đỡ mái trái
	setObjectColor(0.45, 0.45, 0.45);
	model_view = Translate(x - 0.40, 0.16, z)
		* Scale(0.04, 0.78, 0.04);
	glUniformMatrix4fv(model_view_loc, 1, GL_TRUE, model_view);
	drawCube();

	// Cột đỡ mái phải
	setObjectColor(0.45, 0.45, 0.45);
	model_view = Translate(x + 0.40, 0.16, z)
		* Scale(0.04, 0.78, 0.04);
	glUniformMatrix4fv(model_view_loc, 1, GL_TRUE, model_view);
	drawCube();
}

void display(void)
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	drawGround();
	drawMountains();
	drawChargingStation(0.0, 0.0);

	glutSwapBuffers();
}

void keyboard(unsigned char key, int x, int y)
{
	switch (key)
	{
	case 27:
		exit(0);
		break;

	default:
		break;
	}

	glutPostRedisplay();
}

int main(int argc, char** argv)
{
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA | GLUT_DEPTH);
	glutInitWindowSize(640, 640);
	glutInitWindowPosition(100, 150);
	glutCreateWindow("Mo phong tram sac dien");

	glewInit();

	generateGeometry();
	initGPUBuffers();
	shaderSetup();

	glEnable(GL_DEPTH_TEST);

	glutDisplayFunc(display);
	glutKeyboardFunc(keyboard);

	glutMainLoop();

	return 0;
}