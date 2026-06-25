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

#include "shaderprogram.h"

#include <string>
#include <vector>
#include <map>
#include <sstream>
#include <fstream>
#include <sys/types.h>
#include <dirent.h>
#include <cstdlib>

Shader *screenShader;
Shader *globalLightShader;
Shader *emissionShader;

std::vector<Shader*> worldShaders;
std::vector<Shader*> screenShaders;
std::map<std::string,Shader*> shader_map;


void initShaders() {
	screenShader = getShader("shaders/screen.sp");
	globalLightShader = getShader("shaders/global_light.sp");
	emissionShader = getShader("shaders/emission.sp");
}
void freeShaders() {
	delete screenShader;
	delete globalLightShader;
	delete emissionShader;
}



Shader* loadShader(const char* path) {
    FILE *file = fopen(path, "r");
    if (!file) return NULL;

    char v[128], g[128], f[128];
	v[0] = g[0] = f[0] = '\0';
	bool isWorld = false;
	bool isScreen = false;

    char lineHeader[128];
    while(1) {
        // read the first word of the line
        int res = fscanf(file, "%s", lineHeader);
        if (res == EOF) break; // EOF = End Of File. Quit the loop.

        if (strcmp(lineHeader, "v") == 0) {
            char pathname[128];
            int matches = fscanf(file, "%s\n", pathname);
            if (matches < 1) continue;
			strcpy(v, pathname);
        }
		else if (strcmp(lineHeader, "g") == 0) {
            char pathname[128];
            int matches = fscanf(file, "%s\n", pathname);
            if (matches < 1) continue;
			strcpy(g, pathname);
        }
		else if (strcmp(lineHeader, "f") == 0) {
            char pathname[128];
            int matches = fscanf(file, "%s\n", pathname);
            if (matches < 1) continue;
			strcpy(f, pathname);
        }
		else if (strcmp(lineHeader, "type") == 0) {
            char type[128];
            int matches = fscanf(file, "%s\n", type);
            if (matches < 1) continue;
			if (strcmp(type, "world") == 0) isWorld = true;
			else if (strcmp(type, "screen") == 0) isScreen = true;
        }
    }

    Shader *shader = new Shader(
		v[0] == '\0' ? NULL : v,
		g[0] == '\0' ? NULL : g,
		f[0] == '\0' ? NULL : f
	);
	if (isWorld) worldShaders.push_back(shader);
	if (isScreen) screenShaders.push_back(shader);
    std::string key = path;
    shader_map[key] = shader;
    return shader;
}
Shader* getShader(const char* filename) {
    std::string key = filename;
    if (shader_map.count(key)) return shader_map.at(key);
    return loadShader(filename);
}



//Procedura wczytuje plik do tablicy znaków.
char* Shader::readFile(const char* fileName) {
	int filesize;
	FILE *plik;
	char* result;

	#pragma warning(suppress : 4996) //Wyłączenie błędu w Visual Studio wynikające z nietrzymania się standardów przez Microsoft.
	plik=fopen(fileName,"rb");
	if (plik != NULL) {
		fseek(plik, 0, SEEK_END);
		filesize = ftell(plik);
		fseek(plik, 0, SEEK_SET);
		result = new char[filesize + 1];
		#pragma warning(suppress : 6386) //Wyłączenie błędu w Visual Studio wynikającego z błędnej analizy statycznej kodu.
		int readsize=fread(result, 1, filesize, plik);
		result[filesize] = 0;
		fclose(plik);

		return result;
	}

	return NULL;

}

//Metoda wczytuje i kompiluje shader, a następnie zwraca jego uchwyt
GLuint Shader::loadShader(GLenum shaderType, const char* fileName) {
	printf("Wczytuję shader: %s\n", fileName);
	//Wygeneruj uchwyt na shader
	GLuint shader=glCreateShader(shaderType);//shaderType to GL_VERTEX_SHADER, GL_GEOMETRY_SHADER lub GL_FRAGMENT_SHADER
	//Wczytaj plik ze źródłem shadera do tablicy znaków
	const GLchar* shaderSource=readFile(fileName);
	//Powiąż źródło z uchwytem shadera
	glShaderSource(shader,1,&shaderSource,NULL);
	//Skompiluj źródło
	glCompileShader(shader);
	//Usuń źródło shadera z pamięci (nie będzie już potrzebne)
	delete []shaderSource;

	//Pobierz log błędów kompilacji i wyświetl
	int infologLength = 0;
	int charsWritten  = 0;
	char *infoLog;

	glGetShaderiv(shader, GL_INFO_LOG_LENGTH,&infologLength);

	if (infologLength > 1) {
		infoLog = new char[infologLength];
		glGetShaderInfoLog(shader, infologLength, &charsWritten, infoLog);
		printf("%s\n",infoLog);
		delete []infoLog;
	}

	//Zwróć uchwyt wygenerowanego shadera
	return shader;
}

Shader::Shader(const char* vertexShaderFile,const char* geometryShaderFile,const char* fragmentShaderFile) {
	//Wczytaj vertex shader
	if (vertexShaderFile == NULL) vertexShader=0;
	else vertexShader=loadShader(GL_VERTEX_SHADER,vertexShaderFile);

	//Wczytaj geometry shader
	if (geometryShaderFile == NULL) geometryShader=0;
	else geometryShader=loadShader(GL_GEOMETRY_SHADER,geometryShaderFile);

	//Wczytaj fragment shader
	if (fragmentShaderFile == NULL) fragmentShader=0;
	else fragmentShader=loadShader(GL_FRAGMENT_SHADER,fragmentShaderFile);

	//Wygeneruj uchwyt programu cieniującego
	shaderProgram=glCreateProgram();

	//Podłącz do niego shadery i zlinkuj program
	if (vertexShader) glAttachShader(shaderProgram,vertexShader);
	if (fragmentShader) glAttachShader(shaderProgram,fragmentShader);
	if (geometryShader) glAttachShader(shaderProgram,geometryShader);
	glLinkProgram(shaderProgram);

	//Pobierz log błędów linkowania i wyświetl
	int infologLength = 0;
	int charsWritten  = 0;
	char *infoLog;

	glGetProgramiv(shaderProgram, GL_INFO_LOG_LENGTH,&infologLength);

	if (infologLength > 1)
	{
		infoLog = new char[infologLength];
		glGetProgramInfoLog(shaderProgram, infologLength, &charsWritten, infoLog);
		printf("%s\n",infoLog);
		delete []infoLog;
	}

	// printf("Shader program created \n");
}
Shader::~Shader() {
	//Odłącz shadery od programu
	glDetachShader(shaderProgram, vertexShader);
	if (geometryShader!=0) glDetachShader(shaderProgram, geometryShader);
	glDetachShader(shaderProgram, fragmentShader);

	//Wykasuj shadery
	glDeleteShader(vertexShader);
	if (geometryShader!=0) glDeleteShader(geometryShader);
	glDeleteShader(fragmentShader);

	//Wykasuj program
	glDeleteProgram(shaderProgram);
}


//Włącz używanie programu cieniującego reprezentowanego przez aktualny obiekt
void Shader::use() {
	glUseProgram(shaderProgram);
}

//Pobierz numer slotu odpowiadającego zmiennej jednorodnej o nazwie variableName
GLuint Shader::u(const char* variableName) {
	return glGetUniformLocation(shaderProgram,variableName);
}

//Pobierz numer slotu odpowiadającego atrybutowi o nazwie variableName
GLuint Shader::a(const char* variableName) {
	return glGetAttribLocation(shaderProgram,variableName);
}



