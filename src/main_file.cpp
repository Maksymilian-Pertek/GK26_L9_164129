/**
@file main_file.cpp
*/

#include "main_file.h"
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <stdlib.h>
#include <stdio.h>
#include <iostream>
#include <chrono>
#include <cmath>
#include <map>
#include <cstdlib>
#include <ctime>

#include "inputs.h"
#include "models/all.h"
#include "materials.h"
#include "nodes/all.h"
#include "rooms/all.h"
#include "nodes/light3d.h"
#include "ssao.h"



#define SCREEN_SCALAR 1
GLuint sBuffer, sTexture;
GLFWwindow* main_window;
int width = 1024, height = 1024;

GLuint gBuffer, gDepth, gTextures[G_TEXTURE_LAST];
GLuint gTexture(enum GeometryTextures texture) { return gTextures[texture]; }
GLuint opaqueQuery;

glm::vec4 globalLight = glm::vec4(1.0f, 1.0f, 1.0f, 0.0f);
Node3D *root = new Node3D();
Node3D* getRoot() { return root; }

Node3D *camera;
PlayerNode3D *player;

glm::mat4 V = I, P = glm::perspective(
	glm::radians(50.0f),
	(float)width / height,
	0.001f, 400.0f
);

size_t room_index = 0;
#define corridor_max 4
Door3D *doors[corridor_max];
Room3D *rooms[corridor_max];
size_t queued_room = 0;

void queue_room(size_t index) { queued_room = index; }
void next_room(size_t next_index) {
	queued_room = 0;
	size_t last_index = (room_index + 2) % corridor_max;
	Door3D *door = doors[last_index];
	if (door) {
		door->is_locked = true;
		door->close();
	}

	door = doors[room_index];
	glm::mat4 next_mat = door ? door->getGlobalTransform() : I;

	room_index++;
	room_index %= corridor_max;
	Room3D *room = new Room3D(next_index);
	room->transform.set_mat(next_mat);
	delete rooms[room_index];
	rooms[room_index] = room;
	room->setParent(root);

	door = doors[room_index];
	if (!door) {
		door = new Door3D(false);
		doors[room_index] = door;
		door->setParent(root);
	}
	else door->is_locked = false;
	
	door->transform.set_position(room->exit_pos);
	door->transform.set_euler(room->exit_rot);
	door->transform.set_mat(next_mat * door->transform.get_mat());
	door->recalcuate_player_distance();
	door->opened_callback = queue_room;
	door->index = next_index + 1;

	if (room_index) return;
	glm::vec3 correction = door->transform.get_position();
	size_t count = root->getChildCount();
	for (size_t i = 0; i < count; i++) {
		Node3D* node = root->getChild(i);
		glm::vec3 pos = node->transform.get_position();
		node->transform.set_position(pos - correction);	
	}
}

void setUpScene() {
	root->name = "root";
	player = new PlayerNode3D();
	camera = player->getCamera();
	player->transform.set_position(glm::vec3(0.0f, 0.0f, 4.5f));
	player->transform.set_euler(glm::vec3(0.0f, 180.0f, 0.0f));
	player->setParent(root);

	for (size_t i = 0; i < corridor_max; i++) rooms[i] = NULL;
	for (size_t i = 1; i < corridor_max; i++) {
		Door3D *door = new Door3D(false);
		door->transform.set_position(glm::vec3(0.0f, -500.0f, 0.0f));
		doors[room_index] = door;
		door->setParent(root);
	}
	doors[0] = NULL;
	srand(time(0));
	next_room(0);
}





//Procedura obsługi błędów
void error_callback(int error, const char* description) {
	fputs(description, stderr);
}

void cursor_position_callback(GLFWwindow* window, double x, double y) {
	double xdelta = x - xpos;
	double ydelta = y - ypos;
	xpos = x;
	ypos = y;

	if (root) root->propagateMouseDelta(xdelta, ydelta);
}

std::vector<void (*)(int,int)> resize_callback;
void frame_buffer_resize_callback(GLFWwindow* window, int w, int h) {
	width = w >> SCREEN_SCALAR;
	height = h >> SCREEN_SCALAR;

	P = glm::perspective(
		glm::radians(50.0f),
		(float)width / height,
		0.001f, 400.0f
	);

	glActiveTexture(ACTIVATE(0));
	glBindTexture(GL_TEXTURE_2D, sTexture);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, width, height, 0, GL_RGBA, GL_FLOAT, NULL);

    glBindRenderbuffer(GL_RENDERBUFFER, gDepth);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT, width, height);

	for (size_t i = 0; i < G_TEXTURE_LAST; i++) {
		glActiveTexture(ACTIVATE(i));
		glBindTexture(GL_TEXTURE_2D, gTextures[i]);
		glTexImage2D(GL_TEXTURE_2D, 0, i == G_TEXTURE_POSITION ? GL_RGBA32F : GL_RGBA16F, width, height, 0, GL_RGBA, GL_FLOAT, NULL);
	}

	size_t count = resize_callback.size();
	for (size_t i = 0; i < count; i++) resize_callback[i](width, height);

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, 0);
}
void resetViewportSize() { glViewport(0, 0, width, height); }

std::map<int,int> toggle_keys;
void key_callback(GLFWwindow* window, int key, int scancode, int action, int mods) {
	if (action == GLFW_PRESS && toggle_keys.count(key)) {
		int bits = toggle_keys[key];
		if (is_any_toggled(bits)) toggle_off(bits);
		else toggle_on(bits);
	}
	if (root) root->propagateInput(key, scancode, action, mods);
}



//Procedura inicjująca
void initOpenGLProgram(GLFWwindow* window) {
	//************Tutaj umieszczaj kod, który należy wykonać raz, na początku programu************
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_CULL_FACE); // 1. Enable culling
	glCullFace(GL_BACK); // 2. Specify which faces to cull (optional, GL_BACK is default)
	glFrontFace(GL_CCW); // 3. Specify which winding order is considered front-facing (optional, GL_CCW is default)
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	// Queries
	glGenQueries(1, &opaqueQuery);

	// Screen Buffer
	glGenFramebuffers(1, &sBuffer);
    glBindFramebuffer(GL_FRAMEBUFFER, sBuffer);

    glGenTextures(1, &sTexture);
	glActiveTexture(ACTIVATE(0));
	glBindTexture(GL_TEXTURE_2D, sTexture);

	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glFramebufferTexture2D(GL_FRAMEBUFFER, ATTACHMENT(0), GL_TEXTURE_2D, sTexture, 0);
	
	// Geometry Buffers
	glGenFramebuffers(1, &gBuffer);
    glBindFramebuffer(GL_FRAMEBUFFER, gBuffer);

    glGenRenderbuffers(1, &gDepth);
    glBindRenderbuffer(GL_RENDERBUFFER, gDepth);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, gDepth);

    glGenTextures(G_TEXTURE_LAST, gTextures);
	GLenum buffers[G_TEXTURE_LAST];
	
	for (size_t i = 0; i < G_TEXTURE_LAST; i++) {
		glActiveTexture(ACTIVATE(i));
		glBindTexture(GL_TEXTURE_2D, gTextures[i]);

		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
		glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
		
		buffers[i] = ATTACHMENT(i);
		glFramebufferTexture2D(GL_FRAMEBUFFER, buffers[i], GL_TEXTURE_2D, gTextures[i], 0);
	}
    glDrawBuffers(G_TEXTURE_LAST, buffers);


	// pozostałe inicjalizacje
	toggle_keys[GLFW_KEY_L] = LIGHTS_BIT;
	toggle_keys[GLFW_KEY_O] = SSAO_BIT;
	loadTextures();
	initShaders();
	initLights();
	initRooms();
	initSSAO();
}

//Zwolnienie zasobów zajętych przez program
void freeOpenGLProgram(GLFWwindow* window) {
    //************Tutaj umieszczaj kod, który należy wykonać po zakończeniu pętli głównej************	
	freeTextures();
    freeShaders();
	freeSSAO();

	glDeleteFramebuffers(1, &gBuffer);
    glDeleteRenderbuffers(1, &gDepth);
    glDeleteTextures(G_TEXTURE_LAST, gTextures);
}



//Procedura głownej pętli
void process(float delta_time) {
	// printf("FPS: %f\n", 1.0f/delta_time);
	if (queued_room) next_room(queued_room);
	if (root) root->propagateProcess(delta_time);
}

//Procedury rysujące
void opaquePass() {
	glBeginQuery(GL_TIME_ELAPSED, opaqueQuery);
	glDisable(GL_BLEND);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_DEPTH_WRITEMASK);
	Model3D::renderOpaque();
    glEndQuery(GL_TIME_ELAPSED);
}
void lightPass() {
	glEnable(GL_BLEND);
	glDisable(GL_DEPTH_TEST);
	glDisable(GL_DEPTH_WRITEMASK);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE);

	emissionShader->use();
	glUniform1i(emissionShader->u("gEmission"), G_TEXTURE_EMISSION);
	glDrawArrays(GL_TRIANGLES, 0, 3);

	if (globalLight.a > 0.0f) {
		globalLightShader->use();
		glUniform1i(globalLightShader->u("gColor"), G_TEXTURE_COLOR);
		glUniform4fv(globalLightShader->u("global"), 1, glm::value_ptr(globalLight));
		glDrawArrays(GL_TRIANGLES, 0, 3);
	}

	glBlendFunc(GL_ONE, GL_ONE);
	Light3D::RenderLights();
    glEndQuery(GL_TIME_ELAPSED);
}
void transparentPass() {
	glEnable(GL_BLEND);
	glEnable(GL_DEPTH_TEST);
	glEnable(GL_DEPTH_WRITEMASK);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); 
	Model3D::renderTransparent();
}
void drawTexture(GLuint texture, Shader *shader) {
	glDisable(GL_BLEND);
	glDisable(GL_DEPTH_TEST);
	glDisable(GL_DEPTH_WRITEMASK);

	if (!shader) shader = screenShader;
    shader->use();

	if (texture) {
		glActiveTexture(ACTIVATE(G_TEXTURE_LAST));
		glBindTexture(GL_TEXTURE_2D, texture);
		glUniform1i(shader->u("tex"), G_TEXTURE_LAST);
	}
    glDrawArrays(GL_TRIANGLES, 0, 3);
}

void drawScene(GLFWwindow* window) {
	//************Tutaj umieszczaj kod rysujący obraz******************
	// auto start = std::chrono::high_resolution_clock::now();
	
	// macierze, View oraz Perspective
	root->propagateGlobalTransform();
	if (camera) V = glm::inverse(camera->getCachedGlobalTransform());
	for (size_t i = 0; i < worldShaders.size(); i++) {
		Shader *shader = worldShaders[i]; shader->use();
		glUniformMatrix4fv(shader->u("P"), 1, false, glm::value_ptr(P));
		glUniformMatrix4fv(shader->u("V"), 1, false, glm::value_ptr(V));
	}

	// Opaque Geometry Pass
	glBindFramebuffer(GL_FRAMEBUFFER, gBuffer); // gBuffer
	resetViewportSize();
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	opaquePass();

	// globalne tekstury
	for (size_t i = 0; i < G_TEXTURE_LAST; i++) {
		glActiveTexture(ACTIVATE(i));
		glBindTexture(GL_TEXTURE_2D, gTextures[i]);
	}
	for (size_t i = 0; i < screenShaders.size(); i++) {
		Shader *shader = screenShaders[i]; shader->use();
    	glUniform1i(shader->u("gColor"), G_TEXTURE_COLOR);
    	glUniform1i(shader->u("gPosition"), G_TEXTURE_POSITION);
    	glUniform1i(shader->u("gNormal"), G_TEXTURE_NORMAL);
    	glUniform1i(shader->u("gEmission"), G_TEXTURE_EMISSION);
    	glUniform1i(shader->u("gMaterial"), G_TEXTURE_MATERIAL);
	}

	// SSAO maks
	GLuint mask = 0;
	if (IS_SSAO_ON) mask = maskSSAO();

	// Rerender Shadows (if needed)
	Light3D::RedrawShadows();

	// Screen Pass
	glBindFramebuffer(GL_FRAMEBUFFER, sBuffer);
	resetViewportSize();
	glClear(GL_COLOR_BUFFER_BIT);

	// Light Pass
	lightPass();
	
	// Transparent Pass
	transparentPass();
	
	// Ambient Occlusion Pass
	if (IS_SSAO_ON) renderSSAO();

	// Draw to screen upscaled
	glBindFramebuffer(GL_FRAMEBUFFER, 0);
	glViewport(0, 0, width << SCREEN_SCALAR, height << SCREEN_SCALAR);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	drawTexture(sTexture);

	// auto finish = std::chrono::high_resolution_clock::now();
	// auto microseconds = std::chrono::duration_cast<std::chrono::microseconds>(finish-start);
	// std::cout << "Render Call: " << microseconds.count() << "µs\n";
}





void printQuery(const char* text, GLuint query, int index) {
	GLint available = 0;
	do glGetQueryObjectiv(query, GL_QUERY_RESULT_AVAILABLE, &available);
	while (!available);

	GLuint64 gpu_time;
	glGetQueryObjectui64v(query, GL_QUERY_RESULT, &gpu_time);
	if (index < 0) printf("%s: %lluμs\n", text, gpu_time / 1000);
	else printf("%s[%d]: %lluμs\n", text, index, gpu_time / 1000);
	// gpu_time is in nanoseconds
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

	window = glfwCreateWindow(width >> 1, height >> 1, "OpenGL", NULL, NULL);  //Utwórz okno 1024x1024 o tytule "OpenGL" i kontekst OpenGL.
	main_window = window;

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
	glfwSetFramebufferSizeCallback(window, frame_buffer_resize_callback);

	glfwMakeContextCurrent(window); //Od tego momentu kontekst okna staje się aktywny i polecenia OpenGL będą dotyczyć właśnie jego.
	glfwSwapInterval(1); //Czekaj na 1 powrót plamki przed pokazaniem ukrytego bufora

	// if (glewInit() != GLEW_OK) { //Zainicjuj bibliotekę GLEW
	// 	fprintf(stderr, "Nie można zainicjować GLEW.\n");
	// 	exit(EXIT_FAILURE);
	// }

	initOpenGLProgram(window); //Operacje inicjujące
	frame_buffer_resize_callback(window, width, height);

	setUpScene();
	//Główna pętla
	glfwSetTime(0);
	while (!glfwWindowShouldClose(window))  //Tak długo jak okno nie powinno zostać zamknięte
	{
		float delta_time = glfwGetTime();
		total_time += delta_time;
		glfwSetTime(0);
		process(delta_time);

		drawScene(window); //Wykonaj procedurę rysującą
		glfwSwapBuffers(window);
		glfwPollEvents(); //Wykonaj procedury callback w zalezności od zdarzeń jakie zaszły.

// Print Queries
		// printQuery("Opaque Pass", opaqueQuery);
		// Light3D::QueryLights();

		// printQuery("SSAO mask", maskQuery);
		// printQuery("SSAO draw", ssaoQuery);
		// printf("\n");
	}


	freeOpenGLProgram(window);

	glfwDestroyWindow(window); //Usuń kontekst OpenGL i okno
	glfwTerminate(); //Zwolnij zasoby zajęte przez GLFW
	exit(EXIT_SUCCESS);
}
