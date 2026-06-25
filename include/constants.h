/*
Niniejszy program jest wolnym oprogramowaniem; możesz go
rozprowadzać dalej i / lub modyfikować na warunkach Powszechnej
Licencji Publicznej GNU, wydanej przez Fundację Wolnego
Oprogramowania - według wersji 2 tej Licencji lub(według twojego
wyboru) którejś z późniejszych wersji.

Niniejszy program rozpowszechniany jest z nadzieją, iż będzie on
użyteczny - jednak BEZ JAKIEJKOLWIEK GWARANCJI, nawet domyślnej
gwarancji PRZYDATNOŚCI HANDLOWEJ albo PRZYDATNOŚCI DO OKREŚLONYCH
ZASTOSOWAŃ.W celu uzyskania bliższych informacji sięgnij do
Powszechnej Licencji Publicznej GNU.

Z pewnością wraz z niniejszym programem otrzymałeś też egzemplarz
Powszechnej Licencji Publicznej GNU(GNU General Public License);
jeśli nie - napisz do Free Software Foundation, Inc., 59 Temple
Place, Fifth Floor, Boston, MA  02110 - 1301  USA
*/

#ifndef CONSTANTS_H
#define CONSTANTS_H

#include <glm/glm.hpp>

const float PI = 3.141592653589793f;
const float twoPI = PI * 2.0f;
const float halfPI = PI / 2.0f;

const glm::vec3 vec3zero = glm::vec3(0.0f);
const glm::vec3 vec3one = glm::vec3(1.0f);
const glm::vec3 vec3forward = glm::vec3(0.0f, 0.0f, 1.0f);

const glm::vec4 vec4zero = glm::vec4(0.0f);
const glm::vec4 vec4one = glm::vec4(1.0f);

const glm::mat4 I = glm::mat4(1.0f);

inline glm::vec3 operator*(glm::vec3 const & v, double const & s) {
    return glm::vec3(
        v.x * s,
        v.y * s,
        v.z * s
    );
}

enum DrawMode {
    DRAW_MODE_MAIN,
    DRAW_MODE_LIGHTS,
    DRAW_MODE_MATERIAL_ALL,
    DRAW_MODE_MATERIA_OPAQUE,
    DRAW_MODE_MATERIA_TRANSPARENT,
    DRAW_MODE_GEOMETRY_ALL,
    DRAW_MODE_GEOMETRY_OPAQUE,
    DRAW_MODE_GEOMETRY_TRANSPARENT
};

#define ACTIVATE(texture) (GL_TEXTURE0+texture)
#define ATTACHMENT(index) (GL_COLOR_ATTACHMENT0+index)

#endif
