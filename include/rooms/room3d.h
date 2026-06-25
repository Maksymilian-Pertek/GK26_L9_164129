#ifndef ROOM_3D_H
#define ROOM_3D_H

#include "models/objModel.h"
#include "nodes/node3d.h"
#include "materials.h"

class Room3D : public Node3D {
private:
    void ReadRoom3D(FILE *file);
    void GenerateRoom3D(int number);

    Models::ObjModel* CreateRoomModel(Material *material);
    void AddFloor(glm::vec3 start, glm::vec3 end, Models::ObjModel *model);
    void AddRoof(glm::vec3 start, glm::vec3 end, Models::ObjModel *model);
    void AddWall(glm::vec3 start, glm::vec3 end, Models::ObjModel *model);
    void AddLight(bool shadows, glm::vec3 pos, glm::vec4 color);
    
public:
    glm::vec3 exit_pos, exit_rot;

    Room3D(int number);
    Room3D(char* path);

    void Process(double delta);
};

#endif
