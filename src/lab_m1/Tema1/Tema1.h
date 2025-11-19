#include "components/simple_scene.h"
#include "components/text_renderer.h"

#define NOT_ALLOWED_VALUE -1
#define GRID_POINT 0
#define SOLID_SQUARE 1
#define LAUNCHER 2
#define CANNON 3
#define VISOR 4

#define COLOR_GREEN 0
#define COLOR_RED 1

namespace T1
{
    class Tema1 : public gfxc::SimpleScene
    {
    public:

        // Structura pentru a retine datele despre un obiect din scena

        struct SceneObject
        {
            Mesh* mesh;
            glm::vec2 position;
            glm::vec2 size;
        };

        struct GridSpace
        {
            Mesh* mesh;
            glm::vec2 size;
            glm::vec2 pos;
            int objectType;
            bool isOccupied;
        };

        struct Arrow
        {
            Mesh* mesh;
            glm::vec2 position;
            glm::vec2 size;
            glm::vec3 color;
            int colorIndex;
            bool isActive;
        };

        struct BreakoutBrick
        {
            Mesh* mesh;
            glm::vec2 pos;
            glm::vec2 size;
            int hitpoints;
            int TTL;
        };

        struct ActualCoor
        {
            glm::vec2 pos;
            glm::vec2 size;
        };

        struct ViewportSpace
        {
            ViewportSpace() : x(0), y(0), width(1), height(1) {}
            ViewportSpace(int x, int y, int width, int height)
                : x(x), y(y), width(width), height(height) {}
            int x, y, width, height;
        };

        struct LogicSpace
        {
            LogicSpace() : x(0), y(0), width(1), height(1) {}
            LogicSpace(float x, float y, float width, float height)
                : x(x), y(y), width(width), height(height) {}
            float x, y, width, height;
        };

    public:
        Tema1();
        ~Tema1();

        void Init() override;

    private:
        void FrameStart() override;
        void Update(float deltaTimeSeconds) override;
        void FrameEnd() override;

        void DrawScene1(glm::mat3 visMatrix);
        void DrawScene2(glm::mat3 visMatrix);
        void DrawObjects1(glm::mat3 visMatrix);
        void DrawObjects2(glm::mat3 visMatrix);
        void DrawText();
        void CheckBallMovement(float deltaTimeSeconds);
        void CheckBallBrickCollision();
        void CheckBallGridCollision();
        int GetNumberOfBricksUp();

        void OnInputUpdate(float deltaTime, int mods) override;
        void OnKeyPress(int key, int mods) override;
        void OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY) override;
        void OnMouseBtnPress(int mouseX, int mouseY, int button, int mods) override;
        void OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods) override;
        glm::vec2 ScreenToLogic(int mouseX, int mouseY);

        bool GetCellPos(int mouseX, int mouseY, int& row, int& col);
        bool ObjectFits(int row, int col, int objectType);
        bool GridConnex();

        glm::mat3 VisualizationTransf2D(const LogicSpace& logicSpace, const ViewportSpace& viewSpace);

        void SetViewportArea(const ViewportSpace& viewSpace, glm::vec3 colorColor = glm::vec3(0), bool clear = true);

    private:
        std::vector<SceneObject> SObj1;
        std::vector<SceneObject> SObj2;
        std::vector<SceneObject> components;
        std::vector<SceneObject> movableObjects;
        int selectedObj = -1;
        int rows, cols;
        bool isDragging = false;
        glm::vec2 offset;
        SceneObject draggedObj;

        std::vector<Arrow> arrows;

    protected:
        ViewportSpace viewSpace;
        LogicSpace logicSpace;
        LogicSpace shakeSpace;
        glm::mat3 visMatrix, modelMatrix;
        gfxc::TextRenderer* textRenderer;

        std::vector<std::vector<GridSpace>> grid;
        std::vector<std::vector<ActualCoor>> gridActualCoor;
        float length;
        float scaleFactor;
        int windowSelected;
        int numberOfPieces;

        bool isShaking;
        int shakeDuration;
        int shakeTime;

        int numberOfLives;
        bool resetedLives;
        int posX;
        int score;
        bool moveBall;

        float speed;
        int breakoutRows;
        int breakoutCols;
        std::vector<std::vector<BreakoutBrick>> bricks;
        std::vector<std::vector<int>> bricksHitpoints;
        float signX, signY;
    };
}