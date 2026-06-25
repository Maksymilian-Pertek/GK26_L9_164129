#ifndef FREE_CAMERA_3D
#define FREE_CAMERA_3D

#include "nodes/node3d.h"

class FreeCamera3D : public Node3D {
private:

public:
    float movement_speed;
    float mouse_seistivity;
    bool sprint;
    bool precision;

    FreeCamera3D();
    ~FreeCamera3D();

protected:
    virtual void process(double delta_time);
    virtual bool handleInput(int key, int scancode, int action, int mods);
    virtual bool handleMouseDelta(double xdelta, double ydelta);
};

#endif
