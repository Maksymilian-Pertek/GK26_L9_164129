#ifndef OBJECT_MODEL_H
#define OBJECT_MODEL_H

//Cube model made out of triangles
//Contains arrays:
//vertices - vertex positions in homogenous coordinates
//normals - vertex normals in homogenous coordinates
//texCoords - texturing coordinates
//colors - vertex colors (rgba)
//Culling GL_CW
//TBN friendly

#include "models/model.h"

namespace Models {

	class ObjModel: public Model {
		private:
		std::vector<glm::vec3> vertices;
		std::vector<glm::vec3> normals;
		std::vector<glm::vec3> tangents;
		std::vector<glm::vec2> uvs;
		void pushVert(glm::vec3 vert, glm::vec3 normal, glm::vec2 uv, glm::vec3 tangent);

		u_int VAO;
		u_int VBO[4];

		public:
		ObjModel(const char* path = NULL);
		virtual ~ObjModel();

		bool loadOBJ(const char* path);
		void pushFace(
			glm::vec3 vert0, glm::vec3 normal0, glm::vec2 uv0,
			glm::vec3 vert1, glm::vec3 normal1, glm::vec2 uv1,
			glm::vec3 vert2, glm::vec3 normal2, glm::vec2 uv2
		);
		void pushFace(VertData vert0, VertData vert1, VertData vert2);
		void flushModel();
		void bindModel();

		virtual void drawSolid(bool smooth=false);
	};
}




#endif
