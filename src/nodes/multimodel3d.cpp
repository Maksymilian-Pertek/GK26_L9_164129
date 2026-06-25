
// #include "nodes/multimodel3d.h"
// #include <glm/gtc/type_ptr.hpp>

// MultiModel3D::MultiModel3D() {
// 	shared = I;
// }
// MultiModel3D::~MultiModel3D() {}

// void MultiModel3D::render(glm::mat4 origin) {
//     if (!model) return;
//     if (!material) return;
// 	Shader *shader = material->shader;
// 	if (!shader) return;

// 	material->use(); // Aktywacja programu cieniującego
// 	if (!colors) glUniform4fv(shader->u("color"), 1, glm::value_ptr(color));
//     for (size_t i = 0; i < instance_count; i++) {
// 		glm::mat4 mat = origin * M * instances[i] * shared;
// 		if (colors) {
// 			glm::vec4 col = color;
// 			col *= colors[color_count == 0 ? i : i % color_count];
// 			glUniform4fv(shader->u("color"), 1, glm::value_ptr(col));
// 		}
// 		glUniformMatrix4fv(shader->u("M"), 1, false, glm::value_ptr(mat));
// 		model->drawSolid();
// 	}
	
// }