#include "models/objModel.h"
#include "models/cube.h"
#include <OpenGL/gl3.h>

namespace Models {

    ObjModel::ObjModel(const char* path) {
        loadOBJ(path);
	}
	ObjModel::~ObjModel() {
        if (VAO) glDeleteVertexArrays(1, &VAO);
        if (VBO[0]) glDeleteVertexArrays(3, VBO);
    }

    bool ObjModel::loadOBJ(const char* path) {
        if (!path) return false;

        FILE *file = fopen(path, "r");
        if (file == NULL){
            printf("Impossible to open the file !\n");
            return false;
        }

		std::vector<u_int> vertexIndices, uvIndices, normalIndices;
        std::vector<glm::vec3> temp_vertices;
        std::vector<glm::vec3> temp_normals;
        std::vector<glm::vec2> temp_uvs;
        char lineHeader[128];
        while(1) {
            // read the first word of the line
            int res = fscanf(file, "%s", lineHeader);
            if (res == EOF) break; // EOF = End Of File. Quit the loop.
            // else : parse lineHeader

            if (strcmp(lineHeader, "v") == 0){
                glm::vec4 vertex;
                int matches = fscanf(file, "%f %f %f %f\n", &vertex.x, &vertex.y, &vertex.z, &vertex.w);
                // printf("Vertex[%d] found!\n", matches);
                temp_vertices.push_back(vertex);
            }
            else if (strcmp(lineHeader, "vt") == 0){
                glm::vec4 uv;
                int matches = fscanf(file, "%f %f %f %f\n", &uv.x, &uv.y, &uv.z, &uv.w);
                // printf("UV[%d] found!\n", matches);
                temp_uvs.push_back(uv);
            }
            else if (strcmp(lineHeader, "vn") == 0){
                glm::vec4 normal;
                int matches = fscanf(file, "%f %f %f %f\n", &normal.x, &normal.y, &normal.z, &normal.w);
                // printf("Normal[%d] found!\n", matches);
                temp_normals.push_back(normal);
            }
            else if (strcmp(lineHeader, "f") == 0){
                u_int vertexIndex[4], uvIndex[4], normalIndex[4];
                int matches = fscanf(file, "%d/%d/%d %d/%d/%d %d/%d/%d %d/%d/%d\n",
                    &vertexIndex[0], &uvIndex[0], &normalIndex[0],
                    &vertexIndex[1], &uvIndex[1], &normalIndex[1],
                    &vertexIndex[2], &uvIndex[2], &normalIndex[2],
                    &vertexIndex[3], &uvIndex[3], &normalIndex[3]
                ) / 3;
                
                if (matches < 3) continue;
                Models::VertData verts[4];
                for (size_t i = 0; i < matches; i++) {
                    verts[i].position = temp_vertices[vertexIndex[i]-1];
                    verts[i].normal = temp_normals[normalIndex[i]-1];
                    verts[i].uv = temp_uvs[uvIndex[i]-1];
                    verts[i].uv.y *= -1;
                }
                pushFace(verts[0], verts[1], verts[2]);
                
                if (matches < 4) continue;
                pushFace(verts[0], verts[2], verts[3]);
            }
        }
        return true;
    }
	

    
    void ObjModel::pushVert(glm::vec3 vert, glm::vec3 normal, glm::vec2 uv, glm::vec3 tangent) {
        vertices.push_back(vert);
        normals.push_back(normal);
        tangents.push_back(tangent);
        uvs.push_back(uv);
    }
    void ObjModel::pushFace(
        glm::vec3 vert0, glm::vec3 normal0, glm::vec2 uv0,
        glm::vec3 vert1, glm::vec3 normal1, glm::vec2 uv1,
        glm::vec3 vert2, glm::vec3 normal2, glm::vec2 uv2
    ) {
        normal0 = glm::normalize(normal0);
        normal1 = glm::normalize(normal1);
        normal2 = glm::normalize(normal2);

        glm::vec3 edge0 = vert1 - vert0;
        glm::vec3 edge1 = vert2 - vert1;
        glm::vec3 edge2 = vert0 - vert2;

        glm::vec2 delta0 = uv1 - uv0;
        glm::vec2 delta1 = uv2 - uv1;
        glm::vec2 delta2 = uv0 - uv2;

        float r1 = 1.0f / (delta0.y * delta2.x - delta0.x * delta2.y);
        float r2 = 1.0f / (delta1.y * delta0.x - delta1.x * delta0.y);
        float r3 = 1.0f / (delta2.y * delta1.x - delta2.x * delta1.y);

        glm::vec3 tangent0 = (edge2 * delta0.y - edge0 * delta2.y) * r1;
        glm::vec3 tangent1 = (edge0 * delta1.y - edge1 * delta0.y) * r2;
        glm::vec3 tangent2 = (edge1 * delta2.y - edge2 * delta1.y) * r3;

        tangent0 = glm::normalize(tangent0 - normal0 * glm::dot(normal0, tangent0));
        tangent1 = glm::normalize(tangent1 - normal1 * glm::dot(normal1, tangent1));
        tangent2 = glm::normalize(tangent2 - normal2 * glm::dot(normal2, tangent2));

        pushVert(vert0, normal0, uv0, tangent0);
        pushVert(vert1, normal1, uv1, tangent1);
        pushVert(vert2, normal2, uv2, tangent2);
    }
    void ObjModel::pushFace(VertData vert0, VertData vert1, VertData vert2) {
        pushFace(
            vert0.position, vert0.normal, vert0.uv,
            vert1.position, vert1.normal, vert1.uv,
            vert2.position, vert2.normal, vert2.uv
        );
    }
    void ObjModel::flushModel() {
        vertices.clear();
        normals.clear();
        uvs.clear();
        tangents.clear();
        bindModel();
    }



    void ObjModel::bindModel() {
		if (!VAO) glGenVertexArrays(1, &VAO);
		if (!VBO[0]) glGenBuffers(4, VBO);

        glBindVertexArray(VAO);

        glEnableVertexAttribArray(0);
        glEnableVertexAttribArray(1);
        glEnableVertexAttribArray(2);
        glEnableVertexAttribArray(3);
		
        glBindBuffer(GL_ARRAY_BUFFER, VBO[0]);
		glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(glm::vec3), &vertices[0], GL_STATIC_DRAW);
		glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 0, (void*)0);
        
		glBindBuffer(GL_ARRAY_BUFFER, VBO[1]);
		glBufferData(GL_ARRAY_BUFFER, normals.size() * sizeof(glm::vec3), &normals[0], GL_STATIC_DRAW);
		glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 0, (void*)0);
        
		glBindBuffer(GL_ARRAY_BUFFER, VBO[2]);
		glBufferData(GL_ARRAY_BUFFER, uvs.size() * sizeof(glm::vec2), &uvs[0], GL_STATIC_DRAW);
		glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 0, (void*)0);
        
		glBindBuffer(GL_ARRAY_BUFFER, VBO[3]);
		glBufferData(GL_ARRAY_BUFFER, tangents.size() * sizeof(glm::vec3), &tangents[0], GL_STATIC_DRAW);
		glVertexAttribPointer(3, 3, GL_FLOAT, GL_FALSE, 0, (void*)0);
    }
    void ObjModel::drawSolid(bool smooth) {
        glBindVertexArray(VAO);

        // glEnableVertexAttribArray(0);
        // glEnableVertexAttribArray(1);
        // glEnableVertexAttribArray(2);
        // glEnableVertexAttribArray(3);
        
        glDrawArrays(GL_TRIANGLES,0,vertices.size());

        // glDisableVertexAttribArray(0);
        // glDisableVertexAttribArray(1);
        // glDisableVertexAttribArray(2);
        // glDisableVertexAttribArray(3);
	}
}