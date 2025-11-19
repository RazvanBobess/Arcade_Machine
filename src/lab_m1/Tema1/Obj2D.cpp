#include "Obj2D.h"

#include <vector>

#include "core/engine.h"
#include "utils/gl_utils.h"

Mesh* Obj2D::CreateSquare(
    const std::string& name,
    glm::vec3 leftBottomCorner,
    glm::vec2 length,
    glm::vec3 color,
    bool fill)
{
    glm::vec3 corner = leftBottomCorner;

    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner, color),
        VertexFormat(corner + glm::vec3(length.x, 0, 0), color),
        VertexFormat(corner + glm::vec3(length.x, length.y, 0), color),
        VertexFormat(corner + glm::vec3(0, length.y, 0), color)
    };

    Mesh* square = new Mesh(name);
    std::vector<unsigned int> indices = { 0, 1, 2, 3 };

    if (!fill) {
        square->SetDrawMode(GL_LINE_LOOP);
    }
    else {
        // Draw 2 triangles. Add the remaining 2 indices
        indices.push_back(0);
        indices.push_back(2);
    }

    square->InitFromData(vertices, indices);
    return square;
}

// Incerc sa creez un launcher

Mesh* Obj2D::CreateLauncher(
    const std::string& name,
    glm::vec3 bottomCorner,
    glm::vec2 length
    )
{
    glm::vec3 corner = bottomCorner;

    // variabila al carei nume nu mi-l pot explica, inseamna ceva

    float troopX = length.x / 6;
    float troopY = length.y / 6;

    // Culorile folosite pentru racheta + flacare

    glm::vec3 colorBody = glm::vec3(0.9f);
    glm::vec3 darkerColor = colorBody + glm::vec3(-0.5f);
    glm::vec3 colorFire = glm::vec3(1, 0.6f, 0);

    // o variabila care retine primul punct pentru flacare

	glm::vec3 flamePoint = corner + glm::vec3(0, -length.y, 0);

    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner, darkerColor),          // 0
        VertexFormat(corner + glm::vec3(0, length.y, 0), darkerColor),    // 1
        VertexFormat(corner + glm::vec3(length.x, 0, 0), darkerColor),    // 2
        VertexFormat(corner + glm::vec3(length.x, length.y, 0), darkerColor),   // 3
        VertexFormat(flamePoint, colorFire + glm::vec3(0, 0.4f, 0)),    // 4
        VertexFormat(flamePoint + glm::vec3(troopX, troopY, 0), colorFire + glm::vec3(0, 0.25f, 0)),
        VertexFormat(flamePoint + glm::vec3(troopX * 2, -troopY, 0), colorFire + glm::vec3(0, 0.4f, 0)),
        VertexFormat(flamePoint + glm::vec3(troopX * 3, 0, 0), colorFire + glm::vec3(0, 0.25f, 0)),
        VertexFormat(flamePoint + glm::vec3(troopX * 4, -troopY, 0), colorFire + glm::vec3(0, 0.4f, 0)),
        VertexFormat(flamePoint + glm::vec3(troopX * 5, troopY * 2, 0), colorFire + glm::vec3(0, 0.25f, 0)),
		VertexFormat(flamePoint + glm::vec3(troopX * 6, 0, 0), colorFire + glm::vec3(0, 0.4f, 0)),
        VertexFormat(corner, colorFire),    // 11
        VertexFormat(corner + glm::vec3(length.x, 0, 0), colorFire),  // 12
		VertexFormat(corner + glm::vec3(length.x / 2, length.y / 2, 0), colorBody)  //13
    };

    Mesh* launcher = new Mesh(name);
    std::vector<unsigned int> indices =
    {
        0, 2, 13,
        2, 3, 13,
        3, 1, 13,
        1, 0, 13,
        11, 4, 5,
        5, 12, 11,
        5, 6, 7,
        5, 7, 12,
        5, 12, 11,
        7, 8, 9,
        7, 9, 12,
        9, 10, 12
    };

	launcher->InitFromData(vertices, indices);
    return launcher;
}

// Desenez un cub solid

Mesh* Obj2D::CreateSolidSquare(
    const std::string& name,
    glm::vec3 leftBottomCorner,
    glm::vec2 length)
{
	glm::vec3 corner = leftBottomCorner;

    // Definire culoare pentru patrat

    glm::vec3 colorBody = glm::vec3(0.9f);
    glm::vec3 darkerColor = colorBody + glm::vec3(-0.5f);

    std::vector<VertexFormat> vertices =
    {
		VertexFormat(corner, darkerColor),
		VertexFormat(corner + glm::vec3(length.x / 2, length.y / 2, 0), colorBody),
		VertexFormat(corner + glm::vec3(length.x, 0, 0), darkerColor),
		VertexFormat(corner + glm::vec3(length.x, length.y, 0), darkerColor),
		VertexFormat(corner + glm::vec3(0, length.y, 0), darkerColor)
    };

	Mesh* solidSquare = new Mesh(name);
    std::vector<unsigned int> indices =
    {
        0, 1, 4,
        0, 2, 1,
        2, 3, 1,
        3, 4, 1
    };

	solidSquare->InitFromData(vertices, indices);
	return solidSquare;
}

// Acesta este tunul

Mesh* Obj2D::CreateCannon(
    const std::string& name,
    glm::vec3 bottomCorner,
    glm::vec2 length)
{
    // Culori folosite tun

    glm::vec3 colorBody = glm::vec3(0.9f);
    glm::vec3 darkerColor = colorBody + glm::vec3(-0.5f);
	glm::vec3 cannonColor = glm::vec3(0.2f, 0.2f, 0.2f);

    // Variabila random, cu un sens pe lume

    float troopX = length.x / 8;
    float troopY = length.y / 8;

    // Puncte utile pentru a desena tunul in sine

    glm::vec3 cannonBottom = bottomCorner + glm::vec3(troopX, length.y + length.y / 4, 0);
    glm::vec3 cannonTop = cannonBottom + glm::vec3(-troopX, 6 * length.y / 4, 0);

	glm::vec3 semiCircle = bottomCorner + glm::vec3(length.x / 2, length.y, 0.0f);

    // Puncte folosite pentru semicerc

    int points = 20;

    std::vector<VertexFormat> vertices =
    {
        VertexFormat(bottomCorner, darkerColor),
		VertexFormat(bottomCorner + glm::vec3(length.x / 2, length.y / 2, 0), colorBody),
		VertexFormat(bottomCorner + glm::vec3(length.x, 0, 0), darkerColor),
		VertexFormat(bottomCorner + glm::vec3(length.x, length.y, 0), darkerColor),
		VertexFormat(bottomCorner + glm::vec3(0, length.y, 0), darkerColor),
		VertexFormat(bottomCorner + glm::vec3(length.x / 2, length.y, 0), darkerColor),
		VertexFormat(cannonBottom, cannonColor),
        VertexFormat(cannonBottom + glm::vec3(length.x - 2 * troopX, 0, 0), cannonColor),
        VertexFormat(cannonBottom + glm::vec3(length.x - 2 * troopX, 6 * length.y / 4, 0), cannonColor + glm::vec3(0.2f)),
		VertexFormat(cannonBottom + glm::vec3(0, 6 * length.y / 4, 0), cannonColor + glm::vec3(0.2f)),
		VertexFormat(cannonTop, cannonColor),
		VertexFormat(cannonTop + glm::vec3(length.x, 0, 0), cannonColor),
		VertexFormat(cannonTop + glm::vec3(length.x, length.y / 4, 0), cannonColor + glm::vec3(0.2f)),
		VertexFormat(cannonTop + glm::vec3(0, length.y / 4, 0), cannonColor + glm::vec3(0.2f))        // 13
    };

    for (int i = 0; i < points + 1; i++) {
        float angle = i * M_PI / points;
		vertices.push_back(VertexFormat(glm::vec3(semiCircle.x + (length.x / 2) * cos(angle), semiCircle.y + (length.y / 2) * sin(angle), semiCircle.z), darkerColor));
    }

	Mesh* cannon = new Mesh(name);

    std::vector<unsigned int> indices =
    {
        0, 2, 1,
        2, 3, 1,
        1, 3, 4,
        0, 1, 4,
        6, 7, 8,
        8, 9, 6,
        10, 11, 12,
        12, 13, 10
    };

    for (int i = 14; i < 14 + points; i++) {
        indices.push_back(5);
        indices.push_back(i);
        indices.push_back(i + 1);
	}

	cannon->InitFromData(vertices, indices);
	return cannon;
}

// Acesta este vizorul rachetei

Mesh* Obj2D::CreateBumper(
    const std::string& name,
    glm::vec3 bottomCorner,
    glm::vec2 length)

{
	glm::vec3 semiCircle = bottomCorner + glm::vec3(length.x / 2, length.y, 0);

	// Numar de puncte pentru semicerc

    int points = 20;

    // Vectori pentru a colora cubul de start

    glm::vec3 colorBody = glm::vec3(0.9f);
    glm::vec3 darkerColor = colorBody + glm::vec3(-0.5f);
    glm::vec3 colorVisor = glm::vec3(0.5f, 0.8f, 1.f);

    std::vector<VertexFormat> vertices =
    {
		VertexFormat(bottomCorner, darkerColor),
		VertexFormat(bottomCorner + glm::vec3(length.x / 2, length.y / 2, 0), colorBody),
		VertexFormat(bottomCorner + glm::vec3(length.x, 0, 0), darkerColor),
		VertexFormat(bottomCorner + glm::vec3(length.x, length.y, 0), darkerColor),
		VertexFormat(bottomCorner + glm::vec3(0, length.y, 0), darkerColor),
        VertexFormat(semiCircle, colorVisor)    // 5
    };

    for (int i = 0; i <= points; i++) {
        float angle = i * M_PI / points;
        vertices.push_back(VertexFormat(glm::vec3(semiCircle.x + (3 * length.x / 2) * cos(angle), semiCircle.y + (length.y) * sin(angle), semiCircle.z), colorVisor + glm::vec3(sin(angle), sin(angle), 0)));
	}

    Mesh* visor = new Mesh(name);

    std::vector<unsigned int> indices =
    {
        0, 2, 1,
        2, 3, 1,
        3, 4, 1,
        4, 0, 1
    };

    for (int i = 6; i <= 25; i++) {
        indices.push_back(5);
        indices.push_back(i);
		indices.push_back(i + 1);
    }

	visor->InitFromData(vertices, indices);
	return visor;
}

Mesh* Obj2D::CreateGridPoints(
    const std::string& name,
    glm::vec3 leftBottomCorner,
    glm::vec2 length)
{
    glm::vec3 corner = leftBottomCorner;

    glm::vec3 color = glm::vec3(0.6f, 0.8f, 0.7f);

    std::vector<VertexFormat> vertices =
    {
        VertexFormat(corner, color),
        VertexFormat(corner + glm::vec3(length.x, 0, 0), color - glm::vec3(0.2f, 0.2f, 0)),
        VertexFormat(corner + glm::vec3(length.x, length.y, 0), color),
        VertexFormat(corner + glm::vec3(0, length.y, 0), color + glm::vec3(0.2f, 0.2f, 0))
    };

    Mesh* square = new Mesh(name);
    std::vector<unsigned int> indices =
    {
        0, 1, 2,
        0, 2, 3
    };

    square->InitFromData(vertices, indices);
    return square;
}

Mesh* Obj2D::CreateArrow(
    const std::string& name,
    glm::vec3 leftBottomCorner,
    glm::vec2 length,
    glm::vec3 color
)
{
    glm::vec3 corner = leftBottomCorner;

    std::vector<VertexFormat> vertices = 
    {
        VertexFormat(corner, color),
        VertexFormat(corner + glm::vec3(length.x / 2, length.y / 2, 0), color),
        VertexFormat(corner + glm::vec3(0, length.y, 0), color),
        VertexFormat(corner + glm::vec3(3 * length.x / 2, length.y / 2, 0), color)
    };

    Mesh* arrow = new Mesh(name);
    std::vector<unsigned int> indices =
    {
        0, 3, 1,
        1, 3, 2
    };

    arrow->InitFromData(vertices, indices);
    return arrow;
}

// Zona BREAKOUT

Mesh* Obj2D::CreateCircle(const std::string& name, 
    glm::vec3 center, 
    float radius, 
    glm::vec3 color)
{
    int points = 20;

    std::vector<VertexFormat> vertices;
    vertices.push_back(VertexFormat(center, color));

    for (int i = 0; i < points; i++) {
        float angle = 2 * M_PI * i / points;
        vertices.push_back(VertexFormat(glm::vec3(center.x + radius * cos(angle), center.y + radius * sin(angle), center.z), color));
    }

    Mesh* circle = new Mesh(name);

    std::vector<unsigned int>indices;

    for (int i = 1; i <= points; i++) {        
        indices.push_back(0);
        indices.push_back(i);

        if (i == points) {
            indices.push_back(1);
        }
        else {
            indices.push_back(i + 1);
        }
    }

    circle->InitFromData(vertices, indices);

    return circle;
}