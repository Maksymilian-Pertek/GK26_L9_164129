#ifndef PLAYER_NODE_3D
#define PLAYER_NODE_3D

#include "nodes/node3d.h"

class PlayerNode3D : public Node3D {
private:
    glm::vec3 velocity;
    bool running;

    Node3D *camera;
    float bob_scale;
    float bob_progress;
    float running_scale;
    float camera_roll;

public:
    float player_height;
    float player_radius;

    float walking_speed;
    float walking_accel;
    float running_min_speed;
    float running_max_speed;
    float running_accel;
    float running_in_damp;
    float running_out_damp;
    float decceleration;

    float eye_height;
    float camera_pitch;
    float mouse_seistivity;
    float walking_bob_speed;
    float running_bob_min_speed;
    float running_bob_max_speed;
    float bob_height;
    float bob_angle;
    float bob_in_damp;
    float bob_out_damp;

    PlayerNode3D();
    ~PlayerNode3D();

    Node3D* getCamera() { return camera; }

protected:
    virtual void process(double delta_time);
    virtual bool handleInput(int key, int scancode, int action, int mods);
    virtual bool handleMouseDelta(double xdelta, double ydelta);
};

#endif
