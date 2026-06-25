
#include "nodes/freeCamera3d.h"
#include "inputs.h"

FreeCamera3D::FreeCamera3D() {}
FreeCamera3D::~FreeCamera3D() {}

void FreeCamera3D::process(double delta_time) {
	if (cursor == GLFW_CURSOR_NORMAL) return;
    glm::mat3 basis = transform.get_basis();
	glm::vec3 pos = transform.get_position();

	glm::vec3 move = glm::vec3(
		key_axis(GLFW_KEY_D, GLFW_KEY_A),
		0.0f,
		key_axis(GLFW_KEY_S, GLFW_KEY_W)
	);
	if (move != vec3zero) move = glm::normalize(move);

	move.y = key_axis(GLFW_KEY_E, GLFW_KEY_Q);
	move = basis * glm::vec4(move, 0.0f);

	float vertical = key_axis(GLFW_KEY_SPACE, GLFW_KEY_LEFT_CONTROL);
	if (vertical) move.y = vertical;

	move *= movement_speed;
	if (sprint) move *= 5.0f;

	pos += move * delta_time;
    transform.set_position(pos);
}

bool FreeCamera3D::handleInput(int key, int scancode, int action, int mods) {
	switch (key) {
	case GLFW_MOUSE_BUTTON_1:
		if (action != GLFW_PRESS) return false;
		if (cursor == GLFW_CURSOR_DISABLED) return false;
		set_cursor(GLFW_CURSOR_DISABLED);
		return true;

	case GLFW_KEY_ESCAPE:
		if (action != GLFW_PRESS) return false;
		if (cursor == GLFW_CURSOR_NORMAL)
			set_cursor(GLFW_CURSOR_DISABLED);
		else set_cursor(GLFW_CURSOR_NORMAL);
		return true;

	case GLFW_KEY_LEFT_SHIFT:
		sprint = action != GLFW_RELEASE;
		return true;

	case GLFW_KEY_LEFT_ALT:
		precision = action != GLFW_RELEASE;
		return true;
	
	default:
		return false;
	}
}

bool FreeCamera3D::handleMouseDelta(double xdelta, double ydelta) {
	if (cursor == GLFW_CURSOR_NORMAL) return false;
	glm::vec3 rot = transform.get_euler();

    float s = mouse_seistivity;
	if (precision) s /= 5.0f;

	rot.x -= ydelta * mouse_seistivity;
	rot.x = glm::clamp(rot.x, -90.0f, 90.0f);

	rot.y -= xdelta * mouse_seistivity;
	rot.y = fmod(rot.y, 360.0f);

	transform.set_euler(rot);
	return true;
}