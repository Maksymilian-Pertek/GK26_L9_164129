#ifndef DOOR_3D_H
#define DOOR_3D_H

#include "nodes/model3d.h"

class Door3D : public Model3D {
private:
    float open_progress;
    glm::vec3 player_pos;
    bool is_player_in_range;
    bool holding_open_key;
    void update_door_progress();
    
public:
    Model3D *door;
    float open_target;
    bool is_locked;
    
    size_t index;
    void (*opened_callback)(size_t);

    Door3D(float open = 0.0f);

    void open();
    void shut();
    void close();
    bool is_open();
    bool recalcuate_player_distance();

    virtual void process(double delta_time);
    virtual bool handleInput(int key, int scancode, int action, int mods);

    static void initDoor3D();
};

#endif
