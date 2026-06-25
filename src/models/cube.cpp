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

#include "models/cube.h"

namespace Models {
	#define vertSize (sizeof(glm::vec3) * vertexCount)
	#define normSize (sizeof(glm::vec3) * vertexCount)
	#define uvsSize (sizeof(glm::vec2) * vertexCount)
	#define colSize (sizeof(glm::vec4) * vertexCount)

	Cube cube;

	Cube::Cube() {
		vertices=CubeInternal::vertices;
		normals=CubeInternal::normals;
		vertexNormals=CubeInternal::vertexNormals;
		texCoords=CubeInternal::texCoords;
		colors=CubeInternal::colors;
		vertexCount=CubeInternal::vertexCount;
	}

	Cube::~Cube() {
	}

	void Cube::drawSolid(bool smooth) {
		unsigned int VAO;
		glGenVertexArrays(1, &VAO); 
		glBindVertexArray(VAO);
		
		unsigned int VBO[3];
		glGenBuffers(3, VBO);  
		
		glBindBuffer(GL_ARRAY_BUFFER, VBO[0]);
		glBufferData(GL_ARRAY_BUFFER, vertSize, vertices, GL_STATIC_DRAW);
		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, (void*)0);
		glEnableVertexAttribArray(0);

		glBindBuffer(GL_ARRAY_BUFFER, VBO[1]);
		glBufferData(GL_ARRAY_BUFFER, normSize, smooth ? vertexNormals : normals, GL_STATIC_DRAW);
		glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 0, (void*)0);
        glEnableVertexAttribArray(1);

		glBindBuffer(GL_ARRAY_BUFFER, VBO[2]);
		glBufferData(GL_ARRAY_BUFFER, uvsSize, texCoords, GL_STATIC_DRAW);
		glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 0, (void*)0);
        glEnableVertexAttribArray(2);

		// glBindBuffer(GL_ARRAY_BUFFER, VBO[3]);
		// glBufferData(GL_ARRAY_BUFFER, colSize, colors, GL_STATIC_DRAW);
		// glVertexAttribPointer(3, 4, GL_FLOAT, GL_FALSE, 0, (void*)0);
        // glEnableVertexAttribArray(3);

		glBindVertexArray(VAO);
        glDrawArrays(GL_TRIANGLES,0,vertexCount);

        glDisableVertexAttribArray(0);
        glDisableVertexAttribArray(1);
        glDisableVertexAttribArray(2);
        // glDisableVertexAttribArray(3);
	}

	namespace CubeInternal {
			unsigned int vertexCount=36;

			float vertices[]={
				1.0f,-1.0f,-1.0f,
				-1.0f, 1.0f,-1.0f,
				-1.0f,-1.0f,-1.0f,

				1.0f,-1.0f,-1.0f,
				1.0f, 1.0f,-1.0f,
				-1.0f, 1.0f,-1.0f,


				-1.0f,-1.0f, 1.0f,
				1.0f, 1.0f, 1.0f,
				1.0f,-1.0f, 1.0f,

				-1.0f,-1.0f, 1.0f,
				-1.0f, 1.0f, 1.0f,
				1.0f, 1.0f, 1.0f,

				1.0f,-1.0f, 1.0f,
				1.0f, 1.0f,-1.0f,
				1.0f,-1.0f,-1.0f,

				1.0f,-1.0f, 1.0f,
				1.0f, 1.0f, 1.0f,
				1.0f, 1.0f,-1.0f,

				-1.0f,-1.0f,-1.0f,
				-1.0f, 1.0f, 1.0f,
				-1.0f,-1.0f, 1.0f,

				-1.0f,-1.0f,-1.0f,
				-1.0f, 1.0f,-1.0f,
				-1.0f, 1.0f, 1.0f,

				-1.0f,-1.0f,-1.0f,
				1.0f,-1.0f, 1.0f,
				1.0f,-1.0f,-1.0f,

				-1.0f,-1.0f,-1.0f,
				-1.0f,-1.0f, 1.0f,
				1.0f,-1.0f, 1.0f,

				-1.0f, 1.0f, 1.0f,
				1.0f, 1.0f,-1.0f,
				1.0f, 1.0f, 1.0f,

				-1.0f, 1.0f, 1.0f,
				-1.0f, 1.0f,-1.0f,
				1.0f, 1.0f,-1.0f,

			};

			float colors[]={
				1.0f,0.0f,0.0f,1.0f,
				1.0f,0.0f,0.0f,1.0f,
				1.0f,0.0f,0.0f,1.0f,

				1.0f,0.0f,0.0f,1.0f,
				1.0f,0.0f,0.0f,1.0f,
				1.0f,0.0f,0.0f,1.0f,

				0.0f,1.0f,0.0f,1.0f,
				0.0f,1.0f,0.0f,1.0f,
				0.0f,1.0f,0.0f,1.0f,

				0.0f,1.0f,0.0f,1.0f,
				0.0f,1.0f,0.0f,1.0f,
				0.0f,1.0f,0.0f,1.0f,

				0.0f,0.0f,1.0f,1.0f,
				0.0f,0.0f,1.0f,1.0f,
				0.0f,0.0f,1.0f,1.0f,

				0.0f,0.0f,1.0f,1.0f,
				0.0f,0.0f,1.0f,1.0f,
				0.0f,0.0f,1.0f,1.0f,

				1.0f,1.0f,0.0f,1.0f,
				1.0f,1.0f,0.0f,1.0f,
				1.0f,1.0f,0.0f,1.0f,

				1.0f,1.0f,0.0f,1.0f,
				1.0f,1.0f,0.0f,1.0f,
				1.0f,1.0f,0.0f,1.0f,

				0.0f,1.0f,1.0f,1.0f,
				0.0f,1.0f,1.0f,1.0f,
				0.0f,1.0f,1.0f,1.0f,

				0.0f,1.0f,1.0f,1.0f,
				0.0f,1.0f,1.0f,1.0f,
				0.0f,1.0f,1.0f,1.0f,

				1.0f,1.0f,1.0f,1.0f,
				1.0f,1.0f,1.0f,1.0f,
				1.0f,1.0f,1.0f,1.0f,

				1.0f,1.0f,1.0f,1.0f,
				1.0f,1.0f,1.0f,1.0f,
				1.0f,1.0f,1.0f,1.0f,
			};

			float normals[]={
				0.0f, 0.0f,-1.0f,
				0.0f, 0.0f,-1.0f,
				0.0f, 0.0f,-1.0f,

				0.0f, 0.0f,-1.0f,
				0.0f, 0.0f,-1.0f,
				0.0f, 0.0f,-1.0f,

				0.0f, 0.0f, 1.0f,
				0.0f, 0.0f, 1.0f,
				0.0f, 0.0f, 1.0f,

				0.0f, 0.0f, 1.0f,
				0.0f, 0.0f, 1.0f,
				0.0f, 0.0f, 1.0f,

				1.0f, 0.0f, 0.0f,
				1.0f, 0.0f, 0.0f,
				1.0f, 0.0f, 0.0f,

				1.0f, 0.0f, 0.0f,
				1.0f, 0.0f, 0.0f,
				1.0f, 0.0f, 0.0f,

				-1.0f, 0.0f, 0.0f,
				-1.0f, 0.0f, 0.0f,
				-1.0f, 0.0f, 0.0f,

				-1.0f, 0.0f, 0.0f,
				-1.0f, 0.0f, 0.0f,
				-1.0f, 0.0f, 0.0f,

				0.0f,-1.0f, 0.0f,
				0.0f,-1.0f, 0.0f,
				0.0f,-1.0f, 0.0f,

				0.0f,-1.0f, 0.0f,
				0.0f,-1.0f, 0.0f,
				0.0f,-1.0f, 0.0f,

				0.0f, 1.0f, 0.0f,
				0.0f, 1.0f, 0.0f,
				0.0f, 1.0f, 0.0f,

				0.0f, 1.0f, 0.0f,
				0.0f, 1.0f, 0.0f,
				0.0f, 1.0f, 0.0f,
			};

			float vertexNormals[]={
				1.0f,-1.0f,-1.0f,
				-1.0f, 1.0f,-1.0f,
				-1.0f,-1.0f,-1.0f,

				1.0f,-1.0f,-1.0f,
				1.0f, 1.0f,-1.0f,
				-1.0f, 1.0f,-1.0f,


				-1.0f,-1.0f, 1.0f,
				1.0f, 1.0f, 1.0f,
				1.0f,-1.0f, 1.0f,

				-1.0f,-1.0f, 1.0f,
				-1.0f, 1.0f, 1.0f,
				1.0f, 1.0f, 1.0f,

				1.0f,-1.0f, 1.0f,
				1.0f, 1.0f,-1.0f,
				1.0f,-1.0f,-1.0f,

				1.0f,-1.0f, 1.0f,
				1.0f, 1.0f, 1.0f,
				1.0f, 1.0f,-1.0f,

				-1.0f,-1.0f,-1.0f,
				-1.0f, 1.0f, 1.0f,
				-1.0f,-1.0f, 1.0f,

				-1.0f,-1.0f,-1.0f,
				-1.0f, 1.0f,-1.0f,
				-1.0f, 1.0f, 1.0f,

				-1.0f,-1.0f,-1.0f,
				1.0f,-1.0f, 1.0f,
				1.0f,-1.0f,-1.0f,

				-1.0f,-1.0f,-1.0f,
				-1.0f,-1.0f, 1.0f,
				1.0f,-1.0f, 1.0f,

				-1.0f, 1.0f, 1.0f,
				1.0f, 1.0f,-1.0f,
				1.0f, 1.0f, 1.0f,

				-1.0f, 1.0f, 1.0f,
				-1.0f, 1.0f,-1.0f,
				1.0f, 1.0f,-1.0f,
			};

			float texCoords[]={
				1.0f,1.0f, 0.0f,0.0f, 0.0f,1.0f,
				1.0f,1.0f, 1.0f,0.0f, 0.0f,0.0f,

				1.0f,1.0f, 0.0f,0.0f, 0.0f,1.0f,
				1.0f,1.0f, 1.0f,0.0f, 0.0f,0.0f,

				1.0f,1.0f, 0.0f,0.0f, 0.0f,1.0f,
				1.0f,1.0f, 1.0f,0.0f, 0.0f,0.0f,

				1.0f,1.0f, 0.0f,0.0f, 0.0f,1.0f,
				1.0f,1.0f, 1.0f,0.0f, 0.0f,0.0f,

				1.0f,1.0f, 0.0f,0.0f, 0.0f,1.0f,
				1.0f,1.0f, 1.0f,0.0f, 0.0f,0.0f,

				1.0f,1.0f, 0.0f,0.0f, 0.0f,1.0f,
				1.0f,1.0f, 1.0f,0.0f, 0.0f,0.0f,
			};
	}
}
