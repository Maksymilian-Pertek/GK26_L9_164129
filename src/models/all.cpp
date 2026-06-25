
#include "nodes/all.h"
#include "models/all.h"

#include <glm/glm.hpp>
#include <glm/gtc/type_ptr.hpp>
#include <glm/gtc/matrix_transform.hpp>

// Node3D* instantaite_claw(size_t fingers, size_t segments, glm::mat4 *joint) {
//     Node3D *claw = new Node3D();
//     claw->setLocalTransform(
// 		glm::rotate(I,
// 			glm::radians(180.0f / fingers),
// 			glm::vec3(0,1,0)
// 		)
// 	);
// 	claw->variant_count = 4;
// 	claw->variants = new glm::mat4[4];
// 	glm::mat4 R = glm::rotate(I,
// 		glm::radians(0.0f),
// 		glm::vec3(1,0,0)
// 	);
// 	for (size_t i = 0; i < fingers; i++) {
// 		claw->variants[i] = glm::rotate(I,
// 			glm::radians(360.0f / fingers * i),
// 			glm::vec3(0,1,0)
// 		) * R;
// 	}
	
// 	glm::mat4 M = glm::translate(
// 		glm::scale(I, glm::vec3(0.5f,0.2f,1.0f)),
// 		glm::vec3(0.0f,-0.1f,1.0f)
// 	);
// 	glm::mat4 O = glm::translate(I, glm::vec3(0.0f,0.0f,2.0f));

// 	Node3D *finger[segments];
// 	if (segments > 0) {
//         Model3D *segment = new Model3D();
//         segment->shader = spLambert;
//         segment->model = &Models::cube;
//         segment->variant_count = 1;
//         segment->variants = joint;
//         segment->M = M;
// 		segment->setParent(claw);
// 		finger[0] = segment;
// 	}
// 	else return claw;
// 	for (size_t i = 1; i < segments; i++) {
//         Model3D *segment = new Model3D();
//         segment->shader = spLambert;
//         segment->model = &Models::cube;
//         segment->variant_count = 1;
//         segment->variants = joint;
//         segment->setLocalTransform(O);
//         segment->M = M;
// 		segment->setParent(finger[i-1]);
// 		finger[i] = segment;
// 	}
//     return claw;
// }

// MultiModel3D* instantiate_floor(size_t size, glm::vec4 first, glm::vec4 second) {
//     MultiModel3D *node = new MultiModel3D();
// 	node->shader = spConstant;
// 	node->model = &Models::cube;

// 	node->color = glm::vec4(1,1,1,1);
// 	node->color_count = 2;
// 	glm::vec4 *colors = new glm::vec4[2];
// 	colors[0] = first;
// 	colors[1] = second;
// 	node->colors = colors;
    
// 	node->shared = glm::scale(I, glm::vec3(0.5f,0.5f,0.5f));
// 	node->instance_count = size * size;
// 	glm::mat4 *instances = new glm::mat4[size * size];
// 	for (size_t x = 0; x < size; x++) {
// 		for (size_t y = 0; y < size; y++) {
// 			size_t i = y + size * x;
// 			instances[i] = glm::translate(
// 				I, glm::vec3(x,0,y)
// 			);
// 		}
// 		if (++x >= size) break;
// 		for (size_t y = 0; y < size; y++) {
// 			size_t i = y + size * x;
// 			instances[i] = glm::translate(
// 				I, glm::vec3(x,0,size-y-1)
// 			);
// 		}
// 	}
// 	node->instances = instances;
//     return node;
// }