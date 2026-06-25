#include "rooms/room3d.h"
#include "nodes/model3d.h"
#include "nodes/light3d.h"

#include <string>
#include <cstdlib>

void Room3D::AddFloor(glm::vec3 start, glm::vec3 end, Models::ObjModel *model) {
    glm::vec3
    a = glm::vec3(
        std::max(start.x, end.x),
        std::min(start.y, end.y),
        std::min(start.z, end.z)
    ),
    d = glm::vec3(
        std::min(start.x, end.x),
        std::max(start.y, end.y),
        std::max(start.z, end.z)
    ),
    b = glm::vec3(d.x, a.y, a.z),
    c = glm::vec3(a.x, d.y, d.z);

    glm::vec2 uvs[4];
    uvs[0] = glm::vec2(a.x, a.z) / 3.0f;
    uvs[1] = glm::vec2(b.x, b.z) / 3.0f;
    uvs[2] = glm::vec2(c.x, c.z) / 3.0f;
    uvs[3] = glm::vec2(d.x, d.z) / 3.0f;
    glm::vec3 normal = glm::vec3(0.0f, 1.0f, 0.0f);

    model->pushFace(
        b, normal, uvs[1],
        d, normal, uvs[3],
        a, normal, uvs[0]
    );
    model->pushFace(
        a, normal, uvs[0],
        d, normal, uvs[3],
        c, normal, uvs[2]
    );

    glm::vec3 size = d - a;
    collisions.push_back(new FloorCollision3D(
        glm::vec3(std::min(a.x, d.x), (a.y + d.y) / 2.0f, std::min(a.z, d.z)),
        glm::vec2(std::abs(size.x), std::abs(size.z))
    ));
    has_collision = true;
}
void Room3D::AddRoof(glm::vec3 start, glm::vec3 end, Models::ObjModel *model) {
    glm::vec3
    a = glm::vec3(
        std::max(start.x, end.x),
        std::min(start.y, end.y),
        std::min(start.z, end.z)
    ),
    d = glm::vec3(
        std::min(start.x, end.x),
        std::max(start.y, end.y),
        std::max(start.z, end.z)
    ),
    b = glm::vec3(d.x, a.y, a.z),
    c = glm::vec3(a.x, d.y, d.z);

    glm::vec2 uvs[4];
    uvs[0] = glm::vec2(a.x, a.z) / 3.0f;
    uvs[1] = glm::vec2(b.x, b.z) / 3.0f;
    uvs[2] = glm::vec2(c.x, c.z) / 3.0f;
    uvs[3] = glm::vec2(d.x, d.z) / 3.0f;
    glm::vec3 normal = glm::vec3(0.0f, -1.0f, 0.0f);

    model->pushFace(
        a, normal, uvs[0],
        d, normal, uvs[3],
        b, normal, uvs[1]
    );
    model->pushFace(
        c, normal, uvs[2],
        d, normal, uvs[3],
        a, normal, uvs[0]
    );
}
void Room3D::AddWall(glm::vec3 a, glm::vec3 d, Models::ObjModel *model) {
    glm::vec3 b = glm::vec3(d.x, a.y, d.z);
    glm::vec3 c = glm::vec3(a.x, d.y, a.z);

    glm::vec2 uvs[4];
    uvs[0] = glm::vec2(a.x + a.z, a.y) / 3.0f;
    uvs[1] = glm::vec2(b.x + b.z, b.y) / 3.0f;
    uvs[2] = glm::vec2(c.x + c.z, c.y) / 3.0f;
    uvs[3] = glm::vec2(d.x + d.z, d.y) / 3.0f;
    glm::vec3 normal = glm::cross(glm::vec3(0.0f, 1.0f, 0.0f), d - a);

    model->pushFace(
        a, normal, uvs[0],
        d, normal, uvs[3],
        b, normal, uvs[1]
    );
    model->pushFace(
        c, normal, uvs[2],
        d, normal, uvs[3],
        a, normal, uvs[0]
    );

    collisions.push_back(
        new WallCollision3D(a, d - a)
    );
    has_collision = true;
}
void Room3D::AddLight(bool shadows, glm::vec3 pos, glm::vec4 color) {
    Light3D *light = new Light3D(shadows);
    light->transform.set_position(pos);
    light->light_color = color;
    light->getProjections();
    light->setParent(this);
    light->cacheGlobalTransform(light->getGlobalTransform());
    light->drawShadowMap(true);
}

void Room3D::ReadRoom3D(FILE *file) {
    std::vector<Models::ObjModel*> models;
    char lineHeader[128];
    while(1) {
        // read the first word of the line
        int res = fscanf(file, "%s", lineHeader);
        if (res == EOF) break; // EOF = End Of File. Quit the loop.
        // else : parse lineHeader
        
        if (lineHeader[0] == '#') fscanf(file, "%*[^\n]");
        else if (strcmp(lineHeader, "abort") == 0) break;
        else if (strcmp(lineHeader, "material") == 0) {
            char pathname[128];
            int matches = fscanf(file, "%s\n", pathname);
            if (matches < 1) continue;
            Material *material = getMaterial(pathname);
            models.push_back(CreateRoomModel(material));
        }
        else if (strcmp(lineHeader, "pack") == 0) {
            char packname[128]; char binary[33]; uint mask;
            int matches = fscanf(file, "%s %32[01]\n", packname, binary);
            if (matches < 1) continue;
            if (matches < 2) mask = ~0;
            else for (size_t i = 0; binary[i]; i++) {
                mask = (mask << 1) | (binary[i] - '0');
            }

            MaterialPack pack = getMaterialPack(packname);
            if (!pack) continue;
            for (size_t i = 0; i < pack.count; i++) {
                if (~mask & (1 << i)) continue;
                Material *material = pack.materials[i];
                models.push_back(CreateRoomModel(material));
            }
        }
        else if (strcmp(lineHeader, "model") == 0) {
            char pathname[128]; int id;
            int matches = fscanf(file, "%d %s\n", &id, pathname);
            if (matches < 2) continue;
            if (id < 0 || id >= models.size()) continue;
            models[id]->loadOBJ(pathname);
        }
        else if (strcmp(lineHeader, "transform") == 0) {
            int id; glm::vec3 pos, rot, scale;
            int matches = fscanf(file,
                "%d %f/%f/%f %f/%f/%f %f/%f/%f\n", &id,
                &pos.x, &pos.y, &pos.z,
                &rot.x, &rot.y, &rot.z,
                &scale.x, &scale.y, &scale.z
            );
            if (matches < 3) continue;
            if (matches < 6) rot = glm::vec3(0.0f);
            if (matches < 9) scale = glm::vec3(1.0);
            if (id < 0 || id >= models.size()) continue;
            getChild(id)->transform.set(pos, rot, scale);
        }
        else if (strcmp(lineHeader, "light") == 0) {
            int shadows = 0;
            glm::vec3 pos = glm::vec3(0.0f);
            glm::vec4 color = glm::vec4(1.0);
            glm::vec3 extent = glm::vec3(0.001f);
            int matches = fscanf(file,
                "%d %f/%f/%f %f %f/%f/%f %f/%f/%f\n",
                &shadows, &pos.x, &pos.y, &pos.z,
                &color.a, &color.r, &color.g, &color.b,
                &extent.x, &extent.y, &extent.z
            );
            if (matches < 5) continue;
            switch (matches) {
            case 6:
                color = glm::vec4(glm::vec3(color.r), color.a);
                break;

            case 7:
                color.b = 0.0f;
                break;

            case 9:
                extent = glm::vec3(extent.x);
                break;

            case 10:
                extent.z = extent.x;
                break;
            }
            AddLight(shadows, pos, color);
        }
        else if (strcmp(lineHeader, "floor") == 0) {
            glm::vec3 a, d; int id;
            int matches = fscanf(file,
                "%f/%f/%f %f/%f/%f %d\n",
                &a.x, &a.y, &a.z,
                &d.x, &d.y, &d.z,    
            &id);
            
            if (matches != 7) continue;
            if (id < 0 || id >= models.size()) continue;
            AddFloor(a, d, models[id]);
        }
        else if (strcmp(lineHeader, "roof") == 0) {
            glm::vec3 a, d; int id;
            int matches = fscanf(file,
                "%f/%f/%f %f/%f/%f %d\n",
                &a.x, &a.y, &a.z,
                &d.x, &d.y, &d.z,
            &id);

            if (matches != 7) continue;
            if (id < 0 || id >= models.size()) continue;
            AddRoof(a, d, models[id]);
        }
        else if (strcmp(lineHeader, "wall") == 0) {
            glm::vec3 a, d; int id;
            int matches = fscanf(file,
                "%f/%f/%f %f/%f/%f %d\n",
                &a.x, &a.y, &a.z,
                &d.x, &d.y, &d.z,
            &id);

            if (matches != 7) continue;
            if (id < 0 || id >= models.size()) continue;
            AddWall(a, d, models[id]);
        }
        else if (strcmp(lineHeader, "exit") == 0) {
            fscanf(file,
                "%f/%f/%f %f/%f/%f\n",
                &exit_pos.x, &exit_pos.y, &exit_pos.z,
                &exit_rot.x, &exit_rot.y, &exit_rot.z
            );
        }
    }

    for (size_t i = 0; i < models.size(); i++) models[i]->bindModel();
}
void Room3D::GenerateRoom3D(int number) {
    std::vector<Models::ObjModel*> models;
    MaterialPack pack = getMaterialPack("materials/packs/room_0-50.txt");
    for (size_t i = 0; i < pack.count; i++) {
        Material *material = pack.materials[i];
        models.push_back(CreateRoomModel(material));
    }

    std::vector<glm::vec3> left, right;
    glm::vec3 pos = glm::vec3(0.0f, 0.0f, 1.5f),
    direction = glm::vec3(0.0f, 0.0f, 3.0f),
    corner = glm::vec3(-1.5f, 0.0f, 1.5f),
    forward, two_less, one_less;

    const glm::vec3
    wall_height = glm::vec3(0.0f, 3.0f, 0.0f),
    door_height = glm::vec3(0.0f, 2.5f, 0.0f),
    light_height = glm::vec3(0.0f, 1.5f, 0.0f);
    glm::vec4 light_color = glm::vec4(1.0f, 1.0f, 1.0f, 2.4f);;

    right.push_back(direction);
    left.push_back(direction);
    AddFloor(pos - corner, pos + corner, models[0]);
    AddRoof(pos - corner + wall_height, pos + corner + wall_height, models[2]);

    int turn = 0, last_turn = 0, length;
    float rotation = 0.0f;

int segments = (rand() % 3) + 1;
while (segments) {
    length = (rand() % 4) + 2;
    forward = direction * length;
    one_less = direction * (length - 1);
    two_less = direction * (length - 2);

    pos += direction;
    AddFloor(pos - corner, pos + one_less + corner, models[0]);
    AddRoof(pos - corner + wall_height, pos + one_less + corner + wall_height, models[2]);
    right.push_back(forward);
    left.push_back(forward);

    switch (rand() % 20) {
    case 0:
        goto skip_light;

    case 1:
    case 2:
        light_color = glm::vec4(1.0f, 0.0f, 0.0f, 3.6f);
        break;
    
    case 3:
        light_color = glm::vec4(0.0f, 0.0f, 1.0f, 3.0f);
        break;
    
    case 4:
        light_color = glm::vec4(1.0f, 0.0f, 1.0f, 1.8f);
        break;
    
    default:
        light_color = glm::vec4(1.0f, 1.0f, 1.0f, 2.4f);
        break;
    }
    AddLight(true, pos + forward * 0.5f + light_height, light_color);
    skip_light:

    pos += one_less;
    segments--;
    if (segments <= 0) break; 
    turn = (rand() % 3) - 1;
    if (turn == last_turn) turn = 0;

    if ((rand() % 4) == 0) {
        Material *material = getMaterial("materials/skull.mat");
        models.push_back(CreateRoomModel(material));
        models[models.size()-1]->loadOBJ("./models/skull.obj");
        getChild(getChildCount()-1)->transform.set(
            pos + direction * 0.4f + glm::vec3((float)(rand() % 11) / 7.5f - 0.5f, 0.0f, 0.0f),
            glm::vec3(0.0f, rotation + (float)(rand() % 91) - 45.0f, 180.0f),
            glm::vec3(0.0125f, 0.0125f, 0.0125f)
        );
    }

    switch (turn) {
    case -1: // turn right
        last_turn = turn;
        right[right.size()-1] -= direction;
        corner = glm::vec3(-corner.z, 0.0f, corner.x);
        direction = glm::vec3(-direction.z, 0.0f, direction.x);
        left.push_back(direction);
        rotation -= 90.0f;
        break;

    case 1: // turn left
        last_turn = turn;
        left[left.size()-1] -= direction;
        corner = glm::vec3(corner.z, 0.0f, -corner.x);
        direction = glm::vec3(direction.z, 0.0f, -direction.x);
        right.push_back(direction);
        rotation += 90.0f;
        break;
    }
}

    AddWall(glm::vec3(1.5f, 0.0f, 0.04f), glm::vec3(0.75f, 3.0f, 0.04f), models[1]);
    AddWall(glm::vec3(0.75f, 2.5f, 0.04f), glm::vec3(-0.75f, 3.0f, 0.04f), models[1]);
    AddWall(glm::vec3(-0.75f, 0.0f, 0.04f), glm::vec3(-1.5f, 3.0f, 0.04f), models[1]);

    direction *= 0.5f;
    pos += direction;
    exit_pos = pos;
    exit_rot = glm::vec3(0.0f, rotation, 0.0f);

    direction = glm::vec3(direction.z, 0.0f, -direction.x);
    pos -= direction;
    direction *= 0.5f;

    AddWall(pos, pos + direction + wall_height, models[1]);
    pos += direction + door_height;
    AddWall(pos, pos + direction * 2.0f + wall_height - door_height, models[1]);
    pos += direction * 2.0f - door_height;
    AddWall(pos, pos + direction + wall_height, models[1]);

    pos = glm::vec3(-1.5f, 0.0f, 0.0f);
    size_t count = right.size();
    for (size_t i = 0; i < count; i++) {
        glm::vec3 end = pos + right[i];
        AddWall(pos, end + wall_height, models[1]);
        pos = end;
    }

    pos += direction * 4.0f;
    count = left.size();
    for (size_t i = count; i > 0; i--) {
        glm::vec3 end = pos - left[i-1];
        AddWall(pos, end + wall_height, models[1]);
        pos = end;
    }

    for (size_t i = 0; i < models.size(); i++) models[i]->bindModel();
}

Models::ObjModel* Room3D::CreateRoomModel(Material *material) {
    Model3D *model = new Model3D();
    Models::ObjModel *obj = new Models::ObjModel();
    model->name = "room_model";
    model->model = obj;
    model->material = material;
    model->setParent(this);
    return obj;
}

Room3D::Room3D(int number) {
    char path[128];
    snprintf(path, sizeof(path), "rooms/room%03d.txt", number);
    name = path;
    printf("%s\n", path);
    FILE *file = fopen(path, "r");
    if (file) ReadRoom3D(file);
    else GenerateRoom3D(number);
}
Room3D::Room3D(char* path) {
    printf("%s\n", path);
    FILE *file = fopen(path, "r");
    if (file) ReadRoom3D(file);
}