#include <string>

#include "core/gpu/mesh.h"
#include "utils/glm_utils.h"

namespace Obj2D
{
    // Creez un obiect, cu un colt dat, o lungime si o culoare
    Mesh* CreateSquare(const std::string &name, glm::vec3 bottomCorner, glm::vec2 length, glm::vec3 color, bool fill = false);

    Mesh* CreateGridPoints(const std::string& name, glm::vec3 leftBottomCorner, glm::vec2 length);

    Mesh* CreateSolidSquare(const std::string& name, glm::vec3 leftBottomCorner, glm::vec2 length);

    Mesh* CreateLauncher(const std::string& name, glm::vec3 bottomCorner, glm::vec2 length);

    Mesh* CreateCannon(const std::string& name, glm::vec3 bottomCorner, glm::vec2 length);

    Mesh* CreateBumper(const std::string& name, glm::vec3 bottomCorner, glm::vec2 length);

    Mesh* CreateArrow(const std::string& name, glm::vec3 leftBottomCorner, glm::vec2 length, glm::vec3 color);

    // Aici este zona unde se vor crea Mesh-uri pentru BREAKOUT

    Mesh* CreateCircle(const std::string& name, glm::vec3 center, float radius, glm::vec3 color);
}