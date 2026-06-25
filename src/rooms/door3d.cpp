#include "rooms/door3d.h"
#include "models/objModel.h"
#include "materials.h"

#include "inputs.h"
#include "main_file.h"
#include <glm/gtc/matrix_transform.hpp>

float door_opening_damp = 5.0f;
float door_collision_treshold = 0.33f;
const glm::vec3 door_size = glm::vec3(1.4f, 1.12f, 0.2f);
Models::ObjModel *door_frame_mesh = new Models::ObjModel("models/door_frame.obj");
Models::ObjModel *door_mesh = new Models::ObjModel("models/door.obj");
Material *door_material;

void Door3D::initDoor3D() {
    door_frame_mesh->bindModel();
    door_mesh->bindModel();
    door_material = getMaterial("materials/door.mat");
}

Door3D::Door3D(float open) {
    name = "door_frame";
    is_player_in_range = false;
    open_progress = open_target = open;

	material = door_material;
	model = door_frame_mesh;

    collisions.push_back(new WallCollision3D(
        glm::vec3(-door_size.x, 0.0f, -door_size.z) / 2.0f,
        glm::vec3(0.0f, door_size.y, door_size.z)
    ));
    collisions.push_back(new WallCollision3D(
        glm::vec3(door_size.x, 0.0f, -door_size.z) / 2.0f,
        glm::vec3(0.0f, door_size.y, door_size.z)
    ));

    door = new Model3D();
    door->name = "door";
    door->material = material;
    door->model = door_mesh;

    glm::vec3 door_offset = glm::vec3(door_size.x, door_size.y, 0.0f) / 2.0f;
    door->M = glm::translate(I, -door_offset);
    door->setParent(this);
    update_door_progress();

    door->collisions.push_back(new WallCollision3D(
        glm::vec3(0.0f, door_size.y, 0.0f),
        glm::vec3(-door_size.x, -door_size.y, 0.0f)
    ));
    door->has_collision = true;
}

void Door3D::update_door_progress() {
    glm::mat4 pivot = glm::translate(I,
        glm::vec3(door_size.x, door_size.y, 0.0f) / 2.0f
    );

    glm::mat4 animation = glm::rotate(I,
        glm::radians(90.0f * open_progress),
        glm::vec3(0.0f, 1.0f, 0.0f)
    );

    door->transform.set_mat(pivot * animation);
    door->has_collision = std::abs(open_target - open_progress) <= door_collision_treshold;
}
bool Door3D::recalcuate_player_distance() {
    player_pos = player->getGlobalTransform()[3];
    player_pos = toLocal(player_pos);
    bool player_in_range = glm::distance(player_pos,
        glm::vec3(0.0f, door_size.y / 2.0f, 0.0f)
    ) <= glm::length(door_size) * 1.414f;
    bool result = is_player_in_range != player_in_range;
    is_player_in_range = player_in_range;
    return result;
}

void Door3D::open() {
    if (is_locked) return;
    open_target = player_pos.z < 0.0f ? 1.0f : -1.0f;
    if (opened_callback) {
        opened_callback(index);
        opened_callback = NULL;
    }
}
void Door3D::shut() {
    open_progress = open_target = 0.0f;
    update_door_progress();
}
void Door3D::close() { open_target = 0.0f; }
bool Door3D::is_open() { return open_target != 0.0f; }

void Door3D::process(double delta_time) {
    if (open_target != open_progress) {
        open_progress = exp_lerp(
            open_progress,
            open_target,
            door_opening_damp * delta_time
        );
        update_door_progress();
    }

    ;
    if (!recalcuate_player_distance()) return;
    if (!holding_open_key) return;
    if (!is_player_in_range) return;
    open();
}

bool Door3D::handleInput(int key, int scancode, int action, int mods) {
    switch (key) {
	case GLFW_KEY_E:
        bool pressed = action != GLFW_RELEASE;
        if (holding_open_key == pressed) break;

        holding_open_key = pressed;
		if (!holding_open_key) break;
        if (!is_player_in_range) break;
        if (is_open()) close(); else open();
        return true;
    }
    return false;
}