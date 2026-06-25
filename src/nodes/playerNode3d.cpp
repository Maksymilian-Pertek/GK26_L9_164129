
#include "nodes/playerNode3d.h"
#include "main_file.h"
#include "inputs.h"

PlayerNode3D::PlayerNode3D() {
	name = "player";
	player_height = 1.85f;
	player_radius = 0.25f;

	velocity = vec3zero;
    running = false;
    walking_speed = 3.5f;
    walking_accel = 14.0f;
    running_min_speed = 7.0f;
    running_max_speed = 10.5f;
    running_accel = 28.0f;
	decceleration = 35.0f;
	running_scale = 0.0f;
    running_in_damp = 4.0f;
    running_out_damp = 4.0f;
    
    camera = new Node3D();
	camera->setParent(this);
	camera_pitch = 0.0f;
	camera_roll = 0.0f;
    eye_height = 1.65f;
	camera->transform.set_position(glm::vec3(0.0f, eye_height, 0.0f));
	camera->transform.set_euler(vec3zero);
    mouse_seistivity = 0.1f;

    bob_progress = 0.0f;
    walking_bob_speed = 5.0f;
    running_bob_min_speed = 7.5f;
    running_bob_max_speed = 10.0f;
    bob_height = 0.15f;
    bob_angle = 3.0f;
    bob_scale = 0.0f;
    bob_in_damp = 2.5f;
    bob_out_damp = 5.0f;
}
PlayerNode3D::~PlayerNode3D() {}

void PlayerNode3D::process(double delta_time) {
	glm::mat3 basis = transform.get_basis();
	glm::vec3 pos = transform.get_position();

	glm::vec3 move;
	if (cursor == GLFW_CURSOR_NORMAL) move = vec3zero;
	else move = glm::vec3(
		key_axis(GLFW_KEY_D, GLFW_KEY_A), 0.0f,
		key_axis(GLFW_KEY_S, GLFW_KEY_W)
	);

	float accel;
	if (move != vec3zero) {
		float bob_speed;
		bob_scale = exp_lerp(bob_scale, 1.0f, bob_in_damp * delta_time);

		move = glm::normalize(move);
		if (running) {
			accel = running_accel;
			running_scale = exp_lerp(running_scale, 1.0f, running_in_damp * delta_time);
			
			float speed = -glm::dot(move, vec3forward) / 2.0f + 0.5f;
			move *= running_min_speed + (running_max_speed - running_min_speed) * speed;
			bob_speed = running_bob_min_speed + (running_bob_max_speed - running_bob_min_speed) * speed;
		}
		else {
			accel = walking_accel;
			running_scale *= exp(-running_out_damp * delta_time);
			bob_speed = walking_bob_speed;
			move *= walking_speed;
		}
		bob_progress += bob_speed * delta_time;
		move = basis * move;
	}
	else {
		bob_scale *= exp(-bob_out_damp * delta_time);
		running_scale *= exp(-running_out_damp * delta_time);
		accel = decceleration;
	}
	accel *= delta_time;
	float falling = velocity.y;
	velocity.y = 0.0f;

	glm::vec3 diff = move - velocity;
	float length = glm::length(diff);
	if (length <= accel) velocity = move;
	else velocity += diff / length * accel;

	velocity.y = falling - 9.81f * delta_time;
	move = velocity * delta_time;
	Node3D* root = getRoot();
	if (root) root->propagateCollision(pos, pos + glm::vec3(0.0f, player_height, 0.0f), player_radius, move);
	pos += move;
	velocity = move * (1.0f / delta_time);
    transform.set_position(pos);

	float height = eye_height;
	if (bob_scale > 0.001f) {
		height += (abs(cos(bob_progress)) - 1.0f) * bob_scale * bob_height;
		camera_roll = sin(bob_progress) * bob_scale * bob_angle;
	}
	else {
		bob_progress = 0.0f;
		camera_roll = 0.0f;
	}
	camera->transform.set_position(glm::vec3(0.0f, height, 0.0f));
	camera_pitch = glm::clamp(camera_pitch, -90.0f, 90.0f);
	camera->transform.set_euler(glm::vec3(camera_pitch, 0.0f, camera_roll * running_scale));
}

bool PlayerNode3D::handleInput(int key, int scancode, int action, int mods) {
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
		running = action != GLFW_RELEASE;
		return true;
	
	default:
		return false;
	}
}

bool PlayerNode3D::handleMouseDelta(double xdelta, double ydelta) {
	if (cursor == GLFW_CURSOR_NORMAL) return false;
	camera_pitch -= ydelta * mouse_seistivity;
	
	glm::vec3 body = transform.get_euler();
	body.y -= xdelta * mouse_seistivity;
	body.y = fmod(body.y, 360.0f);
	transform.set_euler(body);
	return true;
}