#include "lab_m1/Tema1/Tema1.h"

#include <vector>
#include <string>
#include <iostream>
#include <queue>

#include "lab_m1/Tema1/Obj2D.h"
#include "lab_m1/Tema1/Transform2D.h"

using namespace std;
using namespace T1;

Tema1::Tema1()
{
}

Tema1::~Tema1()
{
}

void Tema1::Init()
{
	// Setare camera
	auto camera = GetSceneCamera();
	camera->SetPosition(glm::vec3(0, 0, 50));
	camera->SetRotation(glm::vec3(0, 0, 0));
	camera->Update();

	GetCameraInput()->SetActive(false);

	logicSpace.x = 0;
	logicSpace.y = 0;
	logicSpace.width = 4;
	logicSpace.height = 2;

	shakeSpace = logicSpace;
	isShaking = false;
	shakeDuration = 20;
	shakeTime = 0;

	// Seteaza care fereastra este selectata initial

	windowSelected = 0;

	// EDITOR

	// Creez grid-ul unde vor fi plasate componentele rachetei

	rows = 8;
	cols = 16;

	grid.resize(rows, std::vector<GridSpace>(cols));

	// initializez numarul de componente care pot fi plasate in scena

	numberOfPieces = 10;

	// Creare patrat
	glm::vec3 corner = glm::vec3(0.001, 0.001, 0);
	length = 0.99f;
	scaleFactor = 0.16f;
	float gridScale = scaleFactor - 0.027f;

	glm::vec3 colorGreen = glm::vec3(0.f, 1.f, 0.f);
	glm::vec3 colorRed = glm::vec3(1.f, 0.f, 0.f);
	glm::vec3 colorBlue = glm::vec3(0.f, 0.f, 1.f);
	glm::vec3 colorYellow = glm::vec3(1.f, 1.f, 0.f);
	glm::vec3 colorPurple = glm::vec3(1.f, 0.f, 1.f);

	textRenderer = new gfxc::TextRenderer(window->props.selfDir, window->GetResolution().x, window->GetResolution().y);
	textRenderer->Load("../assets/fonts/Hack-Bold.ttf", 18);

	// Patrat care contine componentele rachetei - 0

	Mesh* square1 = Obj2D::CreateSquare("square1", corner, glm::vec2(length * 0.7f, length * 0.503f), glm::vec3(1, 0, 0), false);
	AddMeshToList(square1);

	SObj1.push_back({ square1, glm::vec2(0, 0), glm::vec2(length * 0.7f, length * 0.503f)});

	// Patrat pentru grid points - 1

	Mesh* square2 = Obj2D::CreateSquare("square2", corner, glm::vec2(length * 2.72f, length * 1.34f), glm::vec3(1, 0, 1), false);
	AddMeshToList(square2);

	SObj1.push_back({ square2, glm::vec2(0.999f, 0.1474f), glm::vec2(length * 2.72f, length * 1.34f)});

	// Grid points - 2

	Mesh* gridPoints = Obj2D::CreateGridPoints("gridPoints", corner, glm::vec2(length * gridScale, length * gridScale));
	AddMeshToList(gridPoints);

	SObj1.push_back({ gridPoints, glm::vec2(1.08f, 0.183f), glm::vec2(length * gridScale, length * gridScale)});

	// Patrate care verifica numara componentelor rachetei - 3

	Mesh* componentSqaure = Obj2D::CreateSquare("componentSquare", corner, glm::vec2(length * scaleFactor, length * scaleFactor), colorGreen, true);
	AddMeshToList(componentSqaure);

	SObj1.push_back({ componentSqaure, glm::vec2(0.97f, 1.72f), glm::vec2(length * scaleFactor, length * scaleFactor)});

	// Button pentru a incepe jocul, sub forma de sageata - 4

	Mesh* arrowStart1 = Obj2D::CreateArrow("arrow", corner, glm::vec2(scaleFactor * length, scaleFactor * length), colorGreen);
	AddMeshToList(arrowStart1);

	Mesh* arrowStart2 = Obj2D::CreateArrow("arrowRed", corner, glm::vec2(scaleFactor * length, scaleFactor * length), colorRed);
	AddMeshToList(arrowStart2);

	arrows.push_back({ arrowStart1, glm::vec2(3.57f, 1.72f), glm::vec2(scaleFactor * length, scaleFactor * length), colorGreen, COLOR_GREEN, false });
	arrows.push_back({ arrowStart2, glm::vec2(3.57f, 1.72f), glm::vec2(scaleFactor * length, scaleFactor * length), colorRed, COLOR_RED, false });

	// Componentele rachetei
	
	// Cub solid - 5
	
	Mesh* solidSq1 = Obj2D::CreateSolidSquare("solidSq1", corner, glm::vec2(length * scaleFactor, length * scaleFactor));
	AddMeshToList(solidSq1);
	
	components.push_back({ solidSq1, glm::vec2(0.28f, 0.67f), glm::vec2(length * scaleFactor, length * scaleFactor)});
	
	// Launcher - 6

	Mesh* launcher1 = Obj2D::CreateLauncher("launcher1", corner, glm::vec2(length * scaleFactor, length * scaleFactor));
	AddMeshToList(launcher1);

	components.push_back({ launcher1, glm::vec2(0.28f, 0.22f), glm::vec2(length * scaleFactor, 2 * length * scaleFactor)});

	// Cannon - 7

	Mesh* cannon1 = Obj2D::CreateCannon("cannon1", corner, glm::vec2(length * scaleFactor, length * scaleFactor));
	AddMeshToList(cannon1);

	components.push_back({ cannon1, glm::vec2(0.28f, 1.01f), glm::vec2(length * scaleFactor, 3 * length * scaleFactor)});

	// Visor - 8

	Mesh* bumper1 = Obj2D::CreateBumper("bumper1", corner, glm::vec2(length * scaleFactor, length * scaleFactor));
	AddMeshToList(bumper1);

	components.push_back({ bumper1, glm::vec2(0.28f, 1.57f), glm::vec2(3 * length * scaleFactor, 2 * length * scaleFactor)});

	// Initializez grid-ul logic, cu fiecare componenta
	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < cols; j++) {
			grid[i][j].mesh = meshes["gridPoints"];
			grid[i][j].size = SObj1[2].size;
			grid[i][j].pos = glm::vec2(SObj1[2].position.x + j * (SObj1[2].size.x + 0.03f), SObj1[2].position.y + i * (SObj1[2].size.y + 0.03f));
			grid[i][j].objectType = GRID_POINT;
			grid[i][j].isOccupied = false; 
		}
	}

	// BREAKOUT

	// In aceasta zona incepe initializarea variabilelor pentru jocul BREAKOUT
	// Numai pentru windowSelected = 1
	// PS: mai trebuie sa adaug reguli de comportament pentru vieti si scor

	numberOfLives = 3;
	resetedLives = false;

	posX = 0;
	score = 0;

	signX = 1.f;
	signY = 1.f;

	breakoutRows = 5;
	breakoutCols = 10;

	speed = 1.f;

	// Aici am create obiecte de tip brick care vor fi folosite pentru scena 2, BREAKOUT

	Mesh* brick1 = Obj2D::CreateSquare("brick1", corner, glm::vec2(length * 0.33f, length * 0.1f), colorRed, true);
	AddMeshToList(brick1);

	SObj2.push_back({ brick1, glm::vec2(0.33f, 1.3f), glm::vec2(length * 0.33f, length * 0.1f)});

	Mesh* brick2 = Obj2D::CreateSquare("brick2", corner, glm::vec2(length * 0.33f, length * 0.1f), colorGreen, true);
	AddMeshToList(brick2);

	SObj2.push_back({ brick2, glm::vec2(0.33f, 1.3f), glm::vec2(length * 0.33f, length * 0.1f)});

	Mesh* brick3 = Obj2D::CreateSquare("brick3", corner, glm::vec2(length * 0.33f, length * 0.1f), colorBlue, true);
	AddMeshToList(brick3);

	SObj2.push_back({ brick3, glm::vec2(0.33f, 1.3f), glm::vec2(length * 0.33f, length * 0.1f)});

	Mesh* brick4 = Obj2D::CreateSquare("brick4", corner, glm::vec2(length * 0.33f, length * 0.1f), colorYellow, true);
	AddMeshToList(brick4);

	SObj2.push_back({ brick4, glm::vec2(0.33f, 1.3f), glm::vec2(length * 0.33f, length * 0.1f)});

	Mesh* brick5 = Obj2D::CreateSquare("brick5", corner, glm::vec2(length * 0.33f, length * 0.1f), colorPurple, true);
	AddMeshToList(brick5);

	SObj2.push_back({ brick5, glm::vec2(0.33f, 1.3f), glm::vec2(length * 0.33f, length * 0.1f)});

	// Aici am initializat matricele care retin
	// 1. bricksHitpoints - numarul maxim de lovituri pe care il poate suporta un brick
	// 2. bricks - matricea de brick-uri, fiecare brick este reprezentat de numarul de hitpoints

	bricksHitpoints.resize(breakoutRows, std::vector<int>(breakoutCols, 0));
	bricks.resize(breakoutRows, std::vector<BreakoutBrick>(breakoutCols));

	for (int i = 0; i < breakoutRows; i++) {
		for (int j = 0; j < breakoutCols; j++) {
			bricksHitpoints[i][j] = i + 1;	
		}
	}

	for (int i = 0; i < breakoutRows; i++) {
		for (int j = 0; j < breakoutCols; j++) {
			switch (bricksHitpoints[i][j]) {
				case 1:
					bricks[i][j].mesh = SObj2[0].mesh;
					break;
				case 2:
					bricks[i][j].mesh = SObj2[1].mesh;
					break;
				case 3:
					bricks[i][j].mesh = SObj2[2].mesh;
					break;
				case 4:
					bricks[i][j].mesh = SObj2[3].mesh;
					break;
				case 5:
					bricks[i][j].mesh = SObj2[4].mesh;
					break;
			}
			bricks[i][j].size = SObj2[0].size;
			bricks[i][j].pos = glm::vec2(SObj2[0].position.x + j * (SObj2[0].size.x + 0.008f), SObj2[0].position.y + i * (SObj2[0].size.y + 0.008f));
			bricks[i][j].hitpoints = bricksHitpoints[i][j];
			bricks[i][j].TTL = 50;
		}
	}

	gridActualCoor.resize(rows, std::vector<ActualCoor>(cols));

	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < cols; j++) {
			gridActualCoor[i][j].pos = grid[i][j].pos;
			gridActualCoor[i][j].size = grid[i][j].size;
		}
	}

	// Aici pun chenarul unde se vor situa toate obiectele importante de pe scene

	Mesh* borderlessSquare = Obj2D::CreateSquare("borderlessSquare", corner, glm::vec2(length * 3.376f, length * 1.846f), glm::vec3(1, 1, 1), false);
	AddMeshToList(borderlessSquare);

	SObj2.push_back({ borderlessSquare, glm::vec2(0.326f, 0.f), glm::vec2(length * 3.376f, length * 1.846f)});

	// Aici creez cercul pentru jocul BREAKOUT

	Mesh* circle = Obj2D::CreateCircle("circle", glm::vec3(0), 0.05f, glm::vec3(1, 1, 1));
	AddMeshToList(circle);

	movableObjects.push_back({ circle, glm::vec2(2.f, 0.5f), glm::vec2(0.1f, 0.1f)});

	moveBall = false;
}

glm::mat3 Tema1::VisualizationTransf2D(const LogicSpace& logicSpace, const ViewportSpace& viewSpace)
{
	float sx, sy, tx, ty;
	sx = viewSpace.width / logicSpace.width;
	sy = viewSpace.height / logicSpace.height;
	tx = viewSpace.x - sx * logicSpace.x;
	ty = viewSpace.y - sy * logicSpace.y;

	return glm::transpose(glm::mat3(
		sx, 0, tx,
		0, sy, ty,
		0, 0, 1
	));
}

void Tema1::SetViewportArea(const ViewportSpace& viewSpace, glm::vec3 colorColor, bool clear)
{
	glViewport(viewSpace.x, viewSpace.y, viewSpace.width, viewSpace.height);

	glEnable(GL_SCISSOR_TEST);
	glScissor(viewSpace.x, viewSpace.y, viewSpace.width, viewSpace.height);

	glClearColor(colorColor.r, colorColor.g, colorColor.b, 1);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glDisable(GL_SCISSOR_TEST);

	GetSceneCamera()->SetOrthographic((float)viewSpace.x, (float)(viewSpace.x + viewSpace.width), (float)viewSpace.y, (float)(viewSpace.y + viewSpace.height), 0.1f, 400);
	GetSceneCamera()->Update();
}

void Tema1::FrameStart()
{
	glClearColor(0, 0, 0, 1);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
}

void Tema1::Update(float deltaTimeSeconds)
{
	glm::ivec2 resolution = window->GetResolution();

	// Fereastra principala a jocului

	viewSpace = ViewportSpace(0, 0, resolution.x, resolution.y);
	SetViewportArea(viewSpace, glm::vec3(0), true);

	if (isShaking) {
		float progg = shakeTime / (float)shakeDuration;
		float intens = 0.02f * (1.f - progg);

		float offsetX = ((rand() % 100) / 100.f * 2 - 1) * intens;
		float offsetY = ((rand() % 100) / 100.f * 2 - 1) * intens;

		shakeSpace = logicSpace;
		shakeSpace.x += offsetX;
		shakeSpace.y += offsetY;
	} else {
		shakeSpace = logicSpace;
	}

	visMatrix = glm::mat3(1);
	visMatrix *= VisualizationTransf2D(shakeSpace, viewSpace);

	switch (windowSelected) {
		case 0:
			DrawObjects1(visMatrix);
			DrawScene1(visMatrix);
			break;
		case 1:
			DrawScene2(visMatrix);
			DrawObjects2(visMatrix);
			DrawText();
			break;
	}

	CheckBallMovement(deltaTimeSeconds);

	if (isShaking) {
		shakeTime += 1;
		if (shakeTime >= shakeDuration) {
			isShaking = false;
			shakeTime = 0;
		}
	}
}

void Tema1::FrameEnd()
{
}

void Tema1::DrawScene1(glm::mat3 visMatrix)
{
	// Creaza cele 4 patrate/chenare unde voi gasi bucatile din racheta

	for (int i = 0; i < 4; i++) {
		modelMatrix = visMatrix * Transform2D::Translate(SObj1[0].position.x, SObj1[0].position.y + i * SObj1[0].size.y);
		RenderMesh2D(meshes["square1"], shaders["VertexColor"], modelMatrix);
	}

	// Chenarul pentru a introduce componentele rachetei

	modelMatrix = visMatrix * Transform2D::Translate(SObj1[1].position.x, SObj1[1].position.y);
	RenderMesh2D(meshes["square2"], shaders["VertexColor"], modelMatrix);

	// Dimensiunea zonei unde se pot introduce componentele, initial se pun patratele numite gridPoints
	// Aceasta zona a fost hardcodata, nu am reusit sa o fac dinamica

	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < cols; j++) {
			switch (grid[i][j].objectType) {
				case NOT_ALLOWED_VALUE:
					grid[i][j].mesh = nullptr;
					grid[i][j].isOccupied = true;
					break;

				case GRID_POINT:
					grid[i][j].mesh = SObj1[2].mesh;
					break;

				case SOLID_SQUARE:
					grid[i][j].mesh = components[0].mesh;
					grid[i][j].isOccupied = true;
					break;

				case LAUNCHER:
					if (i - 1 < 0) {
						grid[i][j].mesh = SObj1[2].mesh;
						grid[i][j].objectType = GRID_POINT;
						grid[i][j].isOccupied = false;
						grid[i][j].pos = glm::vec2(SObj1[2].position.x + j * (SObj1[2].size.x + 0.03f), SObj1[2].position.y + i * (SObj1[2].size.y + 0.03f));
						break;
					}

					grid[i][j].mesh = components[1].mesh;

					for (int k = i - 1; k >= 0; k--) {
						grid[k][j].mesh = nullptr;
						grid[k][j].objectType = NOT_ALLOWED_VALUE;
						grid[k][j].isOccupied = true;
					}
					break;

				case CANNON:
					if ((i + 2 >= rows) || (i + 1 >= rows)) {
						grid[i][j].mesh = SObj1[2].mesh;
						grid[i][j].objectType = GRID_POINT;
						grid[i][j].isOccupied = false;
						grid[i][j].pos = glm::vec2(SObj1[2].position.x + j * (SObj1[2].size.x + 0.03f), SObj1[2].position.y + i * (SObj1[2].size.y + 0.03f));
						break;
					}

					grid[i][j].mesh = components[2].mesh;

					for (int k = i + 1; k < rows; k++) {
						grid[k][j].mesh = nullptr;
						grid[k][j].objectType = NOT_ALLOWED_VALUE;
						grid[k][j].isOccupied = true;
					}
					break;

				case VISOR:
					if (j - 1 < 0 || j + 1 >= cols || i + 1 >= rows)
					{
						grid[i][j].mesh = SObj1[2].mesh;
						grid[i][j].objectType = GRID_POINT;
						grid[i][j].isOccupied = false;
						grid[i][j].pos = glm::vec2(SObj1[2].position.x + j * (SObj1[2].size.x + 0.03f), SObj1[2].position.y + i * (SObj1[2].size.y + 0.03f));
						break;
					}

					grid[i][j].mesh = components[3].mesh;

					for (int l = i + 1; l < rows; l++) {
						for (int k = j - 1; k <= j + 1; k++) {
							if (k >= 0 && k < cols && l < rows) {
								grid[l][k].mesh = nullptr;
								grid[l][k].objectType = NOT_ALLOWED_VALUE;
								grid[l][k].isOccupied = true;
							}
						}	
					}

					break;
			}

			modelMatrix = visMatrix * Transform2D::Translate(grid[i][j].pos.x, grid[i][j].pos.y);
			RenderMesh2D(grid[i][j].mesh, shaders["VertexColor"], modelMatrix);
		}
	}

	if (numberOfPieces == 10 || !GridConnex()) {
		modelMatrix = visMatrix * Transform2D::Translate(arrows[1].position.x, arrows[1].position.y);
		RenderMesh2D(arrows[1].mesh, shaders["VertexColor"], modelMatrix);
		arrows[0].isActive = false;
		arrows[1].isActive = true;
	}
	else {
		modelMatrix = visMatrix * Transform2D::Translate(arrows[0].position.x, arrows[0].position.y);
		RenderMesh2D(arrows[0].mesh, shaders["VertexColor"], modelMatrix);
		arrows[0].isActive = true;
		arrows[1].isActive = false;
	}

	// Desenez patratele care verifica numarul de componente puse pe grid
	modelMatrix = visMatrix * Transform2D::Translate(SObj1[3].position.x, SObj1[3].position.y);

	if (numberOfPieces < 0) {
		numberOfPieces = 0;
	}

	for (int i = 0; i < numberOfPieces; i++) {
		RenderMesh2D(meshes["componentSquare"], shaders["VertexColor"], modelMatrix);
		modelMatrix *= Transform2D::Translate(SObj1[3].size.x + 0.11f, 0);
	}
}

void Tema1::DrawScene2(glm::mat3 visMatrix)
{
	modelMatrix = visMatrix * Transform2D::Translate(SObj2[5].position.x, SObj2[5].position.y);
	RenderMesh2D(meshes["borderlessSquare"], shaders["VertexColor"], modelMatrix);

	for (int i = 0; i < breakoutRows; i++) {
		for (int j = 0; j < breakoutCols; j++) {
			if (bricks[i][j].hitpoints > 0) {
				modelMatrix = visMatrix * Transform2D::Translate(bricks[i][j].pos.x, bricks[i][j].pos.y);
				RenderMesh2D(bricks[i][j].mesh, shaders["VertexColor"], modelMatrix);
			}
		}
	}
}

void Tema1::CheckBallMovement(float deltaTimeSeconds)
{
	if (moveBall) {

		if (movableObjects[0].position.x + movableObjects[0].size.x / 2 >= SObj2[5].position.x + SObj2[5].size.x)
			signX = -1.0f;
		if (movableObjects[0].position.x - movableObjects[0].size.x / 2 <= SObj2[5].position.x)
			signX = 1.0f;
		if (movableObjects[0].position.y + movableObjects[0].size.y / 2 >= SObj2[5].position.y + SObj2[5].size.y)
			signY = -1.0f;
		if (movableObjects[0].position.y - movableObjects[0].size.y / 2 <= SObj2[5].position.y) {
			numberOfLives -= 1;
			moveBall = false;
			movableObjects[0].position = glm::vec2(2.f, 0.5f);
			signX = 1.0f;
			signY = 1.0f;
		}

		CheckBallBrickCollision();

		CheckBallGridCollision();

		movableObjects[0].position.x += signX * deltaTimeSeconds * speed;
		movableObjects[0].position.y += signY * deltaTimeSeconds * speed;
	}

}

void Tema1::CheckBallBrickCollision()
{
	bool found = false;
	int bestI = -1;
	int bestJ = -1;
	bool bIsHorizontal = false;
	float smallError = 0.0001f;
	float bestErr = 1e9f;

	for (int i = 0; i < breakoutRows; i++) {
		for (int j = 0; j < breakoutCols; j++) {
			bool hit = 0;

			if (bricks[i][j].hitpoints == 0) {
				bricks[i][j].mesh = nullptr;
				continue;
			}
			
			if (bricks[i][j].mesh == nullptr) {
				continue;
			}

			float movMaxX = movableObjects[0].position.x + movableObjects[0].size.x / 2;
			float movMinX = movableObjects[0].position.x - movableObjects[0].size.x / 2;
			float movMaxY = movableObjects[0].position.y + movableObjects[0].size.y / 2;
			float movMinY = movableObjects[0].position.y - movableObjects[0].size.y / 2;

			float brickMinX = bricks[i][j].pos.x;
			float brickMaxX = bricks[i][j].pos.x + bricks[i][j].size.x;
			float brickMinY = bricks[i][j].pos.y;
			float brickMaxY = bricks[i][j].pos.y + bricks[i][j].size.y;

			if (movMaxX < brickMinX || movMinX > brickMaxX ||
				movMinY > brickMaxY || movMaxY < brickMinY) {

				bricks[i][j].TTL += 1;
				continue;
			}

			float overLeft = fabs(movMaxX - brickMinX);
			float overRight = fabs(brickMaxX - movMinX);
			float overUp = fabs(brickMaxY - movMinY);
			float overDown = fabs(movMaxY - brickMinY);

			float overX = fmin(overLeft, overRight);
			float overY = fmin(overUp, overDown);

			bool isHorizontal = (overX < overY);
			float chosenErr;

			if (isHorizontal) {
				chosenErr = overX;
			} else {
				chosenErr = overY;
			}

			if (chosenErr + smallError < bestErr  && bricks[i][j].TTL >= 50) {
				bestErr = chosenErr;
				bestI = i;
				bestJ = j;
				bIsHorizontal = isHorizontal;
				found = true;
			} else {
				bricks[i][j].TTL += 1;
			}
		}
	}

	if (found) {
		if (bIsHorizontal) {
			signX *= -1.0f;

			float brickMinX = bricks[bestI][bestJ].pos.x;
			float brickMaxX = bricks[bestI][bestJ].pos.x + bricks[bestI][bestJ].size.x;
			float movHalf = movableObjects[0].size.x * 0.5f;

			if (movableObjects[0].position.x < (brickMinX + brickMaxX) / 2.f) {
				movableObjects[0].position.x = brickMinX - movHalf - smallError;
			} else {
				movableObjects[0].position.x = brickMaxX + movHalf + smallError;
			}
		} else {
			signY *= -1.0f;

			float brickMinY = bricks[bestI][bestJ].pos.y;
			float brickMaxY = bricks[bestI][bestJ].pos.y + bricks[bestI][bestJ].size.y;
			float movHalf = movableObjects[0].size.y * 0.5f;

			if (movableObjects[0].position.y < (brickMinY + brickMaxY) / 2.f) {
				movableObjects[0].position.y = brickMinY - movHalf - smallError;
			} else {
				movableObjects[0].position.y = brickMaxY + movHalf + smallError;
			}
		}

		isShaking = true;
		score += 10;
		bricks[bestI][bestJ].hitpoints -= 1;
		bricks[bestI][bestJ].TTL = 0;

		switch (bricks[bestI][bestJ].hitpoints) {
			case 4:
				bricks[bestI][bestJ].mesh = SObj2[3].mesh;
				break;
			case 3:
				bricks[bestI][bestJ].mesh = SObj2[2].mesh;
				break;
			case 2:
				bricks[bestI][bestJ].mesh = SObj2[1].mesh;
				break;
			case 1:
				bricks[bestI][bestJ].mesh = SObj2[0].mesh;
				break;
			case 0:
				bricks[bestI][bestJ].mesh = nullptr;
				break;
		}
	}
}

void Tema1::CheckBallGridCollision()
{
	int leftMostJ = 1e9f;
	int rightMostJ = -1;

	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < cols; j++) {
			if (grid[i][j].mesh == nullptr || grid[i][j].objectType == NOT_ALLOWED_VALUE)
				continue;

			if (j < leftMostJ) {
				leftMostJ = j;
			}

			if (j > rightMostJ) {
				rightMostJ = j;
			}
		}
	}

	int midJ = (leftMostJ + rightMostJ) / 2;

	bool foundCollision = false;
	float gridErr = 0.0015f;
	int gridBestI = -1;
	int gridBestJ = -1;
	bool gridIsHorizontal = false;
	float gridBestErr = 1e9f;

	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < cols; j++) {
			if (grid[i][j].mesh == nullptr)
				continue;
			
			if (grid[i][j].objectType == NOT_ALLOWED_VALUE)
				continue;

			float movMaxX = movableObjects[0].position.x + movableObjects[0].size.x / 2;
			float movMinX = movableObjects[0].position.x - movableObjects[0].size.x / 2;
			float movMaxY = movableObjects[0].position.y + movableObjects[0].size.y / 2;
			float movMinY = movableObjects[0].position.y - movableObjects[0].size.y / 2;

			float gridMinX = gridActualCoor[i][j].pos.x;
			float gridMaxX = gridActualCoor[i][j].pos.x + gridActualCoor[i][j].size.x;
			float gridMinY = gridActualCoor[i][j].pos.y;
			float gridMaxY = gridActualCoor[i][j].pos.y + gridActualCoor[i][j].size.y;

			if (movMaxX < gridMinX || movMinX > gridMaxX ||
				movMinY > gridMaxY || movMaxY < gridMinY) {
				continue;
			}

			float overLeft = fabs(movMaxX - gridMinX);
			float overRight = fabs(gridMaxX - movMinX);
			float overUp = fabs(gridMaxY - movMinY);
			float overDown = fabs(movMaxY - gridMinY);

			float overX = fmin(overLeft, overRight);
			float overY = fmin(overUp, overDown);

			bool isHorizontal = (overX < overY);
			float chosenErr;

			if (isHorizontal) {
				chosenErr = overX;
			}
			else {
				chosenErr = overY;
			}

			if (chosenErr + gridErr < gridBestErr) {
				gridBestErr = chosenErr;
				gridBestI = i;
				gridBestJ = j;
				gridIsHorizontal = isHorizontal;
				foundCollision = true;
			}
		}
	}

	float angle;

	if (foundCollision) {
		if (gridIsHorizontal) {
			float centerX = gridActualCoor[gridBestI][gridBestJ].pos.x + gridActualCoor[gridBestI][gridBestJ].size.x * 0.5f;
			float dx = movableObjects[0].position.x - centerX;
			float t = dx / (gridActualCoor[gridBestI][gridBestJ].size.x);

			t = glm::clamp(t, -1.f, 1.f);
			float maxAng = glm::radians(60.f); 

			angle = t * maxAng;

			signX = sin(angle);
			signY = -fabs(cos(angle));

			float gridMinX = gridActualCoor[gridBestI][gridBestJ].pos.x;
			float gridMaxX = gridActualCoor[gridBestI][gridBestJ].pos.x + gridActualCoor[gridBestI][gridBestJ].size.x;

			if (movableObjects[0].position.x < (gridMinX + gridMaxX) / 2.f) {
				movableObjects[0].position.x = gridMinX - movableObjects[0].size.x / 2 - gridErr;
			}
			else {
				movableObjects[0].position.x = gridMaxX + movableObjects[0].size.x / 2 + gridErr;
			}
		} else {
			float centerX = gridActualCoor[gridBestI][gridBestJ].pos.x + gridActualCoor[gridBestI][gridBestJ].size.x * 0.5f;
			float dx = movableObjects[0].position.x - centerX;
			float t = dx / (gridActualCoor[gridBestI][gridBestJ].size.x);

			t = glm::clamp(t, -1.f, 1.f);
			float maxAng = glm::radians(60.f);

			angle = t * maxAng;

			signX = -fabs(sin(angle));
			signY = cos(angle);

			float gridMinY = gridActualCoor[gridBestI][gridBestJ].pos.y;
			float gridMaxY = gridActualCoor[gridBestI][gridBestJ].pos.y + gridActualCoor[gridBestI][gridBestJ].size.y;

			if (movableObjects[0].position.y < (gridMinY + gridMaxY) / 2.f) {
				movableObjects[0].position.y = gridMinY - movableObjects[0].size.y / 2 - gridErr;
			}
			else {
				movableObjects[0].position.y = gridMaxY + movableObjects[0].size.y / 2 + gridErr;
			}
		}
	}
}

// Desenez patratele care verifica numarul de componente puse pe grid

void Tema1::DrawObjects1(glm::mat3 visMatrix)
{
	if (selectedObj != -1 && isDragging) {
		modelMatrix = visMatrix * Transform2D::Translate(draggedObj.position.x, draggedObj.position.y);
		RenderMesh2D(draggedObj.mesh, shaders["VertexColor"], modelMatrix);
	}

	for (int i = 0; i < 4; i++) {
		modelMatrix = visMatrix * Transform2D::Translate(components[i].position.x, components[i].position.y);
		RenderMesh2D(components[i].mesh, shaders["VertexColor"], modelMatrix);
	}
}

void Tema1::DrawObjects2(glm::mat3 visMatrix) 
{
	int firstI = -1.f;

	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < cols; j++) {
			switch (grid[i][j].objectType) {
				case NOT_ALLOWED_VALUE:
					grid[i][j].mesh = nullptr;
					grid[i][j].isOccupied = false;
					grid[i][j].size = glm::vec2(0);
					break;

				case GRID_POINT:
					grid[i][j].mesh = nullptr;
					grid[i][j].isOccupied = false;
					grid[i][j].size = glm::vec2(0);
					break;

				case SOLID_SQUARE:
					grid[i][j].mesh = components[0].mesh;
					grid[i][j].isOccupied = true;
					grid[i][j].size = components[0].size;
					break;

				case LAUNCHER:
					grid[i][j].mesh = components[1].mesh;
					grid[i][j].isOccupied = true;
					grid[i][j].size = components[1].size;
					break;

				case CANNON:
					grid[i][j].mesh = components[2].mesh;
					grid[i][j].isOccupied = true;
					grid[i][j].size = components[2].size;
					break;

				case VISOR:
					grid[i][j].mesh = components[3].mesh;
					grid[i][j].isOccupied = true;
					grid[i][j].size = components[3].size;
					break;
			}
			if (grid[i][j].mesh == nullptr)
				continue;

			if (firstI == -1)
				firstI = i;

			modelMatrix = visMatrix * Transform2D::Scale(scaleFactor * 4, scaleFactor * 4);
			modelMatrix *= Transform2D::Translate(grid[i][j].pos.x, grid[i][j].pos.y);
			modelMatrix *= Transform2D::Translate(0.9f, -firstI * length * scaleFactor);
			RenderMesh2D(grid[i][j].mesh, shaders["VertexColor"], modelMatrix);

			gridActualCoor[i][j].pos = glm::vec2(grid[i][j].pos.x * scaleFactor * 4 + 0.9f * 4 * scaleFactor, 
												 grid[i][j].pos.y * scaleFactor * 4 - firstI * length * scaleFactor * 4 * scaleFactor);

			if (grid[i][j].objectType == LAUNCHER) {
				gridActualCoor[i][j].size = glm::vec2(grid[i][j].size.x, grid[i][j].size.y / 2);
			}
			
			gridActualCoor[i][j].size = grid[i][j].size * (scaleFactor * 4);

		}
	}

	modelMatrix = visMatrix * Transform2D::Translate(movableObjects[0].position.x, movableObjects[0].position.y);
	RenderMesh2D(movableObjects[0].mesh, shaders["VertexColor"], modelMatrix);
}

void Tema1::DrawText() {
	textRenderer->RenderText("Lives: " + std::to_string(numberOfLives), 15, 20, 1, glm::vec3(1, 1, 1));
	textRenderer->RenderText("Score: " + std::to_string(score), window->GetResolution().x - 145, 20, 1, glm::vec3(1, 1, 1));

	if (numberOfLives <= 0) {
		textRenderer->RenderText("GAME OVER!", window->GetResolution().x / 2 - 75, window->GetResolution().y / 2, 2, glm::vec3(1, 0, 0));
		moveBall = false;
	}

	if (GetNumberOfBricksUp() == 0) {
		textRenderer->RenderText("YOU WIN!", window->GetResolution().x / 2 - 75, window->GetResolution().y / 2, 2, glm::vec3(0, 1, 0));
		moveBall = false;
	}
}

int Tema1::GetNumberOfBricksUp() {
	int count = 0;

	for (int i = 0; i < breakoutRows; i++) {
		for (int j = 0; j < breakoutCols; j++) {
			if (bricks[i][j].hitpoints > 0)
				count++;
		}
	}

	return count;
}

bool Tema1::GetCellPos(int mouseX, int mouseY, int& row, int& col) {
	glm::vec2 mouseLogic = ScreenToLogic(mouseX, mouseY);

	float cellGap = 0.03f;

	if (mouseLogic.x < grid[0][0].pos.x || mouseLogic.y < grid[0][0].pos.y)
		return false;
	
	if (mouseLogic.x > grid[0][cols - 1].pos.x + grid[0][cols - 1].size.x + 0.1f ||
		mouseLogic.y > grid[rows - 1][0].pos.y + grid[rows - 1][0].size.y + 0.1f)
		return false;

	float locX = mouseLogic.x - grid[0][0].pos.x;
	float locY = mouseLogic.y - grid[0][0].pos.y;

	col = (int)(locX / (grid[0][0].size.x + cellGap));
	row = (int)(locY / (grid[0][0].size.y + cellGap));

	float cellStartX = col * (grid[0][0].size.x + cellGap);
	float cellStartY = row * (grid[0][0].size.y + cellGap);

	bool insideX = (locX >= cellStartX) && (locX <= cellStartX + grid[0][0].size.x);
	bool insideY = (locY >= cellStartY) && (locY <= cellStartY + grid[0][0].size.y);

	return insideX && insideY;
}

bool Tema1::ObjectFits(int row, int col, int objectType) {
	switch (objectType) {
		case SOLID_SQUARE:
			return !grid[row][col].isOccupied;

		case LAUNCHER:
			return (!grid[row][col].isOccupied) && (row - 1 >= 0) && (!grid[row - 1][col].isOccupied);
		
		case CANNON:
			return (!grid[row][col].isOccupied) && (row + 2 < rows) && (row + 1 < rows) &&
				   (!grid[row + 1][col].isOccupied) && (!grid[row + 2][col].isOccupied);
		
		case VISOR:
			return (!grid[row][col].isOccupied) && (col - 1 >= 0) && (col + 1 < cols) && (row + 1 < rows) &&
				   (!grid[row + 1][col - 1].isOccupied) && (!grid[row + 1][col].isOccupied) && (!grid[row + 1][col + 1].isOccupied);
	}

	return false;
}

bool Tema1::GridConnex() {
	const std::vector<std::pair<int, int>> directions = {
		{1, 0}, {0, 1}, {-1, 0}, {0, -1}
	};

	std::vector<std::vector<bool>> visited;

	visited.resize(rows, std::vector<bool>(cols, false));

	std::pair<int, int> start = {-1, -1};
	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < cols; j++) {
			if (grid[i][j].isOccupied && grid[i][j].objectType != NOT_ALLOWED_VALUE) {
				start = {i, j};
				break;
			}
		}
	}

	if (start.first == -1)
		return false;

	std::queue<std::pair<int, int>> q;
	q.push(start);
	visited[start.first][start.second] = true;

	int reachable = 1;
	int totalOccupied = 0;

	for (int i = 0; i < rows; i++) {
		for (int j = 0; j < cols; j++) {
			if (grid[i][j].isOccupied && grid[i][j].objectType != NOT_ALLOWED_VALUE) {
				totalOccupied++;
			}
		}
	}

	while (!q.empty()) {
		int x, y;
		x = q.front().first;
		y = q.front().second;

		q.pop();

		for (auto current : directions) {
			int nx = x + current.first;
			int ny = y + current.second;

			if (nx < 0 || ny < 0 || nx >= rows || ny >= cols)
				continue;

			if (!visited[nx][ny] && grid[nx][ny].isOccupied && 
				grid[nx][ny].objectType != NOT_ALLOWED_VALUE) {

				visited[nx][ny] = true;
				reachable++;
				q.push({nx, ny});
			}
		}
	}

	return reachable == totalOccupied;
}

void Tema1::OnInputUpdate(float deltaTime, int mods)
{
	// Movement :: A -> go to the left, increment phase depends on deltaTime and other factors; Same for D -> go to the right
	if (window->KeyHold(GLFW_KEY_A) && windowSelected == 1) {
		int allowed = 1;
		for (int j = 0; j < cols; j++) {
			for (int i = 0; i < rows; i++) {
				if 	(grid[i][j].objectType == NOT_ALLOWED_VALUE)
					continue;

				if (grid[i][j].mesh == nullptr)
					continue;

				if (grid[i][j].pos.x <= SObj2[5].position.x - 0.7f) {
					allowed = 0;
				}
				if (!allowed) {
					break;
				}
				grid[i][j].pos.x -= 1.8f * deltaTime;
			}
		}
	}
	if (window->KeyHold(GLFW_KEY_D) && windowSelected == 1) {
		int allowed = 1;

		float rocketRight = grid[0][0].pos.x + grid[0][0].size.x;

		for (int j = 0; j < cols; j++) {
			for (int i = 0; i < rows; i++) {
				if (grid[i][j].objectType == NOT_ALLOWED_VALUE)
					continue;

				if (grid[i][j].mesh == nullptr)
					continue;

				float blockRight;

				if (grid[i][j].objectType == LAUNCHER) {
					blockRight = grid[i][j].pos.x + grid[i][j].size.x * 0.5f;
				} else {
					blockRight = grid[i][j].pos.x + grid[i][j].size.x;
				}

				if (blockRight > rocketRight) {
					rocketRight = blockRight;
				}
			}
		}

		float limitRight = SObj2[5].position.x + SObj2[5].size.x + 1.14f;

		if (rocketRight >= limitRight) {
			allowed = 0;
		} else {
			allowed = 1;
		}

		if (allowed) {
			for (int j = 0; j < cols; j++) {
				for (int i = 0; i < rows; i++) {
					if (grid[i][j].objectType == NOT_ALLOWED_VALUE)
						continue;

					if (grid[i][j].mesh == nullptr)
						continue;

					grid[i][j].pos.x += 1.8f * deltaTime;
				}
			}
		}
	}
}

void Tema1::OnKeyPress(int key, int mods)
{
	// Spacebar -> the game starts, the ball starts moving
	if (window->KeyHold(GLFW_KEY_SPACE) && windowSelected == 1 && !moveBall && numberOfLives > 0) {
		moveBall = true;
	}

	if (window->KeyHold(GLFW_KEY_ENTER) && windowSelected == 1) {
		if (numberOfLives == 0) {
			score = 0;
			numberOfLives = 3;
		}
		if (GetNumberOfBricksUp() == 0) {
			score += 100;
			numberOfLives += 3;
		}
		moveBall = false;
		movableObjects[0].position = glm::vec2(2.f, 0.5f);
		signX = 1.f;
		signY = 1.f;

		bricksHitpoints.resize(breakoutRows, std::vector<int>(breakoutCols, 0));
		bricks.resize(breakoutRows, std::vector<BreakoutBrick>(breakoutCols));

		for (int i = 0; i < breakoutRows; i++) {
			for (int j = 0; j < breakoutCols; j++) {
				bricksHitpoints[i][j] = i + 1;
			}
		}

		for (int i = 0; i < breakoutRows; i++) {
			for (int j = 0; j < breakoutCols; j++) {
				switch (bricksHitpoints[i][j]) {
					case 1:
						bricks[i][j].mesh = SObj2[0].mesh;
						break;
					case 2:
						bricks[i][j].mesh = SObj2[1].mesh;
						break;
					case 3:
						bricks[i][j].mesh = SObj2[2].mesh;
						break;
					case 4:
						bricks[i][j].mesh = SObj2[3].mesh;
						break;
					case 5:
						bricks[i][j].mesh = SObj2[4].mesh;
						break;
				}
				bricks[i][j].size = SObj2[0].size;
				bricks[i][j].pos = glm::vec2(SObj2[0].position.x + j * (SObj2[0].size.x + 0.008f), SObj2[0].position.y + i * (SObj2[0].size.y + 0.008f));
				bricks[i][j].hitpoints = bricksHitpoints[i][j];
				bricks[i][j].TTL = 300;
			}
		}
	}
}

void Tema1::OnMouseBtnPress(int mouseX, int mouseY, int button, int mods)
{

	glm::vec2 mouseLogic = ScreenToLogic(mouseX, mouseY);
	// Selecting an object from editor
	if (button == GLFW_MOUSE_BUTTON_RIGHT) {

		for (int i = 0; i < components.size(); i++) {
			glm::vec2 objPos = components[i].position;
			glm::vec2 objSize = components[i].size;

			if (mouseLogic.x >= objPos.x && mouseLogic.x <= objPos.x + objSize.x &&
				mouseLogic.y >= objPos.y && mouseLogic.y <= objPos.y + objSize.y) {

				isDragging = true;
				offset = mouseLogic - objPos;

				draggedObj.mesh = components[i].mesh;
				draggedObj.size = components[i].size;
				draggedObj.position = components[i].position;
				selectedObj = i;
				break;
			}
		}

		if (mouseLogic.x >= arrows[0].position.x && mouseLogic.x <= arrows[0].position.x + arrows[0].size.x &&
			mouseLogic.y >= arrows[0].position.y && mouseLogic.y <= arrows[0].position.y + arrows[0].size.y) {

			// Start the game
			if (numberOfPieces >= 0 && numberOfPieces < 10 && 
				arrows[0].isActive && GridConnex()) {
				windowSelected = 1;
			}
		}

	}

	if (button == GLFW_MOUSE_BUTTON_MIDDLE) {

		for (int i = 0; i < rows; i++) {
			for (int j = 0; j < cols; j++) {
				glm::vec2 cellPos = grid[i][j].pos;
				glm::vec2 cellSize = grid[i][j].size;

				if (mouseLogic.x < cellPos.x || mouseLogic.x > cellPos.x + cellSize.x ||
					mouseLogic.y < cellPos.y || mouseLogic.y > cellPos.y + cellSize.y) {
					continue;
				}

				switch (grid[i][j].objectType) {
					case NOT_ALLOWED_VALUE:
						break;

					case GRID_POINT:
						break;

					case SOLID_SQUARE:
						grid[i][j].isOccupied = false;
						grid[i][j].objectType = GRID_POINT;
						grid[i][j].mesh = SObj1[2].mesh;
						grid[i][j].pos = glm::vec2(SObj1[2].position.x + j * (SObj1[2].size.x + 0.03f), SObj1[2].position.y + i * (SObj1[2].size.y + 0.03f));
						numberOfPieces++;

						break;

					case LAUNCHER:
						grid[i][j].isOccupied = false;
						grid[i][j].objectType = GRID_POINT;
						grid[i][j].mesh = SObj1[2].mesh;
						grid[i][j].pos = glm::vec2(SObj1[2].position.x + j * (SObj1[2].size.x + 0.03f), SObj1[2].position.y + i * (SObj1[2].size.y + 0.03f));

						for (int k = i - 1; k >= 0; k--) {
							grid[k][j].pos = glm::vec2(SObj1[2].position.x + j * (SObj1[2].size.x + 0.03f), SObj1[2].position.y + k * (SObj1[2].size.y + 0.03f));
							grid[k][j].mesh = SObj1[2].mesh;
							grid[k][j].objectType = GRID_POINT;
							grid[k][j].isOccupied = false;
						}
						numberOfPieces++;

						break;

					case CANNON:
						grid[i][j].isOccupied = false;
						grid[i][j].objectType = GRID_POINT;
						grid[i][j].mesh = SObj1[2].mesh;
						grid[i][j].pos = glm::vec2(SObj1[2].position.x + j * (SObj1[2].size.x + 0.03f), SObj1[2].position.y + i * (SObj1[2].size.y + 0.03f));

						for (int k = i + 1; k < rows; k++) {
							grid[k][j].pos = glm::vec2(SObj1[2].position.x + j * (SObj1[2].size.x + 0.03f), SObj1[2].position.y + k * (SObj1[2].size.y + 0.03f));
							grid[k][j].mesh = SObj1[2].mesh;
							grid[k][j].objectType = GRID_POINT;
							grid[k][j].isOccupied = false;
						}
						numberOfPieces++;

						break;

					case VISOR:
						grid[i][j].isOccupied = false;
						grid[i][j].objectType = GRID_POINT;
						grid[i][j].mesh = SObj1[2].mesh;
						grid[i][j].pos = glm::vec2(SObj1[2].position.x + j * (SObj1[2].size.x + 0.03f), SObj1[2].position.y + i * (SObj1[2].size.y + 0.03f));

						for (int l = i + 1; l < rows; l++) {
							for (int k = j - 1; k <= j + 1; k++) {
								if (k >= 0 && k < cols && l < rows) {
									grid[l][k].pos = glm::vec2(SObj1[2].position.x + k * (SObj1[2].size.x + 0.03f), SObj1[2].position.y + l * (SObj1[2].size.y + 0.03f));
									grid[l][k].mesh = SObj1[2].mesh;
									grid[l][k].objectType = GRID_POINT;
									grid[l][k].isOccupied = false;
								}
							}
						}
						numberOfPieces++;

						break;
				}
			}
		}
	}
}

void Tema1::OnMouseBtnRelease(int mouseX, int mouseY, int button, int mods)
{
	if (button == GLFW_MOUSE_BUTTON_RIGHT && selectedObj != -1) {

		int row, col;
		isDragging = false;

		if(GetCellPos(mouseX, mouseY, row, col) && !grid[row][col].isOccupied && 
			numberOfPieces > 0 && ObjectFits(row, col, selectedObj + 1)) {
			    glm::vec2 cellPos;
				cellPos = grid[row][col].pos;

				draggedObj.position = cellPos - 0.0142f;

				grid[row][col].isOccupied = true;
				grid[row][col].objectType = selectedObj + 1;
				grid[row][col].mesh = draggedObj.mesh;
				grid[row][col].pos = draggedObj.position;

				numberOfPieces--;
		}

		selectedObj = -1;
	}
}

void Tema1::OnMouseMove(int mouseX, int mouseY, int deltaX, int deltaY)
{
	visMatrix = glm::mat3(1);
	visMatrix *= VisualizationTransf2D(logicSpace, viewSpace);

	if (selectedObj != -1 && isDragging) {
		glm::vec2 mouseLogic = ScreenToLogic(mouseX, mouseY);
		draggedObj.position = mouseLogic - offset;
	}
}

glm::vec2 Tema1::ScreenToLogic(int mouseX, int mouseY)
{
	glm::ivec2 res = window->GetResolution();

	float x = (float)mouseX / res.x * logicSpace.width;
	float y = (1.f - (float) mouseY / res.y) * logicSpace.height;

	return glm::vec2(x, y);
}

