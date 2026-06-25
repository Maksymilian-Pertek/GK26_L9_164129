
#include "nodes/model3d.h"
#include "main_file.h"

#include <glm/gtc/type_ptr.hpp>
#include <algorithm>
#include <vector>

Model3D::Model3D(bool transp) : M(I) {
	if (transp) transparent_models.push_back(this);
	else opaque_models.push_back(this);
}
Model3D::~Model3D() {
	std::vector<Model3D*> *models;
	if (transparent) models = &transparent_models;
	else models = &opaque_models;

	models->erase(
	std::remove(
		models->begin(),
		models->end(),
		this
	), models->end());
}

std::vector<Model3D*> Model3D::opaque_models;
std::vector<Model3D*> Model3D::transparent_models;

bool Model3D::is_transparent() { return transparent; }
void Model3D::set_transparent(bool value) {
	if (transparent == value) return;

	std::vector<Model3D*> *models;
	if (transparent) models = &transparent_models;
	else models = &opaque_models;

	models->erase(
	std::remove(
		models->begin(),
		models->end(),
		this
	), models->end());

	if (value) transparent_models.push_back(this);
	else opaque_models.push_back(this);
	transparent = value;
}



void Model3D::drawMaterial(glm::mat4 to_world, Shader *shader) {
	if (!material) return;
	shader = material->use(shader); // Aktywacja programu cieniującego
	drawGeometry(to_world, shader);
}
void Model3D::drawGeometry(glm::mat4 to_world, Shader *shader) {
    if (!model || !shader) return;
	to_world = to_world * global * M;
	glUniformMatrix4fv(shader->u("M"), 1, false, glm::value_ptr(to_world));
	model->drawSolid();
}



float distance_to(glm::mat4 mat, glm::vec3 pos) {
	pos = glm::vec3(mat[3]) - pos;
	return pos.x*pos.x + pos.y*pos.y + pos.z*pos.z;
}
void Model3D::renderTransparent(glm::mat4 to_world, Shader *shader) {
	size_t count = transparent_models.size();
	if (count == 0) return;

	glm::vec3 from;
	if (camera) from = camera->transform.get_position();
	else from = vec3zero;
	stable_sort(
		transparent_models.begin(), transparent_models.end(),
		[&](Model3D* const& a, Model3D* const& b) {
			float dst0 = distance_to(a->global, from);
			float dst1 = distance_to(b->global, from);
			return (dst0 > dst1);
		}
	);
	for (size_t i = 0; i < count; i++) {
		transparent_models[i]->drawMaterial(to_world, shader);
	}
}
void Model3D::renderOpaque(glm::mat4 to_world, Shader *shader) {
	size_t count = opaque_models.size();
	for (size_t i = 0; i < count; i++) {
		opaque_models[i]->drawMaterial(to_world, shader);
	}
}
void Model3D::renderGeometry(glm::mat4 to_world, Shader *shader) {
	size_t count = opaque_models.size();
	for (size_t i = 0; i < count; i++) {
		opaque_models[i]->drawGeometry(to_world, shader);
	}
}