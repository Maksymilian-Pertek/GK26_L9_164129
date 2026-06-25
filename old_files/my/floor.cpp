/*
Niniejszy program jest wolnym oprogramowaniem; możesz go
rozprowadzać dalej i / lub modyfikować na warunkach Powszechnej
Licencji Publicznej GNU, wydanej przez Fundację Wolnego
Oprogramowania - według wersji 2 tej Licencji lub(według twojego
wyboru) którejś z późniejszych wersji.

Niniejszy program rozpowszechniany jest z nadzieją, iż będzie on
użyteczny - jednak BEZ JAKIEJKOLWIEK GWARANCJI, nawet domyślnej
gwarancji PRZYDATNOŚCI HANDLOWEJ albo PRZYDATNOŚCI DO OKREŚLONYCH
ZASTOSOWAŃ.W celu uzyskania bliższych informacji sięgnij do
Powszechnej Licencji Publicznej GNU.

Z pewnością wraz z niniejszym programem otrzymałeś też egzemplarz
Powszechnej Licencji Publicznej GNU(GNU General Public License);
jeśli nie - napisz do Free Software Foundation, Inc., 59 Temple
Place, Fifth Floor, Boston, MA  02110 - 1301  USA
*/

#define GLM_FORCE_RADIANS
// #include <GL/glew.h>

#include <stdlib.h>
#include <stdio.h>
#include <cmath>

#define GL_SILENCE_DEPRECATION

// Without this gl.h gets included instead of gl3.h
#define GLFW_INCLUDE_NONE
#include <GLFW/glfw3.h>

// For includes related to OpenGL, make sure their are included after glfw3.h
#include <OpenGL/gl3.h>

#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include "constants.h"
#include "models/all.h"
#include "lodepng.h"
#include "shaderprogram.h"
#include "nodes/all.h"

//Procedura obsługi błędów
void error_callback(int error, const char* description) {
	fputs(description, stderr);
}

glm::mat4 V, P;
glm::vec3 camera_pos;
glm::vec3 camera_rot;

#define size 16
Node3D *root = new Node3D();

void setUpScene() {
	camera_pos = glm::vec3(0.0f, 0.0f, -40.0f);
	camera_rot = glm::vec3(0.0f, 0.0f, 0.0f);
	P = glm::perspective(
		glm::radians(50.0f), 1.0f,
		0.001f, 400.0f
	);
	root->setLocalTransform(I);
	
	MultiModel3D *node = new MultiModel3D();
	node->shader = spConstant;
	node->model = &Models::cube;

	node->color = glm::vec4(1,1,1,1);
	node->color_count = 2;
	glm::vec4 *colors = new glm::vec4[2];
	colors[0] = glm::vec4(0.75f,0.75f,0.75f,1);
	colors[1] = glm::vec4(0.25f,0.25f,0.25f,1);
	node->colors = colors;

	node->setLocalTransform(I);
	node->shared = glm::scale(I, glm::vec3(0.5f,0.5f,0.5f));
	node->M = I;

	node->instance_count = size * size;
	glm::mat4 *instances = new glm::mat4[size * size];
	for (size_t x = 0; x < size; x++) {
		for (size_t y = 0; y < size; y++) {
			size_t i = y + size * x;
			instances[i] = glm::translate(
				I, glm::vec3(x,0,y)
			);
		}
		if (++x >= size) break;
		for (size_t y = 0; y < size; y++) {
			size_t i = y + size * x;
			instances[i] = glm::translate(
				I, glm::vec3(x,0,size-y-1)
			);
		}
	}
	node->instances = instances;
	node->setParent(root);
}

bool key_Q = false;
bool key_W = false;
bool key_E = false;
bool key_A = false;
bool key_S = false;
bool key_D = false;
bool left_shift = false;
bool left_alt = false;
bool left_ctrl = false;
bool space = false;
void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {
	bool pressed = (action != GLFW_RELEASE);
	switch (key) {
		case GLFW_KEY_Q:
		key_Q = pressed;
		return;

		case GLFW_KEY_W:
		key_W = pressed;
		return;

		case GLFW_KEY_E:
		key_E = pressed;
		return;

		case GLFW_KEY_A:
		key_A = pressed;
		return;

		case GLFW_KEY_S:
		key_S = pressed;
		return;

		case GLFW_KEY_D:
		key_D = pressed;
		return;

		case GLFW_KEY_LEFT_SHIFT:
		left_shift = pressed;
		return;

		case GLFW_KEY_LEFT_ALT:
		left_alt = pressed;
		return;

		case GLFW_KEY_LEFT_CONTROL:
		left_ctrl = pressed;
		return;

		case GLFW_KEY_SPACE:
		space = pressed;
		return;
	}
}

double xpos, ypos;
float mouse_seistivity = 0.1f;
static void cursor_position_callback(GLFWwindow* window, double _xpos, double _ypos) {
	float xdelta = _xpos - xpos;
	float ydelta = _ypos - ypos;
	xpos = _xpos;
	ypos = _ypos;

	float s = mouse_seistivity;
	if (left_alt) s /= 5.0f;
	camera_rot.x += ydelta * s;
	camera_rot.x = glm::clamp(camera_rot.x, -90.0f, 90.0f);
	camera_rot.y += xdelta * s;
	camera_rot.y = fmod(camera_rot.y, 360.0f);
}

void frame_buffer_resize_callback(GLFWwindow* window, int width, int height) {
   glViewport(0, 0, width, height);
}

//Procedura inicjująca
void initOpenGLProgram(GLFWwindow* window) {
    initShaders();
	glEnable(GL_DEPTH_TEST);
	// glClearColor(1.0f, 1.0f, 0.0f, 1.0f);
	//************Tutaj umieszczaj kod, który należy wykonać raz, na początku programu************
}

//Zwolnienie zasobów zajętych przez program
void freeOpenGLProgram(GLFWwindow* window) {
    freeShaders();
    //************Tutaj umieszczaj kod, który należy wykonać po zakończeniu pętli głównej************	
}

//Procedura głownej pętli
float total_time = 0;
float camera_speed = 2;
void process(float delta_time) {
	glm::mat4 R = I;
	R = glm::rotate(R, glm::radians(camera_rot.z), glm::vec3(0,0,1));
	R = glm::rotate(R, glm::radians(camera_rot.x), glm::vec3(1,0,0));
	R = glm::rotate(R, glm::radians(camera_rot.y), glm::vec3(0,1,0));

	glm::vec3 move = vec3zero;
	if (key_W != key_S) move.z = key_W ? 1 : -1;
	if (key_A != key_D) move.x = key_A ? 1 : -1;
	if (move != vec3zero) move = glm::normalize(move);
	if (key_Q != key_E) move.y = key_Q ? 1 : -1;
	move = glm::vec4(move, 0) * R;
	if (left_ctrl != space) move.y = left_ctrl ? 1 : -1;
	move *= camera_speed * delta_time;
	if (left_shift) move *= 5.0;
	camera_pos += move;
	V = glm::translate(R, camera_pos);

}

//Procedura rysująca zawartość sceny
void drawScene(GLFWwindow* window) {
	//************Tutaj umieszczaj kod rysujący obraz******************
	
	for (size_t i = 0; i < shaderProgramCount; i++) {
		Shader *program = allShaderPrograms[i];
		glUniformMatrix4fv(program->u("P"), 1, false, glm::value_ptr(P));
		glUniformMatrix4fv(program->u("V"), 1, false, glm::value_ptr(V));
	}
	// size_t size = allModels.size();
	// for (size_t i = 0; i < size; i++) allModels[i]->draw();
	if (root) root->breath_render();
}

int main(void)
{
	GLFWwindow* window; //Wskaźnik na obiekt reprezentujący okno

	glfwSetErrorCallback(error_callback);//Zarejestruj procedurę obsługi błędów

	if (!glfwInit()) { //Zainicjuj bibliotekę GLFW
		fprintf(stderr, "Nie można zainicjować GLFW.\n");
		exit(EXIT_FAILURE);
	}

	glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);

    // Without these two hints, nothing above OpenGL version 2.1 is supported
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

	window = glfwCreateWindow(500, 500, "OpenGL", NULL, NULL);  //Utwórz okno 500x500 o tytule "OpenGL" i kontekst OpenGL.

	if (!window) //Jeżeli okna nie udało się utworzyć, to zamknij program
	{
		fprintf(stderr, "Nie można utworzyć okna.\n");
		glfwTerminate();
		exit(EXIT_FAILURE);
	}

	// Callbacki
	glfwGetCursorPos(window, &xpos, &ypos);
	glfwSetKeyCallback(window, key_callback);
	glfwSetCursorPosCallback(window, cursor_position_callback);
	glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);
	glfwSetFramebufferSizeCallback(window, frame_buffer_resize_callback);

	glfwMakeContextCurrent(window); //Od tego momentu kontekst okna staje się aktywny i polecenia OpenGL będą dotyczyć właśnie jego.
	glfwSwapInterval(1); //Czekaj na 1 powrót plamki przed pokazaniem ukrytego bufora

	// if (glewInit() != GLEW_OK) { //Zainicjuj bibliotekę GLEW
	// 	fprintf(stderr, "Nie można zainicjować GLEW.\n");
	// 	exit(EXIT_FAILURE);
	// }

	initOpenGLProgram(window); //Operacje inicjujące

	//Główna pętla
	setUpScene();
	glfwSetTime(0);
	while (!glfwWindowShouldClose(window))  //Tak długo jak okno nie powinno zostać zamknięte
	{
		float delta_time = glfwGetTime();
		glfwSetTime(0);
		process(delta_time);
		total_time += delta_time;

		glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
		drawScene(window); //Wykonaj procedurę rysującą

		glfwSwapBuffers(window);
		glfwPollEvents(); //Wykonaj procedury callback w zalezności od zdarzeń jakie zaszły.
	}


	freeOpenGLProgram(window);

	glfwDestroyWindow(window); //Usuń kontekst OpenGL i okno
	glfwTerminate(); //Zwolnij zasoby zajęte przez GLFW
	exit(EXIT_SUCCESS);
}
